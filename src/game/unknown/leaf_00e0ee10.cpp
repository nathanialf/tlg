/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_game_cache0138e140.h"
#include "tlg_game_object00c19c80.h"
#include "tlg_game_object0134f620.h"
#include "tlg_game_object016b9108.h"

/* derived names: the class whose vtable is at 0x16bd768
 * (config/vtables.derived.base.txt, stored by FUN_00e0eb00 FUN_00e0ee10), derived
 * from Object016b9108: its slots 2 to 4 are the base's, slot 5 runs the
 * children in turn (FUN_00e0efb0), slot 6 is FUN_00c1b350. Its own fields from
 * +0x24 are traced only where its destructor tears them down (the array of
 * counted references at +0x28); the rest are not traced. */
class Object016bd768 : public Object016b9108 /* derived name */
{
  public:
    virtual ~Object016bd768();
    virtual void slot5(Holder00c19e60 *holder); /* derived name: FUN_00e0efb0 */
    virtual void slot6();                       /* derived name; FUN_00c1b350, not traced */

  private:
    u8 unknown24[0x4];
    Object0134f620 references28; /* +0x28: emptied by the destructor's body */
};

/* derived name: the complete destructor: the references are dropped and
 * the count cleared in the body (the block kept), then the array's
 * destructor FUN_0134f620 runs out of line and the base's destructor is
 * inlined (its vptr store, then the two names). FUN_00e0ef90, slot 1, is the
 * deleting one. The destructor is the class's key function, so this file
 * emits the vtable. */
Object016bd768::~Object016bd768()
{
    references28.removeAll();
}

/* derived name: the type of the state the cache makes for this class's
 * nodes (`mov rsi, [0x598ca90]` at 0xe0f089) */
extern Type00503fb0 *D_598ca90;

/* derived names: the state of one of these nodes in the holder's cache: the
 * cache's item, then the child left running at +0x38 (-1 for none) */
struct Item00e0efb0 : Item0138e140 { /* derived name */

    static Type00503fb0 *type() /* derived name */
    {
        return D_598ca90;
    }

    int running; /* +0x38 (derived name) */
};

/* derived names: slot 5: the node's state found in the holder's cache under
 * its name (made when there is none); from 0 it is 1 with no child running
 * and every child's state put back to 0 (3 with no children); in 1 the
 * children run in turn between FUN_00c1b410 and FUN_00c1b520: one that ends
 * in 0 or 3 is put back to 0 and the next runs (the node 3 after the last),
 * one in 1 is left running (the one running before put back to 0), one in 2
 * makes the node 2; any other state runs the child again */
// NONMATCHING: in a mini with the get's units and leaf_00c1b410.cpp (c1400/p93c0.sh) 1189 bytes for
// 1232, 139/315 (3 compiles; the children's loop's index 64-bit and the end flag a phi as the base's).
// Left: the base holds &state->running (+0x38) from before the loop (`lea rcx, [r14+0x38]` in both
// entries, 0xe0f223 and 0xe0f2ba; the build reloads the state, as the first draft with a `done` flag
// tested at the loop's end did not; round 1407C: e0f960's switch with a `done` flag declared in the
// loop's body gives the same 1189 bytes and 139/315, &state->running still reloaded), the end flag 32-bit
// in the base (`mov edx, 1; test edx, edx`), and the empty node's state 3 placed after the reset loop
void Object016bd768::slot5(Holder00c19e60 *holder)
{
    Cache0138e140 *cache = holder->cache;
    if (!cache)
        return;
    Item00e0efb0 *state = cache->get<Item00e0efb0>(holder->heap, name);
    if (!state)
        return;
    if (state->state == 0) {
        if (references28.size() == 0) {
            state->state = 3;
            return;
        }
        state->running = -1;
        state->state = 1;
        for (unsigned i = 0; i < references28.size(); ++i)
            if (Item0138e140 *child = cache->find(references28.at(i).get()->name.index))
                child->state = 0;
    } else if (state->state != 1) {
        return;
    }
    FUN_00c1b410(holder, this, state);
    for (int i = 0;;) {
        static_cast<Object016bd768 *>(references28.at(i).get())->slot5(holder);
        const int result = cache->known(references28.at(i).get()->name.index)->state;
        if (result == 0 || result == 3) {
            bool last = false;
            if (i + 1 == static_cast<int>(references28.size())) {
                state->state = 3;
                last = true;
            }
            if (Item0138e140 *child = cache->find(references28.at(i).get()->name.index))
                child->state = 0;
            if (last)
                break;
            ++i;
        } else if (result == 1) {
            if (state->running >= 0 && state->running != i)
                if (Item0138e140 *child =
                        cache->find(references28.at(state->running).get()->name.index))
                    child->state = 0;
            state->running = i;
            state->state = 1;
            break;
        } else if (result == 2) {
            state->state = 2;
            break;
        }
    }
    FUN_00c1b520(holder, this, state);
}
