/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_float4_operators.h"
#include "tlg_game_float4a_sums.h"
#include "tlg_game_gamecamera.h"
#include "tlg_game_joints0148a5e0.h"
#include "tlg_game_name.h"
#include "tlg_game_rows0134b9f0.h"

/* derived names: the position and the rotation of the node's joint that the
 * name names, each written where its pointer is not null; false when the
 * node has no such joint (0x2e2 bytes, not written) */
bool FUN_00613620(Object016b85e0 *node, const Name *name, Float4A *position,
                  Float4A *rotation); /* derived name */

/* derived names: the point the camera follows (FUN_0067ed00 is the rotation's
 * twin): without bit 3 of the function flags its node's joint of the
 * parameters' name, or the node itself where it has none, with the
 * parameters' offset through that node's transform; with the bit the place
 * of the joint, the offset turned by the node's rotation. Zero when there is
 * no node. */
// NONMATCHING: 4 of 178 instructions, 904 bytes against 871 (round 2994D, a mini of 105 units)
void FUN_0067e7f0(Float4A *position, GameCamera *camera) /* derived name */
{
    Object016b85e0 *node = camera->reference22e0.get();
    position->unaligned() = Float4(0.0f, 0.0f, 0.0f, 0.0f);
    if (!(camera->funcFlags & 8)) {
        if (!node)
            return;
        if (node->isKindOf(D_59453d8) && camera->target->jointName.index) {
            Object016b9108 *object = node;
            if (Joint0148a5e0 *joint =
                    FUN_00613440(static_cast<Object059453d8 *>(object), &camera->target->jointName))
                node = joint;
        }
        if (!node)
            return;
        if (node->isKindOf(D_59453d8)) {
            const Float4A &offset = camera->target->offset;
            *position = Float4A(node->unknown190.x * offset.x + node->unknown1a0.x * offset.y +
                                    node->unknown1b0.x * offset.z + node->unknown1c0.x,
                                node->unknown190.y * offset.x + node->unknown1a0.y * offset.y +
                                    node->unknown1b0.y * offset.z + node->unknown1c0.y,
                                node->unknown190.z * offset.x + node->unknown1a0.z * offset.y +
                                    node->unknown1b0.z * offset.z + node->unknown1c0.z,
                                1.0f);
        } else {
            Rows0134b9f0 rows;
            FUN_0134b9f0(&rows, node->unknown140.xyzw);
            const Float4A &offset = camera->target->offset;
            *position =
                node->unknown120 + Float4A(rows.rows[0].x * offset.x + rows.rows[1].x * offset.y +
                                               rows.rows[2].x * offset.z + rows.rows[3].x,
                                           rows.rows[0].y * offset.x + rows.rows[1].y * offset.y +
                                               rows.rows[2].y * offset.z + rows.rows[3].y,
                                           rows.rows[0].z * offset.x + rows.rows[1].z * offset.y +
                                               rows.rows[2].z * offset.z + rows.rows[3].z,
                                           1.0f);
        }
    } else {
        if (!node)
            return;
        *position = node->unknown120;
        if (node->isKindOf(D_59453d8))
            FUN_00613620(node, &camera->target->jointName, position, 0);
        Rows0134b9f0 rows;
        FUN_0134b9f0(&rows, node->unknown140.xyzw);
        const Float4A &offset = camera->target->offset;
        position->unaligned() += Float4(rows.rows[0].x * offset.x + rows.rows[1].x * offset.y +
                                            rows.rows[2].x * offset.z + rows.rows[3].x,
                                        rows.rows[0].y * offset.x + rows.rows[1].y * offset.y +
                                            rows.rows[2].y * offset.z + rows.rows[3].y,
                                        rows.rows[0].z * offset.x + rows.rows[1].z * offset.y +
                                            rows.rows[2].z * offset.z + rows.rows[3].z,
                                        1.0f);
    }
}
