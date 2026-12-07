/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b8040.h"

/* derived names: a virtual method that passes its argument, an
 * Object016b8040, to FUN_00c1a0c0 (Object016b8040::openBehavior) as a tail
 * call, the object unused; slot 1 of the vtable at 0x16b7ff8 (its pointer at
 * 0x16b8010), no storing constructor listed. The argument's declared type
 * and the return type are not traced. Class and method unknown. */
struct Object00c1a0b0;

void FUN_00c1a0b0(Object00c1a0b0 *self, void *argument) /* derived name */
{
    static_cast<Object016b8040 *>(argument)->openBehavior();
}
