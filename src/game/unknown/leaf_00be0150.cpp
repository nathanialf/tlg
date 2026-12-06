/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b7938.h"

/* slot 7 of 0x16b7938: the reference at +0x60 set to the
 * Object016b7a40 FUN_00be0220 finds for the name at +0x28 (an object of a
 * class over the reference's: the argument compared first, `cmp rcx, rbx`) */
void Object016b7938::slot7()
{
    held60.set(FUN_00be0220(this, name28, 0));
}

/* slot 9 of 0x16b7938: nothing done (0) when the object held at +0x60 is
 * above zero at +0x8c and there is no argument or the name at +0x2c is
 * already the one at +0x28, nor when the name at +0x28 is empty; else the
 * object for the name found again (FUN_00be0220) and handed to slot 10, or
 * the name emptied when there is none, the object held at +0x60 (or none)
 * and the name at +0x2c made the one at +0x28 (1) */
// NONMATCHING: 452 bytes, the base 471: the base forms the two names'
// addresses (+0x28, +0x2c) at entry and keeps them (the +0x2c one spilled
// over the calls, `this` itself turned into &held60), and loads the name at
// +0x28 once for the compare and the empty test (one block for the two
// tests of the held object); the build addresses through `this` and loads
// the name again. A bool for the held object's test: no change
int Object016b7938::slot9(void *argument)
{
    Object016b7a40 *current = static_cast<Object016b7a40 *>(held60.get());
    if (current && current->unknown8c > 0 && (!argument || name28 == name2c))
        return 0;
    if (name28 == Name())
        return 0;
    Object016b7a40 *found = FUN_00be0220(this, name28, argument);
    if (found)
        slot10(argument, found);
    else
        name28 = Name();
    held60.set(found);
    name2c = name28;
    return 1;
}
