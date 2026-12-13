/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b8188.h"

Object016b8188::~Object016b8188()
{
    children.removeAll();
}

/* derived name: the type of the state the cache makes for this class's
 * nodes (`mov rsi, [0x59381b8]` at 0xc1d241) */
extern Type00503fb0 *D_59381b8;

/* derived names: the state of one of these nodes in the holder's cache: the
 * cache's item, then the child asked for at +0x38 and the child chosen at
 * +0x3c (both -1 with no children) */
struct Item00c1d170 : Item0138e140 { /* derived name */

    static Type00503fb0 *type() /* derived name */
    {
        return D_59381b8;
    }

    int wanted;  /* +0x38 (derived name) */
    int current; /* +0x3c (derived name) */
};

/* derived names: slot 5: the node's state found in the holder's cache under
 * its name (made when there is none); from 0 a child is chosen, at random
 * with bit 0 of +0x28, else the one asked for (the last at most, the first
 * when none is), and every child's state is put back to 0; with no children
 * the state is 2. Unless the holder is marked, the chosen child runs between
 * FUN_00c1b410 and FUN_00c1b520 and the state takes its state */
// NONMATCHING: in a mini with the get's units and leaf_00c1b410.cpp (c1400/p93c0.sh), 961 bytes for
// 1002 (1 compile). First: the asked child's clamp: the base keeps `last` in memory and loads through
// a select of its address and +0x38's (`cmp edx, eax; cmovl rdx, rcx; mov ecx, [rdx]`, 0xc1d3e9: SROA
// did not speculate the load), the build selects the values; then the get's registers (the stack
// guard's address in r12, the holder in r14) and the rand() path's
void Object016b8188::slot5(Holder00c19e60 *holder)
{
    Cache0138e140 *cache = holder->cache;
    if (!cache)
        return;
    Item00c1d170 *state = cache->get<Item00c1d170>(holder->heap, name);
    if (!state)
        return;
    if (state->state != 1) {
        if (state->state != 0)
            return;
        if (children.size() == 0) {
            state->wanted = -1;
            state->current = -1;
            state->state = 2;
            return;
        }
        if (flags28 & 1) {
            state->current = rand() % children.size();
        } else {
            const int last = children.size() - 1;
            state->current = state->wanted < 0 ? 0 : std::min(last, state->wanted);
        }
        for (unsigned i = 0; i < children.size(); ++i)
            if (Item0138e140 *child = cache->find(children.at(i).get()->name.index))
                child->state = 0;
    }
    if (holder->mark0 == 0x464c4358)
        return;
    FUN_00c1b410(holder, this, state);
    static_cast<Object016b8188 *>(children.at(state->current).get())->slot5(holder);
    state->state = cache->known(children.at(state->current).get()->name.index)->state;
    FUN_00c1b520(holder, this, state);
}
