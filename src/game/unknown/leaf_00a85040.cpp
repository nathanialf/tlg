/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b2818.h"

/* derived name: the type of the state the cache makes for this class's
 * nodes (`mov rsi, [0x5828fe0]` at 0xa852da) */
extern Type00503fb0 *D_5828fe0;

/* derived name: the state of one of these nodes in the holder's cache: the
 * cache's item over its own type */
struct Item00a85200 : Item0138e140 { /* derived name */

    static Type00503fb0 *type() /* derived name */
    {
        return D_5828fe0;
    }
};

Object016b2818::~Object016b2818()
{
    held28.clear();
}

/* derived names: slot 5: the node's state found in the holder's cache under
 * its name (made when there is none); from 0 it runs (1) and the held
 * node's state is put back to 0; any state but 0 and 1 ends it there.
 * FUN_00c1b410, then the held node runs, then FUN_00c1b520. */
void Object016b2818::slot5(Holder00c19e60 *holder)
{
    Cache0138e140 *cache = holder->cache;
    if (!cache)
        return;
    Item00a85200 *state = cache->get<Item00a85200>(holder->heap, name);
    if (!state)
        return;
    if (state->state != 1) {
        if (state->state != 0)
            return;
        state->state = 1;
        if (held28.get())
            if (Item0138e140 *child = cache->find(held28.get()->name.index))
                child->state = 0;
    }
    FUN_00c1b410(holder, this, state);
    if (held28.get())
        static_cast<Object016b2818 *>(held28.get())->slot5(holder);
    FUN_00c1b520(holder, this, state);
}
