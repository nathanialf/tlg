/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks.h"
#include "tlg_hks_debugger.h"

/* derived names: the debugger stopped (FUN_00d92a10, FUN_00d92e50), in the
 * debugger's time: an API call's timer on the state, the API counter
 * paused; the stop's instruction kept in the user object unless one is
 * kept already (the running call's, -1 for none; cleared at the end), the
 * running call described ("nSlu": its name, source and line), the user object
 * asked what to do there and its answer applied */
// NONMATCHING: 235 of 237 instructions, 1064 bytes for 1064 (round 1459E). Left: on the path where a stop
// is kept already (0xd915cb), the two record addresses GVN's PRE copies there for hksi_lua_getstack's loop
// come callInfo (+0x28) first; the base forms +0x18 first. Making getstack read callInfos first flips them
// but moves markStop's own address forms (209/237): the order comes from getstack's GEP order in its block.
// Refuted, markStop as `s->callInfo - s->callInfos` with hksi_lua_getstack as it stands: 228 of 237
// (round 3006F); with getstack reading callInfos first besides: 210 of 237 (round 3004F)
void FUN_00d91450(Stepper00d91040 *stepper, HksDebugger *debugger)
{
    const s64 counter = debugger->state->global->apiCounter;
    HksApiTimer timer(debugger->state);
    pauseApiTimer(debugger->state->global);
    profileRecord(debugger->state, 0x26);
    lua_State *s = debugger->state;
    Stepper00d91040 *marking = markStop(stepper, s);
    lua_Debug ar;
    hksi_lua_getstack(s, 0, &ar);
    FUN_00d908f0(s, "nSlu", &ar);
    FUN_00d91040(stepper, debugger, stepper->slot7(debugger, ar.short_src, ar.currentline));
    profileRecord(s, 0x27);
    resumeApiTimer(debugger->state->global, counter);
    if (marking)
        marking->stopPc = 0;
}
