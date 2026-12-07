/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016a86c0.h"

/* slot 0 of the vtable at 0x16a86c0 (its pointer at 0x16a86d0): copies the
 * visitor's six values into the visited object, +0xc to +0x3a0, +0x14 to
 * +0x3b0, +0x10 to +0x3ac, +0x18 to +0x2a8, +0x1c to +0x340 and +0x20 to
 * +0x344 */
void Object016a86c0::visit(Argument0033a400 *argument)
{
    argument->unknown3a0 = unknownc;
    argument->unknown3b0 = unknown14;
    argument->unknown3ac = unknown10;
    argument->unknown2a8 = unknown18;
    argument->unknown340 = unknown1c;
    argument->unknown344 = unknown20;
}
