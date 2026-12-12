/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks.h"
#include "tlg_hks_string.h"

/* hksi_hks_pushnamedcclosure (the name from its assertion message,
 * vm-core.cpp line 1118), inlined, and a C function registered as a global
 * under its name (Lua's lua_register), as leaf_00c89b70.cpp and
 * leaf_00e72800.cpp have them: the closure pushed, then stored in the
 * globals' table under the name's string, both popped */
void FUN_00dd6ba0(lua_State *s, int (*function)(lua_State *state), int upvalueCount,
                  const char *name, int unknown4, int unknown5);

static inline void hksi_hks_pushnamedcclosure(lua_State *s, int (*function)(lua_State *state),
                                              const char *name)
{
    if (!(s != 0)) {
        printf("Havok Script Assertion [r 14332] 0x%08X failed:\n\tAssertion (%s) failed\n\tin "
               "%s() : \"%s\"\n\tat %s(%d)\n",
               0x1aa1ab76, "s != NULL", "hksi_hks_pushnamedcclosure",
               "Parameter 's' must be a valid state pointer", HKS_VM_CORE_FILE, 1118);
        __builtin_trap();
    }
    FUN_00dd6ba0(s, function, 0, name, 0, 0);
}

static inline void lua_register(lua_State *s, const char *name, int (*function)(lua_State *state))
{
    hksi_hks_pushnamedcclosure(s, function, name);
    if (s->top + 2 > s->last)
        FUN_00dbb2e0(&s->callInfos, s, 2);
    pushString(s, name);
    HksObject *top = s->top;
    const HksObject key = top[-1];
    top[-1] = top[-2];
    top[-2] = key;
    s->top = top;
    FUN_00db84e0(s, &s->globalTable, top - 2, top - 1);
    s->top -= 2;
}

/* derived names: the object script functions; a function with no name yet is declared by its address */
int FUN_00e72a30(lua_State *state); /* derived name */
int FUN_00e73510(lua_State *state); /* derived name */
int FUN_00e73670(lua_State *state); /* derived name */
int FUN_00e737d0(lua_State *state); /* derived name */
int FUN_00e73a30(lua_State *state); /* derived name */
int FUN_00e73bb0(lua_State *state); /* derived name */
int FUN_00e73d70(lua_State *state); /* derived name */
int FUN_00e73d80(lua_State *state); /* derived name */
int FUN_00e73d90(lua_State *state); /* derived name */
int FUN_00e740d0(lua_State *state); /* derived name */
int FUN_00e74400(lua_State *state); /* derived name */
int FUN_00e744c0(lua_State *state); /* derived name */
int FUN_00e758f0(lua_State *state); /* derived name */
int FUN_00e75f80(lua_State *state); /* derived name */
int FUN_00e76100(lua_State *state); /* derived name */
int FUN_00e76250(lua_State *state); /* derived name */
int FUN_00e75b70(lua_State *state); /* derived name */
int FUN_00e75c20(lua_State *state); /* derived name */
int FUN_00e76460(lua_State *state); /* derived name */
int FUN_00e76610(lua_State *state); /* derived name */
int FUN_00e768a0(lua_State *state); /* derived name */
int FUN_00e769e0(lua_State *state); /* derived name */
int FUN_00e76ae0(lua_State *state); /* derived name */
int FUN_00e76be0(lua_State *state); /* derived name */
int FUN_00e76f80(lua_State *state); /* derived name */
int FUN_00e771a0(lua_State *state); /* derived name */
int FUN_00e774f0(lua_State *state); /* derived name */
int FUN_00e78c30(lua_State *state); /* derived name */

/* defined in their units under the names the VM is given for them; they have
 * no row yet, so they are declared here by address (as leaf_00e796f0.cpp
 * declares the functions it registers that have no row) */
/* FUN_00e75d30, by the name its unit defines it under (leaf_00e75d30.cpp) */
namespace LuaBindings
{
int IsConnectedToWorld(lua_State *state);
} // namespace LuaBindings

namespace LuaBindings
{
int ObjectToString(lua_State *state);
int ObjectGetClass(lua_State *state);
int ObjectRelease(lua_State *state);
int ObjectEqual(lua_State *state);
} // namespace LuaBindings

extern const char
    D_151e4fc; /* derived name: the address a metatable is kept under in the registry */
extern const char
    D_151e4fb; /* derived name: the address a metatable is kept under in the registry */

/* FUN_00e77a00: the object script functions registered (the state's null test made
 * once, before the first). derived name */
// NONMATCHING: module only: 1079/1085 and 4655 bytes of 4655 in a mini with the 18 units of the
// registered functions that have one (round 1766D, 1 compile): at three sites of globals whose
// function the mini does not define under the declared name (FUN_00e744c0 "RegisterObject", 5159
// bytes, and FUN_00e76be0 "EnumerateObjectList", 922, have no unit; FUN_00e75d30
// "IsConnectedToWorld" is defined in leaf_00e75d30.cpp as LuaBindings::IsConnectedToWorld with no
// row, and is declared here by address) the function's address is a load, placed before the
// stack's `add qword [rbx+0x48], -0x20` where the base has its `lea` after, as the row
// FUN_00e72800 shows in a mini that leaves a registered function out (FUN_00e72a30 "Get", the
// first site, has no unit either and no `add` before it). Equal once the three are defined
// under names with rows.
void FUN_00e77a00(lua_State *s) /* derived name */
{
    lua_register(s, "Get", FUN_00e72a30);
    lua_register(s, "GetProperty", FUN_00e73510);
    lua_register(s, "SetProperty", FUN_00e73670);
    lua_register(s, "GetObjName", FUN_00e737d0);
    lua_register(s, "GetObjType", FUN_00e73a30);
    lua_register(s, "IsObjTypeOf", FUN_00e73bb0);
    lua_register(s, "GetObjProps", FUN_00e73d70);
    lua_register(s, "SetObjProps", FUN_00e73d80);
    lua_register(s, "GetObjPropsInfo", FUN_00e73d90);
    lua_register(s, "GetPropertyInfo", FUN_00e740d0);
    lua_register(s, "Exists", FUN_00e74400);
    lua_register(s, "RegisterObject", FUN_00e744c0);
    lua_register(s, "NewObject", FUN_00e758f0);
    lua_register(s, "RenameObject", FUN_00e75f80);
    lua_register(s, "SaveObject", FUN_00e76100);
    lua_register(s, "DeleteObject", FUN_00e76250);
    lua_register(s, "FindObject", FUN_00e75b70);
    lua_register(s, "FindObjectW", FUN_00e75c20);
    lua_register(s, "IsConnectedToWorld", LuaBindings::IsConnectedToWorld);
    lua_register(s, "Count", FUN_00e76460);
    lua_register(s, "Class", FUN_00e76610);
    lua_register(s, "Clone", FUN_00e768a0);
    lua_register(s, "CloneToObj", FUN_00e769e0);
    lua_register(s, "CopyProperties", FUN_00e76ae0);
    lua_register(s, "EnumerateObjectList", FUN_00e76be0);
    pushLightUserdata(s, const_cast<char *>(&D_151e4fc));
    FUN_00d91880(s, 0, 0);
    pushString(s, "__gc");
    hksi_hks_pushnamedcclosure(s, FUN_00e76f80, "LuaBindings::ObjectGC");
    hksi_lua_settable(s, -3);
    hksi_lua_settable(s, LUA_REGISTRYINDEX);
    pushLightUserdata(s, const_cast<char *>(&D_151e4fb));
    FUN_00d91880(s, 0, 0);
    pushString(s, "GetName");
    hksi_hks_pushnamedcclosure(s, LuaBindings::ObjectToString, "LuaBindings::ObjectToString");
    hksi_lua_rawset(s, -3);
    pushString(s, "GetClass");
    hksi_hks_pushnamedcclosure(s, LuaBindings::ObjectGetClass, "LuaBindings::ObjectGetClass");
    hksi_lua_rawset(s, -3);
    pushString(s, "Release");
    hksi_hks_pushnamedcclosure(s, LuaBindings::ObjectRelease, "LuaBindings::ObjectRelease");
    hksi_lua_rawset(s, -3);
    pushString(s, "__gc");
    hksi_hks_pushnamedcclosure(s, FUN_00e76f80, "LuaBindings::ObjectGC");
    hksi_lua_rawset(s, -3);
    pushString(s, "__eq");
    hksi_hks_pushnamedcclosure(s, LuaBindings::ObjectEqual, "LuaBindings::ObjectEqual");
    hksi_lua_rawset(s, -3);
    pushString(s, "__index");
    hksi_hks_pushnamedcclosure(s, FUN_00e771a0, "LuaBindings::ObjectIndexM");
    hksi_lua_rawset(s, -3);
    pushString(s, "__newindex");
    hksi_hks_pushnamedcclosure(s, FUN_00e774f0, "LuaBindings::ObjectNewIndexM");
    hksi_lua_rawset(s, -3);
    pushString(s, "__tostring");
    hksi_hks_pushnamedcclosure(s, LuaBindings::ObjectToString, "LuaBindings::ObjectToString");
    hksi_lua_rawset(s, -3);
    pushString(s, "__viz");
    hksi_hks_pushnamedcclosure(s, FUN_00e78c30, "LuaBindings::ObjectViz");
    hksi_lua_rawset(s, -3);
    hksi_lua_settable(s, LUA_REGISTRYINDEX);
}
