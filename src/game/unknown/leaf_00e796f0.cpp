/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_name.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_property00e78f90.h"
#include "tlg_hks.h"
#include "tlg_hks_string.h"

/* hksi_hks_pushnamedcclosure (the name from its assertion message,
 * vm-core.cpp line 1118), inlined, as leaf_00c89b70.cpp has it */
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

void FUN_00c89b70(lua_State *s, const char *name, int (*function)(lua_State *state));

namespace LuaBindings
{
int ObjectClassNewIndexM(lua_State *state);
int ObjectClassToString(lua_State *state);
} // namespace LuaBindings

/* derived name: the script C function "FindClass" (lea at 0xe79701), a draft in
 * leaf_00e778e0.cpp */
int FUN_00e79160(lua_State *state); /* derived name */

/* derived names: the script C functions of object classes, their bodies not written; the
 * names are the ones the VM is given for them ("LuaBindings::ObjectClassEqual",
 * "LuaBindings::ObjectClassIndexM") */
int FUN_00e79280(lua_State *state); /* derived name */
int FUN_00e793a0(lua_State *state); /* derived name */

extern const char D_151e4fd;     /* derived name: the key of the types' metatable */
extern const char D_15c07c2[10]; /* "FindClass" */
extern const char D_15c07cc[8];  /* "GetName" */
extern const char D_15c07d4[33]; /* "LuaBindings::ObjectClassToString" */
extern const char D_15c07f5[5];  /* "__eq" */
extern const char D_15c07fa[30]; /* "LuaBindings::ObjectClassEqual" */
extern const char D_15c0be0[8];  /* "__index" */
extern const char D_15c0818[31]; /* "LuaBindings::ObjectClassIndexM" */
extern const char D_15c0c02[11]; /* "__newindex" */
extern const char D_15c0837[34]; /* "LuaBindings::ObjectClassNewIndexM" */
extern const char D_15c0c2a[11]; /* "__tostring" */

/* derived name: the script's object classes registered: the global "FindClass", and the
 * metatable of object classes (GetName, __eq, __index, __newindex, __tostring) kept in the
 * registry under the address 0x151e4fd (the key FUN_00c8ae90 sets types' metatable from) */
void FUN_00e796f0(lua_State *s) /* derived name */
{
    FUN_00c89b70(s, D_15c07c2, FUN_00e79160);
    pushLightUserdata(s, const_cast<char *>(&D_151e4fd));
    FUN_00d91880(s, 0, 0);
    PUSH_KNOWN_STRING(s, D_15c07cc);
    hksi_hks_pushnamedcclosure(s, LuaBindings::ObjectClassToString, D_15c07d4);
    hksi_lua_rawset(s, -3);
    PUSH_KNOWN_STRING(s, D_15c07f5);
    hksi_hks_pushnamedcclosure(s, FUN_00e79280, D_15c07fa);
    hksi_lua_rawset(s, -3);
    PUSH_KNOWN_STRING(s, D_15c0be0);
    hksi_hks_pushnamedcclosure(s, FUN_00e793a0, D_15c0818);
    hksi_lua_rawset(s, -3);
    PUSH_KNOWN_STRING(s, D_15c0c02);
    hksi_hks_pushnamedcclosure(s, LuaBindings::ObjectClassNewIndexM, D_15c0837);
    hksi_lua_rawset(s, -3);
    PUSH_KNOWN_STRING(s, D_15c0c2a);
    hksi_hks_pushnamedcclosure(s, LuaBindings::ObjectClassToString, D_15c07d4);
    hksi_lua_rawset(s, -3);
    hksi_lua_settable(s, LUA_REGISTRYINDEX);
}
