/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks.h"
#include "tlg_hks_debugger.h"

/* derived name: whether the user object stops at a call of the function,
 * asked in the debugger's time: an API call's timer on the state, the API
 * counter paused through the question, the stop's instruction kept in the
 * user object meanwhile */
static inline bool stopsAtCall(HksDebugger *debugger, lua_State *s, Stepper00d91040 *stepper,
                               CClosure00dca9c0 *function)
{
    const s64 counter = s->global->apiCounter;
    HksApiTimer timer(s);
    pauseApiTimer(debugger->state->global);
    profileRecord(debugger->state, 0x26);
    Stepper00d91040 *marking = markStop(stepper, debugger->state);
    const bool stop = stepper->slot9(debugger, function);
    profileRecord(debugger->state, 0x27);
    resumeApiTimer(debugger->state->global, counter);
    if (marking)
        marking->stopPc = 0;
    return stop;
}

/* derived names: a call the VM makes (FUN_00dd60c0 and the VM's loops),
 * outside a hook already running: the count of the call's level cleared;
 * a step that applies to the state goes one call deeper; while the user
 * object steps it is asked whether the call stops, and if so the debugger
 * stops at the instruction (FUN_00d92e50's stop) */
void FUN_00d92a10(HksDebugger *debugger, lua_State *s, const u32 *pc, CClosure00dca9c0 *function)
{
    if (debugger->depth)
        return;
    static_cast<Stepper00d91040 *>(debugger->user)->levelCounts[callDepth(s) % 64] = 0;
    if (!debugger->depth) {
        Stepper00d91040 *stepper = static_cast<Stepper00d91040 *>(debugger->user);
        if (stepper->mode && (!stepper->state || stepper->state == s))
            ++stepper->depth;
    }
    ++debugger->depth;
    debugger->state = s;
    Stepper00d91040 *stepper = static_cast<Stepper00d91040 *>(debugger->user);
    if (stepper->mode && stopsAtCall(debugger, s, stepper, function))
        stopInDebugger(debugger, s, pc);
    debugger->state = 0;
    --debugger->depth;
}
