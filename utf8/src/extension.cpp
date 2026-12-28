#define MODULE_NAME "utf8"

#include <dmsdk/sdk.h>
#include "lutf8lib.h"

static void LuaInit(lua_State* L) {
    int top = lua_gettop(L);
    lua_register_utf8(L);
    assert(top == lua_gettop(L));
}

static dmExtension::Result Initialize(dmExtension::Params* params) {
    LuaInit(params->m_L);
    printf("Registered %s Extension\n", MODULE_NAME);
    return dmExtension::RESULT_OK;
}

#ifdef DM_DECLARE_EXTENSION_3 // Defold 1.14.2+
static dmExtension::Result RegisterUtf8(dmExtension::HExtension extension) {
    dmExtension::SetInitializeFn(extension, Initialize);
    return dmExtension::RESULT_OK;
}

DM_DECLARE_EXTENSION(utf8, RegisterUtf8, 0);
#else
DM_DECLARE_EXTENSION(utf8, MODULE_NAME, 0, 0, Initialize, 0, 0, 0);
#endif
