/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016ac990.h"

/* FUN_00764ef0: slot 9 of Object016ac990 (the word at 0x16ac9e8): when the int at +0x108 is not 0, the
 * body's counted reference at +0xc10 takes the value of the one at +0x120, by compare-and-swap; then
 * FUN_00763d70, a tail call. */
void Object016ac990::slot9(const Start00774760 *start)
{
    if (unknown108 != 0)
        unknown68->unknownc10 = held120;
    FUN_00763d70(start);
}
