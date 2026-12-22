/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_block.h"
#include "tlg_game_object00d25a10.h"

/* 0xd25a10: the 64 blocks, the arrays and the references empty, no block of
 * memory yet, the bounds empty, the counts of the frame at zero, the state 0 */
Object00d25a10::Object00d25a10()
    : boundsMin(1e9f, 1e9f, 1e9f, 1.0f), boundsMax(-1e9f, -1e9f, -1e9f, 1.0f), pointer31ef0(0)
{
    block = 0;
    cursor = 0;
    end = 0;
    count29dd0 = 0;
    count29dd4 = 0;
    count29dd8 = 0;
    count29ddc = 0;
    count29de0 = 0;
    count29de4 = 0;
    pointer29de8 = 0;
    pointer29df0 = 0;
    count29df8 = 0;
    pointer29e00 = 0;
    pointer29e08 = 0;
    pointer29e10 = 0;
    pointer29e18 = 0;
    pointer31e20 = 0;
    pointer31e28 = 0;
    pointer31e98 = 0;
    unknown31ea0 = 0.0f;
    count31ea4 = 0;
    state = 0;
}

/* 0xd25ed0 */
Object00d25a10::~Object00d25a10()
{
    FUN_00d26810(this);
    releaseBlock(block);
    held31e90.clear();
}
