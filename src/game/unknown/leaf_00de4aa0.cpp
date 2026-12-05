/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks.h"

/* derived name: the profile library's "lookupusereventid" (its entry in the
 * table at 0x16bce20): the index of the debugger's user event named by the
 * string argument, nil when there is none, in the argument's place; an
 * error when the VM has no debugger object */
int FUN_00de4aa0(lua_State *s)
{
    const char *name = hksi_luaL_checklstring(s, 1, 0);
    HksDebugger *debugger = s->global->debugger;
    if (!debugger || !debugger->user)
        FUN_00dbe320(s, "User events are not supported when the VM has no debugger object.");
    const int id = hks_lookupusereventid(s, name);
    pop(s, 1);
    if (id == -1)
        pushNil(s);
    else
        pushInteger(s, id);
    return 1;
}
