#pragma once

#include <cstdint>
#include <hx/CFFI.h>

#include <saucer/smartview.hpp>

typedef uint32_t handle_id_t;

// This header is included by several separate .cpp translation units that must
// all see the same application/window/webview state, so these need external
// linkage (defined once in ExternalInterface.cpp) rather than `static`, which
// would give each translation unit its own independent copy.
extern saucer::application *applicationHandle;
extern std::unordered_map<handle_id_t, std::shared_ptr<saucer::window>> windowMap;
extern std::unordered_map<handle_id_t, std::shared_ptr<saucer::webview>> webviewMap;
// saucer::webview is not polymorphic (no vtable), so dynamic_pointer_cast can't
// recover a smartview from webviewMap - track smartview handles separately instead.
extern std::unordered_map<handle_id_t, std::shared_ptr<saucer::smartview>> smartviewMap;

extern handle_id_t _currentId;

static value hxsaucer_test(void);

static value hxsaucer_application_static_create(value options);
static value hxsaucer_application_run(value callback);
static value hxsaucer_application_finish(void);

static value hxsaucer_window_static_create(void);
static value hxsaucer_window_set_title(value windowHandle, value title);
static value hxsaucer_window_set_decorations(value windowHandle, value decorations);
static value hxsaucer_window_show(value windowHandle);

static value hxsaucer_webview_static_create(value options);
static value hxsaucer_webview_set_url(value webviewHandle, value url);
static value hxsaucer_webview_set_html(value webviewHandle, value html);
static value hxsaucer_webview_set_dev_tools(value webviewHandle, value enabled);

static value hxsaucer_smartview_static_create(value options);
static value hxsaucer_smartview_evaluate(value webviewHandle, value script);
static value hxsaucer_smartview_expose(value webviewHandle, value name, value func);