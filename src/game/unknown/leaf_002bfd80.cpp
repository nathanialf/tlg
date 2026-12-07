/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b85e0.h"

/* derived names: calls FUN_00c57940 with its second argument and 1, as a tail
 * call; the object is unused (the second argument a scene node, as
 * FUN_00c57940 takes it, leaf_00c57120.cpp);
 * slot 8 of the vtable at 0x16a8030 (its pointer at 0x16a8080), the vtable
 * stored by FUN_002bf920 FUN_002bfaa0 FUN_002bfb60. Class and method unknown. */
struct Object002bfd80; /* derived name */

void FUN_00c57940(Object016b85e0 *self, int value); /* derived name */

void FUN_002bfd80(Object002bfd80 *, Object016b85e0 *node) /* derived name */
{
    FUN_00c57940(node, 1);
}
