#include "hxsaucer.h"

saucer::application::options make_application_options(value options)
{
	saucer::application::options appOptions{
		.id = val_string(val_field(options, val_id("id"))),
	};

	auto quitOnLastWindowClose = val_field(options, val_id("quitOnLastWindowClose"));

	if (val_is_bool(quitOnLastWindowClose))
		appOptions.quit_on_last_window_closed = val_bool(quitOnLastWindowClose);

	return appOptions;
}

static value hxsaucer_application_static_create(value options)
{
    if (applicationHandle != nullptr)
    {
        val_throw(alloc_string("Application already exists"));
        return val_null;
    }

    auto appOptions = make_application_options(options);

    applicationHandle = new saucer::application(saucer::application::create(appOptions).value());
    return val_null;
}
DEFINE_PRIM (hxsaucer_application_static_create, 1);

static value hxsaucer_application_run(value callback)
{
    if (applicationHandle == nullptr)
    {
        val_throw(alloc_string("Application not created"));
        return val_null;
    }

    applicationHandle->run([&](saucer::application *app)->coco::stray
    {
        val_call0(callback);
        co_return;
    });
    
    return val_null;
}
DEFINE_PRIM (hxsaucer_application_run, 1);

static value hxsaucer_application_finish(void)
{
    if (applicationHandle == nullptr)
    {
        val_throw(alloc_string("Application not created"));
        return val_null;
    }

    applicationHandle->finish().get();
    return val_null;
}
DEFINE_PRIM (hxsaucer_application_finish, 0);