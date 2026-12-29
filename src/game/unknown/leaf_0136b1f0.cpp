/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b06b0.h"
#include "tlg_game_transform0136b1f0.h"

/* derived names: FUN_0136b1d0's sibling (the pointer after it, at 0x57adf78):
 * when the water target has its render target, that one's int at +0x30 is not zero and its node
 * is set, the point is carried through the node's matrix (four rows, the last the translation)
 * and the ripple made at the result's x and z. */
void FUN_0136b1f0(Object016b06b0 *target, const Vector0136b1d0 *point, float amount, float size,
                  float scale) /* derived name */
{
    const Target016b8db8 *shown = target->unknown38;
    if (!shown || !shown->unknown30)
        return;
    const Object016b85e0 *node = shown->node;
    if (!node)
        return;
    Vector0136b1d0 p;
    transformVector(&p, node->worldMatrix, *point);
    FUN_008f05f0(target, amount, p.x, p.z, size, scale);
}
