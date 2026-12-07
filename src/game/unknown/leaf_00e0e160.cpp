/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_cache0138e140.h"
#include "tlg_game_node.h"
#include "tlg_game_object00c19c80.h"
#include "tlg_game_object016b9108.h"

/* derived names: the class whose vtable is at 0x016bd6d8
 * (config/vtables.derived.base.txt), derived from Object016b9108: a counted
 * reference at +0x30, which its destructor's body empties by
 * compare-and-swap before the member's own destructor and the base's run.
 * FUN_00e0e300, slot 1, is the deleting destructor. 0x38 bytes (`mov edi,
 * 0x38` in its creator FUN_00e0df10); the type registration names +0x30
 * "BhvNode" and +0x28 "loopMode". */
class Object016bd6d8 : public Object016b9108 /* derived name */
{
  public:
    Object016bd6d8(const Name &name);
    virtual ~Object016bd6d8();
    virtual void slot5(Holder00c19e60 *holder); /* derived name: FUN_00e0e320 */
    virtual void slot6();                       /* derived name; FUN_00c1b350, not traced */

  private:
    int unknown24; /* +0x24: 2 from the constructor; not traced */
    int loopMode;  /* +0x28: zero from the constructor */
    u8 unknown2c[0x4];
    AtomicRef0045c470<Object016b9108> held30; /* +0x30: registered "BhvNode" */
};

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
 * rounds, any other state runs it again. FUN_00c1b520 ends the run. */
// NONMATCHING: 110/132 single-unit, 436 bytes for 428 (round 1460S; was 46/131 at 429 as an if chain):
// the switch with case 0 written first gives the base's tests (2 and 3 as one range, then 1, then 0:
// the range's weight sorts it first and case 0, the next block, is swapped behind 1) and the base's
// registers through the loop. Left: the base's 1 and 0 arms store and join ONE tail call with the
// loop's end (case 1 falling into it, case 0 a `jmp`); here each arm ends in its own call and the
// branch folder leaves case 1's tail duplicated (8 bytes). A `continue`/`break` switch (one call after
// the loop) merges the two stores into one of the switch's value instead (402 bytes, 91/129).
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
                FUN_00c1b520(holder, this, state);
                return;
            case 1:
                state->state = 1;
                FUN_00c1b520(holder, this, state);
                return;
            case 2:
            case 3:
                if (Item0138e140 *child = cache->find(held30.get()->name.index))
                    child->state = 0;
                break;
            }
        }
    }
    FUN_00c1b520(holder, this, state);
}
