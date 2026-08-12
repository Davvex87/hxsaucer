#ifndef STATIC_LINK
#define IMPLEMENT_API
#include "app.hpp"
#include "hx/CFFI.h"
#include "smartview.hpp"
#include "webview.hpp"
#endif

#if defined(HX_WINDOWS) || defined(HX_MACOS) || defined(HX_LINUX)
#define NEKO_COMPATIBLE
#endif

#include "hxsaucer.h"

#include <memory>

saucer::application *applicationHandle = nullptr;
std::unordered_map<handle_id_t, std::shared_ptr<saucer::window>> windowMap{};
std::unordered_map<handle_id_t, std::shared_ptr<saucer::webview>> webviewMap{};
std::unordered_map<handle_id_t, std::shared_ptr<saucer::smartview>> smartviewMap{};

handle_id_t _currentId = 0;


/*
// must happen before the application/webview is created — [[sc::before_init]]
saucer::webview::register_scheme("app");

webview->handle_scheme("app", [](const saucer::scheme::request &req) -> saucer::scheme::response
{
    auto path = req.url().path(); // e.g. "/index.html", "/img/foo.png"

    if (!my_asset_exists(path))
        return saucer::scheme::error::not_found; // or ::invalid / ::denied / ::failed

    return saucer::scheme::response{
        .data = saucer::stash::from(my_read_asset(path)),
        .mime = my_guess_mime(path),
    };
});

webview->set_url(saucer::url::make({.scheme = "app", .host = "local", .path = "/index.html"}));
*/

/*
coco::stray start(saucer::application *app)
{
    auto window  = saucer::window::create(app).value();
    auto webview = saucer::smartview::create({.window = window});


    window->set_title("Hello World!");
    window->set_decorations(saucer::window::decoration::full);


    webview->expose("call_me", [&](double a, double b)
    {
        std::println("Called with: a = {}, b = {}", a, b);
        return a + b;
    });


    webview->expose("call_me_too", [&]() -> coco::task<double>
    {

        auto random = *co_await webview->evaluate<double>("Math.random()");
        std::println("Random: {}", random);
        co_return random;
    });

    webview->set_url("https://saucer.app");

    window->show();


    co_await app->finish();
}*/








extern "C" void hxsaucer_main () {
	
	val_int(0); // Fix Neko init
	
}
DEFINE_ENTRY_POINT (hxsaucer_main);



extern "C" int hxsaucer_register_prims () { return 0; }