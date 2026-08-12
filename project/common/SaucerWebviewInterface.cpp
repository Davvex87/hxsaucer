#include "glaze/json/generic.hpp"
#include "hx/CFFI.h"
#include "hxsaucer.h"
#include <format>
#include <memory>
#include <thread>


static constexpr int hxsaucer_expose_max_args = 8;

static value glz_generic_to_hx(const glz::generic &val)
{
	if (val.is_null())
		return val_null;

	if (val.is_boolean())
		return alloc_bool(val.get_boolean());

	if (val.is_number())
		return alloc_float(val.get_number());

	if (val.is_string())
		return alloc_string(val.get_string().c_str());

	if (val.is_array())
	{
		auto &arr = val.get_array();

		value hxArray = alloc_array((int)arr.size());
		for (size_t i = 0; i < arr.size(); ++i)
			val_array_set_i(hxArray, (int)i, glz_generic_to_hx(arr[i]));

		return hxArray;
	}

	if (val.is_object())
	{
		value hxObject = alloc_empty_object();
		for (auto &[key, entry] : val.get_object())
			alloc_field(hxObject, val_id(key.c_str()), glz_generic_to_hx(entry));

		return hxObject;
	}

	return val_null;
}

// hxcpp's CFFI has no field-enumeration primitive, so an arbitrary anonymous
// object can't be walked generically here - only the JSON-representable
// scalar/array kinds below are supported as return values from exposed functions.
static glz::generic hx_to_glz_generic(value val)
{
	if (val_is_null(val))
		return {};

	// Note: these must be direct-initialized with parens, not braces. glz::generic
	// has both a converting constructor and an initializer_list<generic> constructor,
	// and list-init syntax like glz::generic{x} always prefers the latter - silently
	// wrapping every scalar in a one-element JSON array instead of storing it directly.
	if (val_is_bool(val))
		return glz::generic(val_bool(val));

	if (val_is_number(val))
		return glz::generic(val_number(val));

	if (val_is_string(val))
		return glz::generic(std::string(val_string(val)));

	if (val_is_array(val))
	{
		glz::generic::array_t arr;
		int size = val_array_size(val);
		arr.reserve(size);

		for (int i = 0; i < size; ++i)
			arr.push_back(hx_to_glz_generic(val_array_i(val, i)));

		return glz::generic(arr);
	}

	if (val_is_object(val))
	{
		glz::generic::object_t obj{};

		auto iter = [](value v, field f, void *d) -> void
		{
			auto obj_ptr = static_cast<glz::generic::object_t*>(d);
			auto fieldName = val_field_name(f);
			if (!fieldName)
				return;

			auto fieldNameStr = val_string(fieldName);
			auto fieldValue = val_field(v, f);

			obj_ptr->emplace(fieldNameStr, hx_to_glz_generic(fieldValue));
		};
		val_iter_fields(val, iter, &obj);

		return glz::generic(obj);
	}

	val_throw(alloc_string("Exposed functions may only return null, Bool, Int, Float, String or Array"));
	return {};
}

saucer::webview::options make_webview_options(std::shared_ptr<saucer::window> win, value options)
{
	saucer::webview::options webviewOptions{
		.window = win,
	};

	auto attr = val_field(options, val_id("attributes"));
	auto cookies = val_field(options, val_id("persistentCookies"));
	auto accel = val_field(options, val_id("hardwareAcceleration"));

	if (val_is_bool(attr))
		webviewOptions.attributes = val_bool(attr);

	if (val_is_bool(cookies))
		webviewOptions.persistent_cookies = val_bool(cookies);

	if (val_is_bool(accel))
		webviewOptions.hardware_acceleration = val_bool(accel);

	auto storagePath = val_field(options, val_id("storagePath"));
	auto userAgent = val_field(options, val_id("userAgent"));

	if (val_is_string(storagePath))
		webviewOptions.storage_path = val_string(storagePath);

	if (val_is_string(userAgent))
		webviewOptions.user_agent = val_string(userAgent);

	auto browserFlags = val_field(options, val_id("browserFlags"));
	if (val_is_array(browserFlags))
	{
		std::set<std::string> flags;

		for (int i = 0; i < val_array_size(browserFlags); ++i)
		{
			auto flag = val_array_i(browserFlags, i);
			if (val_is_string(flag))
				flags.insert(val_string(flag));
		}

		webviewOptions.browser_flags = flags;
	}

	return webviewOptions;
}

static value hxsaucer_webview_static_create(value options)
{
    handle_id_t windowId = val_int(val_field(options, val_id("window")));

    if (!windowMap.contains(windowId))
    {
        val_throw(alloc_string("Window not found"));
        return val_null;
    }

    auto win = windowMap.at(windowId);

    saucer::webview::options webviewOptions = make_webview_options(win, options);

    // what the fuck is this 😭
    auto webview = std::shared_ptr<saucer::webview>(new saucer::webview(saucer::webview::create(webviewOptions).value()));
    webviewMap[++_currentId] = webview;
    return alloc_int(_currentId);
}
DEFINE_PRIM (hxsaucer_webview_static_create, 1);

static value hxsaucer_webview_set_url(value webviewHandle, value url)
{
    handle_id_t webviewId = val_int(webviewHandle);

    if (!webviewMap.contains(webviewId))
    {
        val_throw(alloc_string("Webview not found"));
        return val_null;
    }

    auto webview = webviewMap.at(webviewId);

    webview->set_url(val_string(url));

    return val_null;
}
DEFINE_PRIM (hxsaucer_webview_set_url, 2);

static value hxsaucer_webview_set_html(value webviewHandle, value html)
{
	handle_id_t webviewId = val_int(webviewHandle);

	if (!webviewMap.contains(webviewId))
	{
		val_throw(alloc_string("Webview not found"));
		return val_null;
	}

	auto webview = webviewMap.at(webviewId);

	webview->set_html(val_string(html));

	return val_null;
}
DEFINE_PRIM (hxsaucer_webview_set_html, 2);

static value hxsaucer_webview_set_dev_tools(value webviewHandle, value enabled)
{
	handle_id_t webviewId = val_int(webviewHandle);

	if (!webviewMap.contains(webviewId))
	{
		val_throw(alloc_string("Webview not found"));
		return val_null;
	}

	auto webview = webviewMap.at(webviewId);

	webview->set_dev_tools(val_bool(enabled));

	return val_null;
}
DEFINE_PRIM (hxsaucer_webview_set_dev_tools, 2);

static value hxsaucer_smartview_static_create(value options)
{
    handle_id_t windowId = val_int(val_field(options, val_id("window")));

    if (!windowMap.contains(windowId))
    {
        val_throw(alloc_string("Window not found"));
        return val_null;
    }

    auto win = windowMap.at(windowId);

    saucer::webview::options webviewOptions = make_webview_options(win, options);

    auto webview = std::shared_ptr<saucer::smartview>(new saucer::smartview(saucer::smartview::create(webviewOptions).value()));
    ++_currentId;
    webviewMap[_currentId] = webview;
    smartviewMap[_currentId] = webview;
    return alloc_int(_currentId);
}
DEFINE_PRIM (hxsaucer_smartview_static_create, 1);

static value hxsaucer_smartview_evaluate(value webviewHandle, value script)
{
	handle_id_t webviewId = val_int(webviewHandle);

	if (!webviewMap.contains(webviewId))
	{
		val_throw(alloc_string("Webview not found"));
		return val_null;
	}

	if (!smartviewMap.contains(webviewId))
	{
    	val_throw(alloc_string("Webview is not a smartview"));
    	return val_null;
	}

	auto smart = smartviewMap.at(webviewId);

	if (!val_is_string(script))
	{
		val_throw(alloc_string("Script must be a string"));
		return val_null;
	}

	std::string code = val_string(script);

	auto result = smart->evaluate<glz::generic>("{}", saucer::unquoted(code)).get();

	if (!result.has_value())
	{
		val_throw(alloc_string(result.error().c_str()));
		return val_null;
	}

	return glz_generic_to_hx(*result);
}
DEFINE_PRIM (hxsaucer_smartview_evaluate, 2);

static value hxsaucer_smartview_expose(value webviewHandle, value name, value func)
{
	handle_id_t webviewId = val_int(webviewHandle);

	if (!webviewMap.contains(webviewId))
	{
		val_throw(alloc_string("Webview not found"));
		return val_null;
	}

	if (!smartviewMap.contains(webviewId))
	{
		val_throw(alloc_string("Webview is not a smartview"));
		return val_null;
	}

	auto smart = smartviewMap.at(webviewId);

	if (!val_is_string(name))
	{
		val_throw(alloc_string("Name must be a string"));
		return val_null;
	}

	if (!val_is_function(func))
	{
		val_throw(alloc_string("Function must be a function"));
		return val_null;
	}

	std::string funcName = val_string(name);

	int nargs = val_fun_nargs(func);

	if (nargs > hxsaucer_expose_max_args)
	{
		val_throw(alloc_string(std::format("Exposed functions may take at most {} arguments", hxsaucer_expose_max_args).c_str()));
		return val_null;
	}

	value *root = alloc_root();
	*root = func;
	val_gc_add_root(root);

	smart->expose(funcName, [root, nargs](glz::generic a0, glz::generic a1, glz::generic a2, glz::generic a3,
	                                       glz::generic a4, glz::generic a5, glz::generic a6, glz::generic a7,
	                                       saucer::executor<glz::generic> executor)
	{
		std::thread([root, nargs, a0, a1, a2, a3, a4, a5, a6, a7, executor = std::move(executor)]() mutable
		{
			int stackMarker = 0;
			gc_set_top_of_stack(&stackMarker, true);

			glz::generic all[hxsaucer_expose_max_args] = {a0, a1, a2, a3, a4, a5, a6, a7};

			int callArgs = nargs == faVarArgs ? hxsaucer_expose_max_args : nargs;

			std::vector<value> hxArgs;
			hxArgs.reserve(callArgs);

			for (int i = 0; i < callArgs; ++i)
				hxArgs.push_back(glz_generic_to_hx(all[i]));

			try
			{
				value result = val_callN(*root, hxArgs.data(), (int)hxArgs.size());
				executor.resolve(hx_to_glz_generic(result));
			}
			catch (...)
			{
				executor.reject("Unknown Exception");
			}

			gc_set_top_of_stack(nullptr, true);
		}).detach();
	});

	return val_null;
}
DEFINE_PRIM (hxsaucer_smartview_expose, 3);