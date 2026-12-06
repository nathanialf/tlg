/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_gnm.h"

/* derived names: returns whether bits 8 to 12 of a depth target's word at
 * +0x2c are 0x12 (the masked value 0x1200, the test swizzleMask makes), as an
 * int (the bool widened, movzbl); FUN_001adf20 and FUN_001ae0b0 store it as
 * the surface parameters' second word. */
int FUN_012fd770(const DepthRenderTarget01499280 *target) /* derived name */
{
    return (target->word2c & 0x1f00) == 0x1200;
}
