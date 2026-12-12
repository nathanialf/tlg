/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b85e0.h"

/* derived name: the scene node brought up to date: first its parent at
 * +0x38 when there is one and bit 1 of +0x24 is clear, then slot 7 of the
 * node, as a tail call; called from 78 sites (the first in FUN_002155f0) */
void FUN_00c59ef0(Object016b85e0 *node) /* derived name */
{
    if (node->parent && !(node->unknown24 & 2)) {
        FUN_00c59ef0(node->parent);
    }
    node->FUN_00c59010();
}
