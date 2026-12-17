/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_creation.h"
#include "tlg_game_object016b85e0.h"

/* the node's destructor (0xc55550, the class's key function): under the
 * node's lock taken as the writer, each component is told it has no node
 * (slot 6 with null, 0xc556bd) and its reference moved to a local array
 * (reserve() for the count, then append(), 0xc556ca and 0xc55735), the
 * components' array emptied; the lock given back, the local array's
 * destructor drops the moved references outside it (0xc55925). Then each
 * child is left with no parent and no place (+0x38 and +0x218, 0xc55a60),
 * the children's array emptied, and the members destroyed */
// NONMATCHING: 517/518, 2132 bytes = base (round 1992C/1994C minis with leaf_004af640, func_00c14bc0, leaf_0134f620,
// leaf_00c55320, leaf_00d66e30, leaf_00cb65f0, leaf_0139e0d0; push() never in line, tlg_game_array01343a80.h). Left:
// after the local's loop (0xc559ec) the base jumps to the block's null test (`test r15, r15; je` at 0xc559fc), here
// the jump goes past it: this unit's late JumpThreading threads the latch edge (LazyValueInfo: the block pointer is
// loaded once before the loop and the loop loads through it, so it is known non-null on that edge; round 1994C)
Object016b85e0::~Object016b85e0()
{
    {
        RefArray0134f620<Object01343880> removed; /* derived name */
        readers.lockWrite();
        const unsigned count = components.size();
        if (count) {
            for (const Ref00503fb0<Object016b9108> &component : components)
                if (component.get())
                    static_cast<Object01343880 *>(component.get())->FUN_01343880(0);
            removed.reserve(count);
            removed.append(components);
            components.release();
        }
        readers.unlockWrite();
    }
    for (const Ref00503fb0<Object016b9108> &child : children) {
        if (child.get()) {
            static_cast<Object016b85e0 *>(child.get())->parent = 0;
            static_cast<Object016b85e0 *>(child.get())->index = -1;
        }
    }
    children.release();
}
