import saucer.HxSaucerNative;
import haxe.Resource;

class Main
{
	static function main()
	{
		trace("Hello world!");
		
		@:privateAccess
		{

			HxSaucerNative.hxsaucer_application_static_create({id: "hello-world"});
			HxSaucerNative.hxsaucer_application_run(() -> {
				trace("running app");

				var windowId:Int = HxSaucerNative.hxsaucer_window_static_create();
				var webviewId:Int = HxSaucerNative.hxsaucer_smartview_static_create({window: windowId});

				trace("windowId: " + windowId);
				trace("webviewId: " + webviewId);

				HxSaucerNative.hxsaucer_window_set_title(windowId, "Hello World");
				HxSaucerNative.hxsaucer_window_set_decorations(windowId, 2);

				trace("window stuff set, changing url");

				HxSaucerNative.hxsaucer_smartview_expose(webviewId, "navigate", (url:String) -> {
					HxSaucerNative.hxsaucer_webview_set_url(webviewId, url);
					return null;
				});

				HxSaucerNative.hxsaucer_smartview_expose(webviewId, "mod_obj", (obj:Dynamic) -> {
					for (field in Reflect.fields(obj)) {
						var value = Reflect.field(obj, field);
						trace("mod_obj: " + field + " = " + Std.string(value));
						if (value is Float)
							Reflect.setField(obj, field, cast(value, Float) * 2);
					}
					return obj;
				});


				HxSaucerNative.hxsaucer_smartview_expose(webviewId, "add", (a:Float, b:Float) -> {
					return a + b;
				});

				HxSaucerNative.hxsaucer_smartview_expose(webviewId, "add_random", (a:Float, b:Float) -> {
    	            var random = HxSaucerNative.hxsaucer_smartview_evaluate(webviewId, "Math.random()");
    	            return a + b + random;
				});

				HxSaucerNative.hxsaucer_smartview_expose(webviewId, "add_object", (obj:Dynamic) -> {
					return obj.a + obj.b;
				});

				HxSaucerNative.hxsaucer_smartview_expose(webviewId, "divide", (a:Float, b:Float) -> {
					if (b == 0) {
						throw "Second operand must not be zero";
					}
					return a / b;
				});

				// Every exposed function already runs on its own worker thread (see
				// hxsaucer_smartview_expose in SaucerWebviewInterface.cpp), so unlike the
				// C++ example below we don't need to spawn a thread or take a `executor`
				// ourselves to keep this from blocking the UI - a plain Sys.sleep here does.
				HxSaucerNative.hxsaucer_smartview_expose(webviewId, "divide_slow", (a:Float, b:Float) -> {
					Sys.sleep(5);

					if (b == 0) {
						throw "Second operand must not be zero";
					}

					return a / b;
				});

				//HxSaucerNative.hxsaucer_webview_set_url(webviewId, "https://saucer.app");
				HxSaucerNative.hxsaucer_webview_set_dev_tools(webviewId, true);
				HxSaucerNative.hxsaucer_webview_set_html(webviewId, Resource.getString("index.html"));

				trace("showing");

				HxSaucerNative.hxsaucer_window_show(windowId);

				trace("done setting up");
			});
		}

		trace("Goodbye world!");
	}
}