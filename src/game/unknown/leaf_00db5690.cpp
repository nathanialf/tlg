/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_compiler00da5b20.h"

/* derived names: the callees, not written: what the log's events make of
 * it (0 when it is complete, 2 when it is dropped) and the pass of the log
 * on top to the listener (or into the log below it) */
int FUN_00db47a0(int *state, EventLog016bb578 *log, Name016bb0c0 **strings, u64 stringCount);
void FUN_00db4b00(Object016bb578 *self);

// NONMATCHING: after an event that is not 0x80 the base, on a judgement of 0, tests the result again for 1
// or 2 (`dec eax; cmp eax, 2; jb`, dead) before it calls FUN_00db4b00: a switch of cases 1 and 2 left after
// the test, not found; the rest equal at stage 1
/* derived name: records an event: 0x7f opens a log with it; with no log
 * open the event is the listener's at once (returns 1); otherwise it goes
 * into the log on top, and when the log has no events still to come (a
 * 0x80 event while none are, or any other event) the log is judged: passed
 * on, or for a 0x80 event dropped */
int FUN_00db5690(Object016bb578 *self, Event016bb0c0 event)
{
    if (event.kind == 0x7f) {
        new (self->logs.push()) EventLog016bb578(self->state, event);
        return 0;
    }
    if (event.kind == 0x80) {
        if (self->logs.count == 0)
            return 1;
        EventLog016bb578 *log = self->logs.top;
        if (log->pending) {
            --log->pending;
            log->events.push(event);
            return 0;
        }
        log->events.push(event);
        int result = FUN_00db47a0(&log->state, log, self->strings, self->stringCount);
        if (static_cast<u32>(result) <= 1)
            FUN_00db4b00(self);
        else if (result == 2)
            self->logs.destroyTop();
        return 0;
    }
    if (self->logs.count == 0)
        return 1;
    EventLog016bb578 *log = self->logs.top;
    u64 pending = log->pending;
    log->events.push(event);
    if (pending == 0 && FUN_00db47a0(&log->state, log, self->strings, self->stringCount) == 0)
        FUN_00db4b00(self);
    return 0;
}
