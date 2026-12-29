/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks.h"
#include "tlg_hks_debugger.h"

/* derived name: the debugger stopped at an error, in the debugger's
 * time (as FUN_00d91450 at a breakpoint): the running call described, the
 * user object asked what to do given the error and its answer applied */
static inline void stoppedAtError(Stepper00d91040 *stepper, HksDebugger *debugger, int code,
                                  const char *message)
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
    FUN_00d91040(stepper, debugger,
                 stepper->slot11(debugger, ar.short_src, ar.currentline, code, message));
    profileRecord(debugger->state, 0x27);
    resumeApiTimer(debugger->state->global, counter);
    if (marking)
        marking->stopPc = 0;
}

/* derived names: an error thrown (FUN_00db3c80: its code and its message,
 * null when the value is not a string), outside a hook already running and
 * while a script function is on the stack: the debugger stops at the
 * running call's instruction */
// NONMATCHING: 329 of 331 instructions, 1478 bytes for 1478 (round 1459E). Left: FUN_00d91450's residual,
// the two addresses GVN's PRE copies into the stop-already-kept path come in the other order (base +0x18
// first).
// Refuted, markStop as `s->callInfo - s->callInfos` with hksi_lua_getstack as it stands: 317 of 331
// (round 3006F); with getstack reading callInfos first besides: 299 of 331 (round 3004F)
void FUN_00d92440(HksDebugger *debugger, lua_State *s, int code, const char *message)
{
    if (debugger->depth || !hasScriptCall(s))
        return;
    debugger->depth = 1;
    debugger->state = s;
    beginStop(debugger, s, 0);
    stoppedAtError(static_cast<Stepper00d91040 *>(debugger->user), debugger, code, message);
    endStop(debugger, s);
    --debugger->depth;
    debugger->state = 0;
}
