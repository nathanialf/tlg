/* src/include/tlg_game_selector013d3ca0.h: a selection of a value by key
 * (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_SELECTOR013D3CA0_H
#define TLG_GAME_SELECTOR013D3CA0_H

#include "tlg_types.h"
#include "tlg_game_array01343a80.h"
#include <functional>

/* derived names: a change from one key to another and its value (12 bytes
 * for a float) */
template <class T> struct Transition013d3ca0 { /* derived name */
    int from;
    int to;
    T value;
};

/* derived names: a key and its value (8 bytes for a float) */
template <class T> struct Keyed013d3ca0 { /* derived name */
    int key;
    T value;
};

/* derived names: a selection of a value by key: a state word (1 from the
 * owner's constructor, FUN_00f2b8b0 for +0x300 of Object016beeb0), the key
 * selected last (0 from it), then three tables: the values for a change
 * from the key selected last to a new key, and two tables of values by key.
 * Two of them at +0x5f0 and +0x640 of FUN_00f602f0's object (the two calls
 * of FUN_013d3ca0 at 0xf60bfc and 0xf60c93, their lambdas reading a float:
 * `vmovss xmm0, [rsi]` at 0x13d6330), one at +0x300 of Object016beeb0
 * (the select inlined in FUN_00f320c0, 0xf32e12 to 0xf33056) */
template <class T> class Selector013d3ca0 /* derived name */
{
  public:
    Selector013d3ca0() : state(1), current(0) {}

    /* the value for a new key handed to `found`, looked up in the
     * changes from the key selected last, then in the two tables by key;
     * false when none of them holds the key */
    bool apply(int key, std::function<void(T)> found, std::function<void()> missing);

    /* a new key selected unless it is the one selected last with the state
     * 0: its value handed to `found`, `missing` called when no table holds
     * it (the function given here, not the lookup's copy); then the key
     * kept and the state made 0. FUN_013d3ca0 for a float */
    void select(int key, std::function<void(T)> found, std::function<void()> missing);

    int state;                                        /* +0x0 */
    int current;                                      /* +0x4 */
    Array01343a80<Transition013d3ca0<T>> transitions; /* +0x8 */
    Array01343a80<Keyed013d3ca0<T>> values20;         /* +0x20 */
    Array01343a80<Keyed013d3ca0<T>> values38;         /* +0x38 */
};

template <class T>
bool Selector013d3ca0<T>::apply(int key, std::function<void(T)> found,
                                std::function<void()> missing)
{
    for (const Transition013d3ca0<T> *transition = transitions.begin(), *end = transitions.end();
         transition != end; ++transition) {
        if (current == transition->from && transition->to == key) {
            found(transition->value);
            return true;
        }
    }
    for (const Keyed013d3ca0<T> *entry = values20.begin(), *end = values20.end(); entry != end;
         ++entry) {
        if (entry->key == key) {
            found(entry->value);
            return true;
        }
    }
    for (const Keyed013d3ca0<T> *entry = values38.begin(), *end = values38.end(); entry != end;
         ++entry) {
        if (entry->key == key) {
            found(entry->value);
            return true;
        }
    }
    return false;
}

template <class T>
void Selector013d3ca0<T>::select(int key, std::function<void(T)> found,
                                 std::function<void()> missing)
{
    if (state == 0 && current == key)
        return;
    if (!apply(key, found, missing))
        missing();
    current = key;
    state = 0;
}

#endif
