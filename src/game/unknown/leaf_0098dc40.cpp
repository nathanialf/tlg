/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object0098dc40.h"

/* derived names: FUN_0098dc40 (called from 13 functions, none traced)
 * empties an object's two arrays, keeping their blocks: the counted
 * references at +0x20 (count +0x28) first, then the 0x60-byte records at
 * +0x8 (count +0x10), whose counted reference at +0x58 is their only member
 * with a destructor; then it hands the object and its second argument to
 * FUN_0098de00 and ends in FUN_0098e470 with 0. */
void FUN_0098dc40(Object0098dc40 *object, void *unknown1) /* derived name */
{
    object->references.removeAll();
    object->faces.removeAll();
    FUN_0098de00(object, unknown1);
    FUN_0098e470(object, 0);
}
