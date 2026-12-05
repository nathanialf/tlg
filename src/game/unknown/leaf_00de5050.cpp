/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_hks.h"
#include "tlg_hks_profiler.h"

/* derived name: luaL_checkinteger by its arguments (FUN_00dbf960, its body
 * not written) */
int FUN_00dbf960(lua_State *s, int argument);

/* derived name: the profile library's "beginuserevent" (its entry in the
 * table at 0x16bcea0): the duration event of the index the argument gives
 * begun (hks_beginuserevent), the argument popped; an error when the VM has
 * no debugger object, the index names no event, the event is not a
 * duration one or is already active */
// NONMATCHING: the base zeroes rbx before the debugger test (a phi of 0 and the user object
// reaching the error call); the build folds the 0 into the error block (xor after the call's
// arguments), 10 instructions. A select first, a test of the debugger and its user, the
// lookup after the test and a link-inlined getter were compiled (round 786D).
int FUN_00de5050(lua_State *s)
{
    const int id = FUN_00dbf960(s, 1);
    HksDebugger *debugger = s->global->debugger;
    HksNetworkDebugger *network = debugger ? static_cast<HksNetworkDebugger *>(debugger->user) : 0;
    if (!network)
        FUN_00dbe320(s, "User events are not supported when the VM has no debugger object.");
    HksUserEvent *event = network->GetUserEvent(id);
    if (!event)
        FUN_00dbe320(s, "Event id %d not found", id);
    if (event->m_type != 2)
        FUN_00dbe320(s, "Event %s is not a single-shot event", event->name);
    if (event->m_durationEventActive)
        FUN_00dbe320(s, "The event is already active");
    hks_beginuserevent(s, id);
    pop(s, 1);
    return 0;
}
