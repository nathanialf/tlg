/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks.h"

/* luaL_checkoption (leaf_00dd3bc0.cpp) */
int FUN_00dd3bc0(lua_State *s, int argument, const char *def, const char *const *names);

/* derived name: the kinds of a user event, a null-ended list for
 * luaL_checkoption (generated from the base by tools/gen_data_inc.py,
 * docs/DECISIONS.md D18) */
static const char *D_16bd330[4] = {
#include "gen/D_16bd330.inc"
};

/* derived name: the profile library's "createuserevent" (its entry in the
 * table at 0x16bce20): a new user event of the debugger named by the string
 * argument, of the kind the second names ("singleshot" by default); its
 * index in place of the arguments; an error when the VM has no debugger
 * object */
int FUN_00de48b0(lua_State *s)
{
    const char *name = hksi_luaL_checklstring(s, 1, 0);
    const int kind = FUN_00dd3bc0(s, 2, "singleshot", D_16bd330);
    HksDebugger *debugger = s->global->debugger;
    if (!debugger || !debugger->user)
        FUN_00dbe320(s, "User events are not supported when the VM has no debugger object.");
    const int id = hks_createuserevent(s, name, kind);
    pop(s, 2);
    pushInteger(s, id);
    return 1;
}
