/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */

/* derived names: a virtual method that passes its argument on to FUN_00be60f0
 * as a tail call, the object unused; slot 1 of the vtable at 0x16b7a90 (its
 * pointer at 0x16b7aa8), no storing constructor listed. The argument's type
 * and the return type are not traced. The class is Object016b7a90 (tlg_game_object016b7a90.h). */
#include "tlg_game_object016b7a90.h"

struct Object00be60f0; /* leaf_00be60f0.cpp */

void FUN_00be60f0(Object00be60f0 *object); /* derived name */

void Object016b7a90::FUN_00be60e0(void *argument)
{
    FUN_00be60f0(static_cast<Object00be60f0 *>(argument));
}
