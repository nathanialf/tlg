/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks.h"
#include "tlg_hks_debugger.h"

/* derived name: whether the user object stops at the breakpoint, asked
 * in the debugger's time: an API call's timer on the state, the API
 * counter paused through the question */
static inline bool stopsAt(HksDebugger *debugger, lua_State *s, Stepper00d91040 *stepper)
{
    const s64 counter = s->global->apiCounter;
    HksApiTimer timer(s);
    pauseApiTimer(debugger->state->global);
    profileRecord(debugger->state, 0x26);
    const bool stop = stepper->slot2(debugger);
    profileRecord(debugger->state, 0x27);
    resumeApiTimer(debugger->state->global, counter);
    return stop;
}

/* derived names: a breakpoint the VM's loops reached (FUN_0149ada0,
 * FUN_014a29e0, FUN_014a8fa0), outside a hook already running: the state
 * and the instruction kept, the user object asked in the debugger's time
 * whether it stops; if so the state's marked call moved aside, the state
 * flagged as stopped, the instruction (the running call's own when none is
 * given) marked at the running level for the debugger, then all put back,
 * the registry reference freed and the frame's base handed back, since
 * the debugger may have moved the stack */
void FUN_00d92e50(HksDebugger *debugger, lua_State *s, const u32 *pc, HksObject **base)
{
    if (debugger->depth)
        return;
    debugger->depth = 1;
    debugger->state = s;
    debugger->stopPc = pc;
    Stepper00d91040 *stepper = static_cast<Stepper00d91040 *>(debugger->user);
    if (stopsAt(debugger, s, stepper)) {
        stopInDebugger(debugger, s, pc);
        *base = s->base;
    }
    --debugger->depth;
    debugger->state = 0;
}
