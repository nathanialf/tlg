/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_gnm.h"

/* derived names: the render target's data format: FUN_012fd020 of the three
 * bit fields of its color info (+0x10: bits 2 to 6, 8 to 10 and 11 to 12),
 * its result returned. Called by FUN_001a6890 and FUN_001add40, which read
 * the attributes at +0x14 of the same record. */
int FUN_012fbf10(const RenderTarget0149a070 *target) /* derived name */
{
    return target->dataFormat();
}
