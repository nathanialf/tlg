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

/* derived names: the entity script functions; a function with no name yet is declared by its address */
int FUN_00e6b3a0(lua_State *state); /* derived name */
int FUN_00e6b630(lua_State *state); /* derived name */
int FUN_00e6b7f0(lua_State *state); /* derived name */
int FUN_00e6b910(lua_State *state); /* derived name */
int FUN_00e6bc60(lua_State *state); /* derived name */
int FUN_00e6cea0(lua_State *state); /* derived name */
int FUN_00e6d160(lua_State *state); /* derived name */
int FUN_00e6c970(lua_State *state); /* derived name */
int FUN_00e6cc10(lua_State *state); /* derived name */
int FUN_00e6c620(lua_State *state); /* derived name */
int FUN_00e6da70(lua_State *state); /* derived name */
int FUN_00e6d420(lua_State *state); /* derived name */
int FUN_00e6c610(lua_State *state); /* derived name */
int FUN_00e6d530(lua_State *state); /* derived name */
int FUN_00e6d890(lua_State *state); /* derived name */
int FUN_00e6dc50(lua_State *state); /* derived name */
int FUN_00e76f80(lua_State *state); /* derived name */
int FUN_00e771a0(lua_State *state); /* derived name */
int FUN_00e774f0(lua_State *state); /* derived name */

/* defined in their units under the names the VM is given for them; they have
 * no row yet, so they are declared here by address (as leaf_00e796f0.cpp
 * declares the functions it registers that have no row) */
int FUN_00e75d30(lua_State *state); /* derived name: "LuaBindings::IsConnectedToWorld" to the VM */
int FUN_00e75e40(lua_State *state); /* derived name: "LuaBindings::UpdateTransform" to the VM */

namespace LuaBindings
{
int ObjectToString(lua_State *state);
int ObjectGetClass(lua_State *state);
int ObjectRelease(lua_State *state);
int ObjectEqual(lua_State *state);
} // namespace LuaBindings

extern const char
    D_151e4fe; /* derived name: the address the metatable is kept under in the registry */

/* FUN_00e6e060: the entity script functions registered (the state's null test made
 * once, before the first). derived name */
// NONMATCHING: module only: 770/772 and 3314 bytes of 3314 in a mini with the units of the registered
// functions that have one (20 units; round 1766D, 1 compile): the one site of a global with no
// unit yet (FUN_00e6bc60 "SetFollowCamera", 2471 bytes) loads the function's address before the
// stack's `add qword [rbx+0x48], -0x20` where the base has it after, as the row FUN_00e72800 does
// in a mini that leaves a registered function out; FUN_00e6dc50 (no unit either) is a raw field
// of the metatable and its site is equal. Equal once FUN_00e6bc60 has a unit.
void FUN_00e6e060(lua_State *s) /* derived name */
{
    lua_register(s, "Connect", FUN_00e6b3a0);
    lua_register(s, "Disconnect", FUN_00e6b630);
    lua_register(s, "DisconnectAll", FUN_00e6b7f0);
    lua_register(s, "EntityMove", FUN_00e6b910);
    lua_register(s, "SetFollowCamera", FUN_00e6bc60);
    lua_register(s, "SetWorldPosition", FUN_00e6cea0);
    lua_register(s, "SetWorldRotation", FUN_00e6d160);
    lua_register(s, "WorldToObject", FUN_00e6c970);
    lua_register(s, "ObjectToWorld", FUN_00e6cc10);
    lua_register(s, "GetExtName", FUN_00e6c620);
    lua_register(s, "SkeletonGetBoneIndex", FUN_00e6da70);
    lua_register(s, "SkeletonGetBoneIndex", FUN_00e6da70);
    lua_register(s, "UpdateWorldTransform", FUN_00e6d420);
    lua_register(s, "MoveEntity", FUN_00e6c610);
    pushLightUserdata(s, const_cast<char *>(&D_151e4fe));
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
    pushString(s, "FindExtByType");
    hksi_hks_pushnamedcclosure(s, FUN_00e6d530, "LuaBindings::EntityFindExtByType");
    hksi_lua_rawset(s, -3);
    pushString(s, "FindExtByName");
    hksi_hks_pushnamedcclosure(s, FUN_00e6d890, "LuaBindings::EntityFindExtByName");
    hksi_lua_rawset(s, -3);
    pushString(s, "GetChildrenName");
    hksi_hks_pushnamedcclosure(s, FUN_00e6dc50, "LuaBindings::EntityGetChildrenName");
    hksi_lua_rawset(s, -3);
    pushString(s, "Disconnect");
    hksi_hks_pushnamedcclosure(s, FUN_00e6b630, "LuaBindings::Disconnect");
    hksi_lua_rawset(s, -3);
    pushString(s, "IsConnectedToWorld");
    hksi_hks_pushnamedcclosure(s, FUN_00e75d30, "LuaBindings::IsConnectedToWorld");
    hksi_lua_rawset(s, -3);
    pushString(s, "UpdateTransform");
    hksi_hks_pushnamedcclosure(s, FUN_00e75e40, "LuaBindings::UpdateTransform");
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
    hksi_lua_settable(s, LUA_REGISTRYINDEX);
}
