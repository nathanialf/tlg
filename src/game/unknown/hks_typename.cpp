/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks.h"

/* derived name: the names of the types, from none (-1) */
extern const char *const D_16bbfa0[14];

/* hksi_lua_typename (the name from its assertion messages; its file is
 * vm-core.cpp): the name of a type. It has no address of its own: the link
 * inlines it at every call. Out of line in its own unit, its range test
 * meets the type only at the link, where the test is left in the arm of
 * the types that are not functions (FUN_00dd38c0: `cmp ecx, 2; jb` past
 * `inc eax; cmp eax, 0xe`, 0xdd3a6e) */
const char *hksi_lua_typename(lua_State *s, int tp)
{
    if (!(s != 0)) {
        hksAssertFailed(0xa01a276, "s != NULL", "hksi_lua_typename",
                        "Parameter 's' must be a valid state pointer", HKS_VM_CORE_FILE, 1238);
    }
    if (!(tp >= -1 && tp < -1 + 14)) {
        hksAssertFailed(0xee4233, "tp >= LUA_TNONE && tp < (LUA_TNONE + NUM_TYPE_OBJECTS)",
                        "hksi_lua_typename", "Parameter 'tp' is not in the valid range",
                        HKS_VM_CORE_FILE, 1239);
    }
    return D_16bbfa0[tp + 1];
}
