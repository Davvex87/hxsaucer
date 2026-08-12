package saucer;


//import lime.system.CFFI;
import cpp.Lib;


class HxSaucerNative
{
	private static var hxsaucer_application_static_create = Lib.load("hxsaucer", "hxsaucer_application_static_create", 1);
	private static var hxsaucer_application_run = Lib.load("hxsaucer", "hxsaucer_application_run", 1);
	private static var hxsaucer_application_finish = Lib.load("hxsaucer", "hxsaucer_application_finish", 0);
	private static var hxsaucer_window_static_create = Lib.load("hxsaucer", "hxsaucer_window_static_create", 0);
	private static var hxsaucer_window_set_title = Lib.load("hxsaucer", "hxsaucer_window_set_title", 2);
	private static var hxsaucer_window_set_decorations = Lib.load("hxsaucer", "hxsaucer_window_set_decorations", 2);
	private static var hxsaucer_window_show = Lib.load("hxsaucer", "hxsaucer_window_show", 1);
	private static var hxsaucer_webview_static_create = Lib.load("hxsaucer", "hxsaucer_webview_static_create", 1);
	private static var hxsaucer_webview_set_url = Lib.load("hxsaucer", "hxsaucer_webview_set_url", 2);
	private static var hxsaucer_webview_set_html = Lib.load("hxsaucer", "hxsaucer_webview_set_html", 2);
	private static var hxsaucer_webview_set_dev_tools = Lib.load("hxsaucer", "hxsaucer_webview_set_dev_tools", 2);
	private static var hxsaucer_smartview_static_create = Lib.load("hxsaucer", "hxsaucer_smartview_static_create", 1);
	private static var hxsaucer_smartview_evaluate = Lib.load("hxsaucer", "hxsaucer_smartview_evaluate", 2);
	private static var hxsaucer_smartview_expose:(id:Int, name:String, func:haxe.Constraints.Function)->Void = Lib.load("hxsaucer", "hxsaucer_smartview_expose", 3);
}