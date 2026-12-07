/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_cache0138e140.h"
#include "tlg_game_node.h"
#include "tlg_game_object00c19c80.h"
#include "tlg_game_object0134f620.h"
#include "tlg_game_object016b9108.h"

/* derived names: the class whose vtable is at 0x16b8188
 * (config/vtables.derived.base.txt), derived from Object016b9108: an array
 * of counted references at +0x30 whose elements its destructor's body
 * releases, the block kept for the array's own destructor (0x134f620).
 * FUN_00e0e800, slot 1, is the deleting destructor. Slot 5 (FUN_00e0e820)
 * runs the children; the words at +0x28 and +0x2c say whether one child's
 * end of either kind (2, 3) ends the node or all of them must. */
class Object016bd720 : public Object016b9108 /* derived name */
{
  public:
    virtual ~Object016bd720();
    virtual void slot5(Holder00c19e60 *holder); /* derived name: FUN_00e0e820 */
    virtual void slot6();                       /* derived name; FUN_00c1b350, not traced */

  private:
    u8 unknown24[0x4];
    int allEnd2; /* +0x28: nonzero, the node ends 2 only when every child has (derived name) */
    int allEnd3; /* +0x2c: likewise for 3 (derived name) */
    Object0134f620 children; /* +0x30 (derived name) */
};

Object016bd720::~Object016bd720()
{
    children.removeAll();
}

/* derived names: slot 5, FUN_00e0e820: the children run side by side. Its
 * state is found in the holder's cache under its name; from 0 it ends (2)
 * at once without children, else runs (1) with every child's state put
 * back to 0. FUN_00c1b410 runs, then each child that is idle, running or
 * without a state yet runs (only the last found again after it), and its
 * state decides: 0 makes the node's 0 and stops, 1 keeps the
 * node running, 2 and 3 end the node at once unless the node waits for
 * all of its children to end so (+0x28, +0x2c), counted. All ended 2 ends
 * the node 2, all ended 3 ends it 3. FUN_00c1b520 ends the run. */
// NONMATCHING: 709 bytes for 721, 125 of 198 instructions in an aligned diff (round 1444E, 2 compiles,
// written only). The control flow, the jump table and every load and store are the base's; left: register
// assignment (the base keeps the node in rsi/r15 and the cache in r8/r12 across the first loop, here r12
// and r13) and the run of a child with a state laid out after the one without (the base's order).
void Object016bd720::slot5(Holder00c19e60 *holder)
{
    Cache0138e140 *cache = holder->cache;
    if (!cache)
        return;
    Item0138e140 *state = cache->get<Item0138e140>(holder->heap, name);
    if (!state)
        return;
    if (state->state == 0) {
        if (children.size() == 0) {
            state->state = 2;
            return;
        }
        state->state = 1;
        for (unsigned i = 0; i < children.size(); ++i)
            if (Item0138e140 *child = cache->find(children.at(i).get()->name.index))
                child->state = 0;
    } else if (state->state != 1) {
        return;
    }
    FUN_00c1b410(holder, this, state);
    int ended2 = 0;
    int ended3 = 0;
    for (unsigned i = 0; i < children.size(); ++i) {
        /* a node of the machine (slot 5 runs it) */
        Object016bd720 *node = static_cast<Object016bd720 *>(children.at(i).get());
        Item0138e140 *child = cache->find(node->name.index);
        if (!child) {
            node->slot5(holder);
            child = cache->find(node->name.index);
        } else if (child->state == 0 || child->state == 1) {
            node->slot5(holder);
        }
        switch (child->state) {
        case 0:
            state->state = 0;
            FUN_00c1b520(holder, this, state);
            return;
        case 1:
            state->state = 1;
            break;
        case 2:
            if (!allEnd2) {
                state->state = 2;
                FUN_00c1b520(holder, this, state);
                return;
            }
            ++ended2;
            break;
        case 3:
            if (!allEnd3) {
                state->state = 3;
                FUN_00c1b520(holder, this, state);
                return;
            }
            ++ended3;
            break;
        }
    }
    if (ended2 == int(children.size()))
        state->state = 2;
    if (ended3 == int(children.size()))
        state->state = 3;
    FUN_00c1b520(holder, this, state);
}
