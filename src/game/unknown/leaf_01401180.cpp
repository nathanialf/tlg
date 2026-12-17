/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016d4d28.h"

void FUN_013439c0(void *product, const void *first, const void *second); /* derived name */

/* derived names: slot 1 of the vtable at 0x16d56b0: key 1's rotation made
 * frame60's turned by the rotation key 1 has in its set at unknown9c; then,
 * as Object016d4d28::toLocal does, keys 6 down to 2 taken relative to the
 * key before, key 0 relative to key 1 and key 1 relative to frame60, each
 * stored as frame `index` of the key's set */
// NONMATCHING: 160/181, 920 bytes for 933 (round 1910C, 4 compiles): one class left, a register swap in the block of
// key 0 (after the loop): the base holds frames40's block in r12 and key 0's set block in r14 (then the index's
// offset in r12), here the other way round (r12's SIB byte: the 13 bytes). Under RAGreedy (3.7.1) the set block's
// range (about 38 instructions, over 2 * 17) is forced global and allocated before the local frames40 range, which
// gives the base's order; here the frames40 range is allocated first. Not explained from the bytes; the next lead
// is the machine dump (-mllvm -print-before=greedy) of this unit against the base's order. Tried: key 1 read once
// for both blocks (124/181: the base reads frames40 again for key 1), the frames read in the call (no change), the
// key's frame made a local first (70/183, a new stack slot).
void Object016d56b0::toLocal(int index)
{
    Float4A &rotation = frames40.at(1).unknown10.xyzw;
    Float4A product;
    FUN_013439c0(&product, &frame60.unknown10.xyzw,
                 &sets28.at(1).frames.at(unknown9c).unknown10.xyzw);
    rotation = product;
    for (int i = 6; i > 1; --i) {
        const Frame016c1128 &world = frames40.at(i);
        const Frame016c1128 &parent = frames40.at(i - 1);
        sets28.at(i).frames.at(index) = underParent(offsetFrom(world, parent), parent);
    }
    const Frame016c1128 &world = frames40.at(0);
    const Frame016c1128 &parent = frames40.at(1);
    sets28.at(0).frames.at(index) = underParent(offsetFrom(world, parent), parent);
    const Frame016c1128 &root = frames40.at(1);
    sets28.at(1).frames.at(index) = underParent(offsetFrom(root, frame60), frame60);
}
