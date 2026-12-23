/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_nodeplace.h"

/* derived names: a node's rotation (+0x140) and position (+0x120) by value,
 * each copied whole at a float's alignment. The executable keeps the same
 * two taken under the node's lock (FUN_01350fa0 and FUN_01352bb0,
 * leaf_01350fa0.cpp: the value through the hidden pointer, `vmovups` on both
 * sides); these two have no address of their own, the link puts them in line
 * (0x7a0231; the rotation and then the position at 0x766233 and 0x766240,
 * 0x79e484 and 0x79e491, 0x7196ef and 0x719702). Out of line in their own
 * unit: FUN_007a01e0 adds the position to its offset last (0x7a049a), as
 * Reassociate ranks a value still in memory at that function's unit stage,
 * and yet holds its lanes apart (three floats and an integer, 0x7a023e to
 * 0x7a0256), as the link leaves them. */
Vector4Loop rotationOf(const Object016b85e0 *node) /* derived name */
{
    Vector4Loop result;
    for (int i = 0; i < 4; ++i)
        result[i] = node->unknown140[i];
    return result;
}

Vector4Loop positionOf(const Object016b85e0 *node) /* derived name */
{
    Vector4Loop result;
    for (int i = 0; i < 4; ++i)
        result[i] = node->unknown120[i];
    return result;
}
