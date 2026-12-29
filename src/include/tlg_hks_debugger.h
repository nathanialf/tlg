/* src/include/tlg_hks_debugger.h: Havok Script's debugger hooks as the
 * bytes read them: the debugger's user object (the stepper FUN_00d91040
 * sets, moved from leaf_00d91040.cpp), the time a hook spends in the
 * debugger kept out of the API timer's, its profiler records, and the
 * running call's next instruction (FUN_00d91450, FUN_00d92a10, FUN_00d92e50). derived names. */
#ifndef TLG_HKS_DEBUGGER_H
#define TLG_HKS_DEBUGGER_H

#include "tlg_hks.h"
#include "tlg_hks_profiler.h"
#include "tlg_types.h"

/* hksi_luaL_unref (leaf_00d92240.cpp): a registry reference freed */
void FUN_00d92240(lua_State *s, int ref);

/* derived names: the debugger's user object (HksDebugger::user): what the
 * debugger does next once it has stopped, as FUN_00d91450 keeps it (it
 * calls the object's slot 7 with the debugger, the source and the line,
 * and hands the answer to FUN_00d91040): the mode at +0x10, a depth at
 * +0x14 (raised by a call while it steps, FUN_00d92a10) and the state it
 * applies to at +0x18 (null for any); slot 2 asks whether a
 * breakpoint the VM's loop reached stops it (FUN_00d92e50). At +0x8 the
 * instruction a stop is at while one is handled, -1 when it has none, null
 * outside (FUN_00d91450 sets and clears it) */
class Stepper00d91040 /* derived name */
{
  public:
    virtual void slot0();                      /* derived name; not traced */
    virtual void slot1();                      /* derived name; not traced */
    virtual bool slot2(HksDebugger *debugger); /* derived name */
    virtual void slot3();                      /* derived name; not traced */
    virtual void slot4();                      /* derived name; not traced */
    virtual void slot5();                      /* derived name; not traced */
    virtual void slot6();                      /* derived name; not traced */
    /* derived name: what to do at a stop, given the source and the line
     * (the action FUN_00d91040 applies) */
    virtual int slot7(HksDebugger *debugger, const char *source, int line);
    virtual void slot8(); /* derived name; not traced */
    /* derived name: whether a call of the function stops (FUN_00d92a10) */
    virtual bool slot9(HksDebugger *debugger, struct CClosure00dca9c0 *function);
    virtual void slot10(); /* derived name; not traced */
    /* derived name: what to do at an error thrown, given the source and
     * the line, the error's code and its message (FUN_00d92440) */
    virtual int slot11(HksDebugger *debugger, const char *source, int line, int code,
                       const char *message);
    virtual void slot12(); /* derived name; not traced */
    /* derived name: a function's code loaded from a chunk (FUN_00d97c30) */
    virtual void slot13(HksDebugger *debugger, lua_State *state, HksProto *proto);

    const u32 *stopPc; /* +0x8 */
    int mode;          /* +0x10 */
    int depth;         /* +0x14 */
    lua_State *state;  /* +0x18 */
    /* +0x20, derived name: a count for each call level (modulo 64), the
     * level's cleared when a call is made at it (FUN_00d92a10) */
    int levelCounts[64];
};

/* derived name: the debugger's answer applied (leaf_00d91040.cpp) */
void FUN_00d91040(Stepper00d91040 *self, HksDebugger *debugger, int action);

/* derived name: the debugger stopped (leaf_00d91450.cpp) */
void FUN_00d91450(Stepper00d91040 *stepper, HksDebugger *debugger);

/* derived name: the API counter cleared for the debugger's time (the
 * hook's own API timer running): the cycles to here counted as an API
 * call's (FUN_00d91450, FUN_00d92a10, FUN_00d92e50) */
static inline void pauseApiTimer(HksGlobal *global)
{
    global->apiCounter = 0;
    const u64 now = hksReadTimeStampCounter();
    global->apiCycles += now - global->apiLastCycle;
    ++global->apiCalls;
    global->apiLastCycle = now;
}

/* derived name: the debugger's time ended: the counter read again from
 * now, the API counter its value before the hook less one (the hook's own
 * call, which its timer's end counts back) */
static inline void resumeApiTimer(HksGlobal *global, s64 counter)
{
    global->apiLastCycle = hksReadTimeStampCounter();
    global->apiCounter = counter - 1;
}

/* derived name: a profiler record of a tag (0x26 entering the debugger,
 * 0x27 leaving it), a buffer that came out full handed to FUN_00dca5c0 */
static inline void profileRecord(lua_State *s, unsigned tag)
{
    if (Writer00dcaee0 *writer = s->global->profiler) {
        FUN_013bcc20(writer, tag);
        if (writer->buffer->full)
            FUN_00dca5c0(writer, 0);
    }
}

/* derived name: the running call's next instruction (its level the
 * state's depth): null unless it runs a script function (tag 9), the
 * marked call's instruction when the state marks that level */
static inline const u32 *runningPc(lua_State *s, int level)
{
    if (level < 0 || (s->base[-1].type & 0xf) != 9)
        return 0;
    if (s->unknown40 == level)
        return s->unknown38;
    return s->pc;
}

/* derived name: the stop's instruction kept in the user object unless
 * one is kept already: the running call's, -1 for none; the object
 * returned when it was kept here, for the caller to clear at its end,
 * else null (FUN_00d91450, FUN_00d92a10) */
static inline Stepper00d91040 *markStop(Stepper00d91040 *stepper, lua_State *s)
{
    if (stepper->stopPc)
        return 0;
    /* the first record is read into its own value here; the base loads the
     * running one (+0x28) and subtracts the first (+0x18) from it
     * (0xd915d7 in FUN_00d91450, 0xd926ea in FUN_00d92440) */
    const HksCallInfo *const callInfos = s->callInfos;
    const u32 *pc = runningPc(s, s->callInfo - callInfos);
    stepper->stopPc = pc ? pc : reinterpret_cast<const u32 *>(-1);
    return stepper;
}

/* derived name: whether the call at a depth runs a script function (tag
 * 9; moved from leaf_00ddb700.cpp) */
static inline bool isScriptCall(lua_State *s, int level)
{
    return ((*frameBaseSlot(s, level))[-1].type & 0xf) == 9;
}

/* derived name: the next instruction of the call at a depth: null unless
 * it runs a script function, the instruction before it for a call below
 * the running one (unless that is the function's first; moved from
 * leaf_00ddb700.cpp; the base inlines it in FUN_00ddacb0 too, 0xddad24) */
inline const u32 *callPc(lua_State *s, int level)
{
    if (!isScriptCall(s, level))
        return 0;
    if (s->unknown40 == level)
        return s->unknown38;
    if (level == callDepth(s))
        return s->pc;
    const HksCallInfo *next = &s->callInfos[level + 1];
    const u32 *pc = next->savedPc;
    if (pc && pc != static_cast<HksClosure *>(next->base[-1].value.pointer)->proto->code)
        --pc;
    return pc;
}

/* derived name: whether any call on the state's stack runs a script
 * function (FUN_00d92440) */
static inline bool hasScriptCall(lua_State *s)
{
    for (int level = callDepth(s); level >= 0; --level)
        if (isScriptCall(s, level))
            return true;
    return false;
}

/* derived name: a stop begun at an instruction (the running call's own
 * when none is given): the state's marked call moved aside, the state
 * flagged as stopped, the instruction marked at the running level, the
 * debugger one level deeper (FUN_00d92440, FUN_00d92a10, FUN_00d92e50) */
static inline void beginStop(HksDebugger *debugger, lua_State *s, const u32 *pc)
{
    if (s->unknown40 != -2) {
        debugger->savedPc = s->unknown38;
        debugger->savedLevel = s->unknown40;
        s->unknown38 = 0;
        s->unknown40 = -2;
    }
    if (!s->debugging) {
        debugger->setDebugging = true;
        s->debugging = true;
    }
    const int level = callDepth(s);
    s->unknown38 = pc ? pc : runningPc(s, level);
    s->unknown40 = level;
    ++debugger->depth;
}

/* derived name: a stop ended: the mark and the flag put back, the
 * registry reference freed and the level left */
static inline void endStop(HksDebugger *debugger, lua_State *s)
{
    s->unknown38 = 0;
    s->unknown40 = -2;
    if (debugger->savedLevel != -2) {
        s->unknown38 = debugger->savedPc;
        s->unknown40 = debugger->savedLevel;
        debugger->savedLevel = -2;
        debugger->savedPc = 0;
    }
    if (debugger->setDebugging) {
        debugger->setDebugging = false;
        s->debugging = false;
    }
    FUN_00d92240(s, debugger->reference);
    debugger->reference = -2;
    --debugger->depth;
}

/* derived name: the debugger stopped at an instruction: FUN_00d91450 run
 * inside the stop (FUN_00d92a10, FUN_00d92e50) */
static inline void stopInDebugger(HksDebugger *debugger, lua_State *s, const u32 *pc)
{
    beginStop(debugger, s, pc);
    FUN_00d91450(static_cast<Stepper00d91040 *>(debugger->user), debugger);
    endStop(debugger, s);
}

#endif
