/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_node.h"
#include "tlg_game_object016a7650.h"

/* derived names: slot 8 of the vtable at 0x16aac80 (Object016aac80): the int
 * at +0x24c made 1 when 0, then, under the lock of the array at +0x98 of the
 * object at +0xc8 of the one at 0x57c9390 (that object read before the lock
 * is taken, 0x506ce7), a reference to the object appended to the array
 * (FUN_004f38b0, the reference raised after the lock is held, 0x506deb).
 * Method unknown. */
// NONMATCHING: 74/127 in a mini with leaf_0139e0d0.cpp, func_00c14bc0.cpp, leaf_004f38b0.cpp (509 bytes for 504; round
// 1850S): with the array taken once as the base class before the lock, the wait loop and the registers are the base's to the
// call; after it the base threads the reference's release over the null test (the null object a call of its own at 0x506e6e,
// the counter's address `lea rbx, [r15+8]` taken once at 0x506df3 for the raise and the release); here the object is tested
// again after the call. Not from the callee's attributes alone: FUN_004f38b0 defined in the same unit (probe) gives the same
// 74/127. Lead: JumpThreading's duplication cost of the call block (the counter's address computed twice here).
void Object016aac80::slot8()
{
    if (!unknown24c)
        unknown24c = 1;
    Target00507f80 *target = D_57c9390->smallAnimals();
    Array05943280<Ref00503fb0<Object016aac80>> *points = &target->SmallAnimalNaviPoint;
    target->SmallAnimalNaviPoint.lock.lock();
    FUN_004f38b0(points, Ref00503fb0<Object016aac80>(this));
    target->SmallAnimalNaviPoint.lock.unlock();
}
