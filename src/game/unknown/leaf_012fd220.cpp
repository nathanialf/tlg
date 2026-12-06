/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_format012fd300.h"

/* derived names: packs its arguments into a 32-bit word: bit 0 whether the
 * first is 1, bits 8 to 11 the second, over the constant bits 0x924000; called
 * by FUN_001ae0b0. The meaning of the fields is not traced. */
Format012fd300 FUN_012fd220(int a, u32 b) /* derived name */
{
    Format012fd300 format;
    format.asInt = (a == 1) | ((b & 0xf) << 8) | 0x924000;
    return format;
}
