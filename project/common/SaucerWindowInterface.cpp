#include "hxsaucer.h"

static value hxsaucer_window_static_create(void)
{
    if (applicationHandle == nullptr)
    {
        val_throw(alloc_string("Application not created"));
        return val_null;
    }

    auto window  = saucer::window::create(applicationHandle).value();
    windowMap[++_currentId] = window;
    return alloc_int(_currentId);
}
DEFINE_PRIM (hxsaucer_window_static_create, 0);

static value hxsaucer_window_set_title(value windowHandle, value title)
{
    handle_id_t windowId = val_int(windowHandle);

    if (!windowMap.contains(windowId))
    {
        val_throw(alloc_string("Window not found"));
        return val_null;
    }

    auto win = windowMap.at(windowId);

    win->set_title(val_string(title));

    return val_null;
}
DEFINE_PRIM (hxsaucer_window_set_title, 2);

static value hxsaucer_window_set_decorations(value windowHandle, value decorations)
{
    handle_id_t windowId = val_int(windowHandle);

    if (!windowMap.contains(windowId))
    {
        val_throw(alloc_string("Window not found"));
        return val_null;
    }

    auto win = windowMap.at(windowId);

    auto d = val_get_int(decorations);
    win->set_decorations(static_cast<saucer::window::decoration>(d));

    return val_null;
}
DEFINE_PRIM (hxsaucer_window_set_decorations, 2);

static value hxsaucer_window_show(value windowHandle)
{
    handle_id_t windowId = val_int(windowHandle);

    if (!windowMap.contains(windowId))
    {
        val_throw(alloc_string("Window not found"));
        return val_null;
    }

    auto win = windowMap.at(windowId);

    win->show();

    return val_null;
}
DEFINE_PRIM (hxsaucer_window_show, 1);