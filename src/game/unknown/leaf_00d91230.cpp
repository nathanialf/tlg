/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks.h"
#include "tlg_hks_profiler.h"

/* derived names: the debugger's user data as the print reaches it: an
 * object whose slot 6 prints the stack's values for the debugger (`call
 * [rax+0x30]` with the debugger and the count) */
class DebugUser00d91230 /* derived name */
{
  public:
    virtual void slot0();                                 /* derived name; not traced */
    virtual void slot1();                                 /* derived name; not traced */
    virtual void slot2();                                 /* derived name; not traced */
    virtual void slot3();                                 /* derived name; not traced */
    virtual void slot4();                                 /* derived name; not traced */
    virtual void slot5();                                 /* derived name; not traced */
    virtual void print(HksDebugger *debugger, int count); /* derived name: slot 6 */
};

/* derived names: a record of the tag alone, the full buffer handed on */
static inline void writeTag(Writer00dcaee0 *writer, int tag) /* derived name */
{
    FUN_013bcc20(writer, tag);
    if (writer->buffer->full)
        FUN_00dca5c0(writer, 0);
}

/* derived names: the print as an API call timed by the VM's timer, the
 * time of the user's print itself taken out of it: the first counter set
 * to 0 and the cycles up to then counted before the print, the counter
 * put back after it, the print between profiler records 0x26 and 0x27 */
void FUN_00d91230(void *user, HksDebugger *debugger, int count)
{
    const s64 counter = debugger->state->global->apiCounter;
    HksApiTimer timer(debugger->state);
    HksGlobal *global = debugger->state->global;
    global->apiCounter = 0;
    const u64 now = hksReadTimeStampCounter();
    global->apiCycles += now - global->apiLastCycle;
    ++global->apiCalls;
    global->apiLastCycle = now;
    if (Writer00dcaee0 *profiler = debugger->state->global->profiler)
        writeTag(profiler, 0x26);
    static_cast<DebugUser00d91230 *>(user)->print(debugger, count);
    if (Writer00dcaee0 *profiler = debugger->state->global->profiler)
        writeTag(profiler, 0x27);
    global = debugger->state->global;
    global->apiLastCycle = hksReadTimeStampCounter();
    global->apiCounter = counter - 1;
}
