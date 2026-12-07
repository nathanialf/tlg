/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_compiler00da5b20.h"

/* derived name: the kinds of the four events that close the pattern */
extern const int D_1557380[4];

typedef ChunkStack<Event016bb0c0, 32> EventStack016bb578; /* derived name */

/* derived name: moves a walk of a log's events to the next event: into the
 * next chunk after the last element of one, ended (both cleared) at the
 * next free element (the walk of FUN_00db4b00), counting the events
 * passed; a walk that has ended stays where it is */
static inline void nextEvent(EventStack016bb578 &events, EventStack016bb578::Chunk *&chunk,
                             Event016bb0c0 *&e, u32 &position)
{
    if (!e)
        return;
    if (e == chunk->start + 31) {
        chunk = chunk->next;
        e = chunk ? chunk->start : 0;
    } else
        ++e;
    ++position;
    if (e == events.free) {
        e = 0;
        chunk = 0;
    }
}

// NONMATCHING: 2/314, 1265 bytes for 858: the states' tests equal to the base up to registers; the walk past
// the six opening events is unrolled here where the base keeps a loop whose count of events passed is
// raised only when the walk moves to an event (not when it ends), so not counted: the step's form not found
/* derived name: judges a log as its events come (FUN_00db5690): the state
 * 0 waits for six events and the fourth's name among the strings, 1 checks
 * the opening kinds (0x7f 0x81 0x76 0x4a 0x3a 0x4f), 2 waits for a closing
 * 0x80 event, walks the nested level the sixth event opens (0x4f in, 0x50
 * out) and wants exactly the four closing kinds after it. Returns 1 while
 * the log is still open, 2 when the pattern is complete (state 4), 0 when
 * it is not the pattern (state 3) */
int FUN_00db47a0(int *state, EventLog016bb578 *log, HksString **strings, u64 stringCount)
{
    switch (*state) {
    case 0: {
        if (log->events.count < 6)
            return 1;
        Event016bb0c0 &named = log->events.at(3);
        if (named.kind == 0x4a) {
            HksString *name = *reinterpret_cast<HksString **>(named.value.arguments);
            for (u64 i = 0; i < stringCount; ++i) {
                if (name == strings[i]) {
                    *state = 1;
                    goto opening;
                }
            }
        }
        *state = 3;
        return 0;
    }
    case 1:
    opening:
        if (log->events.at(0).kind != 0x7f || log->events.at(1).kind != 0x81 ||
            log->events.at(2).kind != 0x76 || log->events.at(3).kind != 0x4a ||
            log->events.at(4).kind != 0x3a || log->events.at(5).kind != 0x4f) {
            *state = 3;
            return 0;
        }
        *state = 2;
    case 2: {
        if (log->events.top->kind != 0x80)
            return 1;
        EventStack016bb578::Chunk *chunk = 0;
        Event016bb0c0 *e = 0;
        if (log->events.top) {
            chunk = log->events.first;
            e = chunk->start;
        }
        u32 position = 0;
        for (int i = 0; i < 6; ++i)
            nextEvent(log->events, chunk, e, position);
        s64 depth = 1;
        while (depth != 0) {
            if (!e)
                return 1;
            if (e->kind == 0x4f)
                ++depth;
            else if (e->kind == 0x50)
                --depth;
            nextEvent(log->events, chunk, e, position);
        }
        if (position + sizeof(D_1557380) / sizeof(D_1557380[0]) != log->events.count) {
            *state = 3;
            return 0;
        }
        for (size_t k = 0; k < sizeof(D_1557380) / sizeof(D_1557380[0]); ++k) {
            if (e->kind != D_1557380[k]) {
                *state = 3;
                return 0;
            }
            nextEvent(log->events, chunk, e, position);
        }
        *state = 4;
    }
    case 4:
        return 2;
    }
    return 0;
}
