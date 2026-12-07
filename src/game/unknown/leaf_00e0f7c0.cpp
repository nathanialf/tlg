/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_game_cache0138e140.h"
#include "tlg_game_object00c19c80.h"
#include "tlg_game_object0134f620.h"
#include "tlg_game_object016b9108.h"

/* derived names: the class whose vtable is at 0x16bd7e8
 * (config/vtables.derived.base.txt, stored by FUN_00e0f4b0 FUN_00e0f7c0), derived
 * from Object016b9108: its slots 2 to 4 are the base's, slot 5 runs the
 * children in order (FUN_00e0f960), slot 6 is FUN_00c1b350. Its own fields from
 * +0x24 are traced only where its destructor tears them down (the array of
 * counted references at +0x28); the rest are not traced. */
class Object016bd7e8 : public Object016b9108 /* derived name */
{
  public:
    virtual ~Object016bd7e8();
    virtual void slot5(Holder00c19e60 *holder); /* derived name: FUN_00e0f960 */
    virtual void slot6();                       /* derived name; FUN_00c1b350, not traced */

  private:
    u8 unknown24[0x4];
    Object0134f620 references28; /* +0x28: emptied by the destructor's body */
};

/* derived name: the complete destructor: the references are dropped and
 * the count cleared in the body (the block kept), then the array's
 * destructor FUN_0134f620 runs out of line and the base's destructor is
 * inlined (its vptr store, then the two names). FUN_00e0f940, slot 1, is the
 * deleting one. The destructor is the class's key function, so this file
 * emits the vtable. */
Object016bd7e8::~Object016bd7e8()
{
    references28.removeAll();
}

/* derived name: the type of the state the cache makes for this class's
 * nodes (`mov rsi, [0x598cac0]` at 0xe0fa29) */
extern Type00503fb0 *D_598cac0;

/* derived names: the state of one of these nodes in the holder's cache: the
 * cache's item, then the child running at +0x38 */
struct Item00e0f960 : Item0138e140 { /* derived name */

    static Type00503fb0 *type() /* derived name */
    {
        return D_598cac0;
    }

    int current; /* +0x38 (derived name) */
};

/* derived names: slot 5: the node's state found in the holder's cache under
 * its name (made when there is none); from 0 it is 1 at the first child with
 * every child's state put back to 0 (2 with no children); in 1 the children
 * run in order between FUN_00c1b410 and FUN_00c1b520: one that ends in 2
 * moves to the next (the node 2 after the last), one in 0, 1 or 3 gives the
 * node its state; any other state runs the child again */
void Object016bd7e8::slot5(Holder00c19e60 *holder)
{
    Cache0138e140 *cache = holder->cache;
    if (!cache)
        return;
    Item00e0f960 *state = cache->get<Item00e0f960>(holder->heap, name);
    if (!state)
        return;
    if (state->state == 0) {
        if (references28.size() == 0) {
            state->state = 2;
            return;
        }
        state->current = 0;
        state->state = 1;
        for (unsigned i = 0; i < references28.size(); ++i)
            if (Item0138e140 *child = cache->find(references28.at(i).get()->name.index))
                child->state = 0;
    } else if (state->state != 1) {
        return;
    }
    FUN_00c1b410(holder, this, state);
    for (;;) {
        static_cast<Object016bd7e8 *>(references28.at(state->current).get())->slot5(holder);
        bool done = true;
        switch (cache->known(references28.at(state->current).get()->name.index)->state) {
        case 0:
            state->state = 0;
            break;
        case 1:
            state->state = 1;
            break;
        case 2: {
            const int next = state->current + 1;
            if (next == static_cast<int>(references28.size()))
                state->state = 2;
            else
                done = false;
            state->current = next;
            break;
        }
        case 3:
            state->state = 3;
            break;
        default:
            done = false;
            break;
        }
        if (done)
            break;
    }
    FUN_00c1b520(holder, this, state);
}
