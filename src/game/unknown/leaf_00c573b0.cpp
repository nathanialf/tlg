/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_creation.h"
#include "tlg_game_object016b85e0.h"

/* slot 5 of the node (0xc573b0): a component that has no node yet and
 * takes this one (its slot 5, 0xc573f2) is given the node (its slot 6) and
 * a reference to it appended to the components, under the node's lock taken
 * as the writer (0xc57404 to 0xc57583; the append FUN_004af640 handed a
 * temporary reference made from the pointer, 0xc574ea). A node with bit 0
 * of +0x24 set starts a component not started yet (+0x30 set, slot 7);
 * the node is marked in bit 1 of the root's flags (0xc575ab).
 * The append's body is in sight here (the destructor's file declares it
 * extern, leaf_00c55550.cpp): its reference parameter is not captured, so
 * the temporary's pointer is known across the call and its drop tests the
 * count through the address the raise formed (`lea rbx, [r14+8]`, `cmp
 * dword [rbx], 0xdeadc0de` at 0xc574fb), as FUN_00a82fc0's (0xa83139);
 * the spill of `this` before the writer lock's first exchange (0xc5740c) is
 * the barrier's memory clobber (tlg_types.h) */
void Object016b85e0::addChild(Object016b9108 *child)
{
    Object01343880 *component = static_cast<Object01343880 *>(child);
    if (!component || component->node || !component->FUN_000058a0(this))
        return;
    readers.lockWrite();
    component->FUN_01343880(this);
    components.push(Ref00503fb0<Object016b9108>(component));
    readers.unlockWrite();
    if ((unknown24 & 1) && !component->unknown30) {
        component->unknown30 = 1;
        component->FUN_001af750();
    }
    flags |= 2;
}
