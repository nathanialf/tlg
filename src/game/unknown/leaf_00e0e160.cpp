/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016bd6d8.h"

/* derived name: the constructor (FUN_00e0e070): the base built from the
 * name, the reference empty; then the body: 2 at +0x24, the reference
 * emptied by an exchange (its first attempt peeled: the null just stored),
 * the loop mode cleared */
Object016bd6d8::Object016bd6d8(const Name &name) : Object016b9108(name), held30()
{
    unknown24 = 2;
    held30.clear();
    loopMode = 0;
}

Object016bd6d8::~Object016bd6d8()
{
    held30.clear();
}

/* derived names: slot 5, FUN_00e0e320: the node runs its child up to eleven
 * times. Its state is found in the holder's cache under its name; from 0 it
 * runs (1) and the child's state is put back to 0. FUN_00c1b410 runs, then,
 * with a child, the child runs: a child that ended (2 or 3) is put back to 0
 * and runs again, one at 1 or 0 gives the node its state and stops the
 * rounds, any other state runs it again. FUN_00c1b520 ends the run, one
 * call for every way out (the base's 0xe0e4af: the stopping states store and
 * leave the loop to it). */
void Object016bd6d8::slot5(Holder00c19e60 *holder)
{
    Cache0138e140 *cache = holder->cache;
    if (!cache)
        return;
    Item0138e140 *state = cache->get<Item0138e140>(holder->heap, name);
    if (!state)
        return;
    if (state->state != 1) {
        if (state->state != 0)
            return;
        state->state = 1;
        if (held30.get())
            if (Item0138e140 *child = cache->find(held30.get()->name.index))
                child->state = 0;
    }
    FUN_00c1b410(holder, this, state);
    if (held30.get()) {
        for (unsigned i = 0; i < 11; ++i) {
            /* a node of the machine (slot 5 runs it) */
            static_cast<Object016bd6d8 *>(held30.get())->slot5(holder);
            switch (cache->find(held30.get()->name.index)->state) {
            case 0:
                state->state = 0;
                goto finished;
            case 1:
                state->state = 1;
                goto finished;
            case 2:
            case 3:
                if (Item0138e140 *child = cache->find(held30.get()->name.index))
                    child->state = 0;
                break;
            }
        }
    }
finished:
    FUN_00c1b520(holder, this, state);
}
