/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_gnm.h"

/* derived name: whether the render target's alternate swizzle is set (bit 31
 * of its format word, `shr eax, 31`, the word read whole). FUN_001a5ff0
 * (twice) and FUN_001add40 call it with a render target and store the result
 * as a 32-bit value. */
u32 FUN_012fc090(const RenderTarget0149a070 *target)
{
    return target->colorInfo >> 31;
}
