/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_array01343a80.h"
#include "tlg_game_cache0138e140.h"
#include "tlg_game_creation.h"
#include "tlg_game_object00c19c80.h"
#include "tlg_game_object0134f620.h"

/* derived names: the class whose vtable is at 0x16b2740
 * (config/vtables.derived.base.txt, stored by its creator FUN_00a84380),
 * derived from Object00c19c80, with an array of counted references at +0x48.
 * Its destructor (its key function) empties the array, the block kept (the
 * references released first to last, then `mov dword [r15+0x50], 0`), then
 * the array is torn down (FUN_0134f620) and the base's destructor
 * tail-called (0xa84530; FUN_00a84630 the deleting one). Its slot 5
 * (FUN_00a84650) runs its steps in turn. */
class Object016b2740 : public Object00c19c80 /* derived name */
{
  public:
    /* "Ai2BhvConditionSelector" (regs FUN_002370b0 0x23a845: 0x60 bytes, parent
     * Ai2BhvLuaScript, its "BhvNode" array of references at +0x48); inlined in the creator
     * (0xa8448d to 0xa844f2) */
    Object016b2740(const Name &name) : Object00c19c80(name) {}

    virtual ~Object016b2740();
    virtual void slot5(Holder00c19e60 *holder); /* derived name: FUN_00a84650 */

  private:
    Object00c19c80 *step(int index) /* derived name */
    {
        return static_cast<Object00c19c80 *>(unknown48.at(index).get());
    }

    u8 unknown44[0x4];
    /* +0x48: the steps (derived name); the array with its lock word at +0x5c, which the
     * creator clears (0xa844f2) */
    Array01343a80<Ref00503fb0<Object016b9108>> unknown48;
};

/* derived name: the type of Object016b2740 (Ai2BhvConditionSelector) */
extern Type00503fb0 *D_5828f90;

/* derived name: the creator of Object016b2740 (Ai2BhvConditionSelector), of FUN_002188b0's
 * signature (the first argument is not used): the object's 0x60 bytes are allocated, the
 * creation lock taken, the type left for Object016b9108's constructor (`mov [0x59458a8], rax`
 * at 0xa84481) and the object constructed in place: Object016b9108's constructor (0xcb6310)
 * out of line, BhvLuaScript's inlined at the link (leaf_00c19b00.cpp), the rest inlined */
Object016b9108 *FUN_00a84380(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object016b2740));
    D_59458a4.lock();
    D_59458a8 = D_5828f90;
    return new (memory) Object016b2740(name);
}

Object016b2740::~Object016b2740()
{
    unknown48.removeAll();
}

/* FUN_00a84650: a sequence of steps. From state 0 it ends at once (state 3)
 * with no steps, else it runs (state 1) and its steps' states are put back
 * to 0; then FUN_00c1b410 runs and, unless the state is now 0 or 3, the
 * steps run in order: a step that ends (0 or 3) is put back to 0 and the
 * next one runs, one still running (1) stops the round, one that fails (2)
 * fails the sequence; any other state runs the same step again. FUN_00c1b520
 * ends the round. */
// NONMATCHING: 68/138 single-unit, 466 bytes against 482 (round 1164C, 3 compiles): all to the second
// loop's top is the base's; there the base reloads the step after the steps' block on the path that runs
// the same step again (0xa84750: the block's pointer a phi of the reload after the call, the step loaded
// from it), where this build keeps the step itself from that reload; the registers of the find and the
// jump table follow. A nested loop for the rerun (`do ... while (state > 3)`) gave the same loads.
void Object016b2740::slot5(Holder00c19e60 *holder)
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
        if (unknown48.size() == 0) {
            state->state = 3;
            return;
        }
        state->state = 1;
        for (unsigned i = 0; i < unknown48.size(); ++i)
            if (Item0138e140 *child = cache->find(unknown48.at(i).get()->name.index))
                child->state = 0;
    }
    FUN_00c1b410(holder, this, state);
    if (state->state == 0 || state->state == 3)
        return;
    state->state = 1;
    int i = 0;
    for (;;) {
        step(i)->slot5(holder);
        switch (cache->find(step(i)->name.index)->state) {
        case 0:
        case 3:
            if (Item0138e140 *child = cache->find(step(i)->name.index))
                child->state = 0;
            if (++i != unknown48.size())
                continue;
            break;
        case 1:
            break;
        case 2:
            state->state = 2;
            break;
        default:
            continue;
        }
        break;
    }
    FUN_00c1b520(holder, this, state);
}
