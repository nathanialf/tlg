/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_hks.h"
#include "tlg_hks_profiler.h"

/* derived name: luaL_checkinteger by its arguments (FUN_00dbf960, its body
 * not written) */
int FUN_00dbf960(lua_State *s, int argument);

/* derived name: the profile library's "fireuserevent" (its entry in the
 * table at 0x16bce90): the user event of the index the first argument
 * gives fired, a single-shot event alone, a value event with the number of
 * the second argument (hks_fireuserevent's two forms); the arguments
 * popped; an error when the VM has no debugger object, the index names no
 * event or the event is not of the form called */
// NONMATCHING: the base zeroes rbx before the debugger test (a phi of 0 and the user object
// reaching the error call); the build folds the 0 into the error block (xor after the call's
// arguments), 10 instructions. A select first, a test of the debugger and its user, the
// lookup after the test and a link-inlined getter were compiled (round 786D).
// The value write's byte swap is leaf_00dcaee0.cpp's class (the base copies the value four
// times, then shifts, masks and ors each as a group).
int FUN_00de4c30(lua_State *s)
{
    const int id = FUN_00dbf960(s, 1);
    HksDebugger *debugger = s->global->debugger;
    HksNetworkDebugger *network = debugger ? static_cast<HksNetworkDebugger *>(debugger->user) : 0;
    if (!network)
        FUN_00dbe320(s, "User events are not supported when the VM has no debugger object.");
    HksUserEvent *event = network->GetUserEvent(id);
    if (!event)
        FUN_00dbe320(s, "Event id %d not found", id);
    if (argumentCount(s) >= 2) {
        const float value = luaL_checknumber(s, 2);
        if (event->m_type != 1)
            FUN_00dbe320(s, "Event %s is not a value event", event->name);
        hks_fireuserevent(s, id, value);
        pop(s, 2);
    } else {
        if (event->m_type != 0)
            FUN_00dbe320(s, "Event %s is not a single-shot event", event->name);
        hks_fireuserevent(s, id);
        pop(s, 1);
    }
    return 0;
}
