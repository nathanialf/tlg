/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_compiler00da5b20.h"
#include "tlg_game_scriptcode.h"

/* derived name: the kinds of the four events that close the pattern */
extern const int D_1557380[4];

typedef ChunkStack<Event016bb0c0, 32> EventStack016bb578; /* derived name */

/* derived name: moves a walk of a log's events to the next event, ended at
 * the next free element; a walk that has ended stays where it is */
static inline void nextEvent(EventStack016bb578::CountingIterator &events)
{
    if (events.get() && events.next() == events.end())
        events.clear();
}

// NONMATCHING: 198 of 212, 858 of 858 bytes (round 2778E): seven pairs of instructions stand the other way
// round, the base clearing the walk's element ahead of its chunk (0xdb48d7, 0xdb4905, 0xdb4971, 0xdb49f3,
// 0xdb4a02, 0xdb4a88, 0xdb4a9b), this build the chunk first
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
        bool found = false;
        if (named.kind == 0x4a) {
            for (u64 i = 0; i < stringCount; ++i) {
                if (*reinterpret_cast<HksString **>(named.value.arguments) == strings[i]) {
                    found = true;
                    break;
                }
            }
        }
        if (!found) {
            *state = 3;
            return 0;
        }
        *state = 1;
    }
    case 1: {
        const Event016bb0c0 *first = &log->events.at(0);
        if (first[0].kind != 0x7f || first[1].kind != 0x81 || first[2].kind != 0x76 ||
            first[3].kind != 0x4a || first[4].kind != 0x3a || first[5].kind != 0x4f) {
            *state = 3;
            return 0;
        }
        *state = 2;
    }
    case 2: {
        if (log->events.top->kind != 0x80)
            return 1;
        EventStack016bb578::CountingIterator events(&log->events);
        u32 passed;
        do {
            passed = events.index;
            nextEvent(events);
        } while (passed != 5);
        s64 depth = 1;
        while (depth != 0) {
            if (!events.get())
                return 1;
            if (events.get()->kind == 0x4f)
                ++depth;
            else if (events.get()->kind == 0x50)
                --depth;
            nextEvent(events);
        }
        if (events.index + sizeof(D_1557380) / sizeof(D_1557380[0]) != log->events.count) {
            *state = 3;
            return 0;
        }
        size_t k = 0;
        while (k < sizeof(D_1557380) / sizeof(D_1557380[0])) {
            if (events.get()->kind != D_1557380[k++]) {
                *state = 3;
                return 0;
            }
            nextEvent(events);
        }
        *state = 4;
    }
    case 4:
        return 2;
    }
    return 0;
}
