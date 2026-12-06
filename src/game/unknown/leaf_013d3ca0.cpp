/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include <functional>

/* derived names: a selection of a value by key, two of them at +0x5f0 and
 * +0x640 of FUN_00f602f0's object (the two calls at 0xf60bfc and 0xf60c93):
 * a state word, the key selected last, then three tables: transitions from
 * the key selected last to a new key (12-byte records: from, to, value)
 * and two tables of values by key (8 bytes each). */
struct Transition013d3ca0 { /* derived name */
    int from;
    int to;
    int value;
};

struct Keyed013d3ca0 { /* derived name */
    int key;
    int value;
};

struct Selector013d3ca0 {                          /* derived name */
    int state;                                     /* +0x0 */
    int current;                                   /* +0x4 */
    Array05943280<Transition013d3ca0> transitions; /* +0x8 */
    Array05943280<Keyed013d3ca0> values20;         /* +0x20 */
    Array05943280<Keyed013d3ca0> values38;         /* +0x38 */
};

/* derived name: the value for a new key handed to `found`, looked up in the
 * transitions from the key selected last, then in the two tables by key;
 * false when none of them holds the key */
static inline bool applySelection(Selector013d3ca0 *self, int key, std::function<void(int)> found,
                                  std::function<void()> missing)
{
    for (const Transition013d3ca0 *transition = self->transitions.begin(),
                                  *end = self->transitions.end();
         transition != end; ++transition) {
        if (self->current == transition->from && transition->to == key) {
            found(transition->value);
            return true;
        }
    }
    for (const Keyed013d3ca0 *entry = self->values20.begin(), *end = self->values20.end();
         entry != end; ++entry) {
        if (entry->key == key) {
            found(entry->value);
            return true;
        }
    }
    for (const Keyed013d3ca0 *entry = self->values38.begin(), *end = self->values38.end();
         entry != end; ++entry) {
        if (entry->key == key) {
            found(entry->value);
            return true;
        }
    }
    return false;
}

/* FUN_013d3ca0: a new key selected unless it is the one selected last with
 * the state 0: its value handed to `found`, `missing` called when no table
 * holds it; then the key kept and the state made 0 */
// NONMATCHING: 526 bytes against 518 (5 compiles): the two copies, the iterator loops and the
// transitions' compare (`cmp ecx, [rax-8]`, the key selected last first) are the base's; left:
// the not-found flag (base `mov r13b, 1` hoisted before the third table's loop, cleared after the call;
// here set in the not-found exit) and `missing`'s null test (base `je` to the shared bad call, here `jne`)
void FUN_013d3ca0(Selector013d3ca0 *self, int key, std::function<void(int)> found,
                  std::function<void()> missing) /* derived name */
{
    if (self->state == 0 && self->current == key)
        return;
    if (!applySelection(self, key, found, missing))
        missing();
    self->current = key;
    self->state = 0;
}
