/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_node.h"
#include "tlg_game_object016b8268.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_transform00c587f0.h"
#include "tlg_math.h"

extern Type00503fb0 *D_5939080; /* derived name: the scene nodes' type */

/* derived name: the matrix that takes the world into the frame of an eye
 * looking at a point, the y axis up: the rows hold the side, the up and the
 * backward direction by their lanes, the fourth the eye's place in them */
static inline Matrix01343890 viewFrom(const Float4 &eye, const Float4 &forward) /* derived name */
{
    const Float4 origin(-eye.x, -eye.y, -eye.z, 0.0f);
    const float x = forward.x;
    const float y = forward.y;
    const float z = forward.z;
    const float level = 1.0f / sqrtf(z * z + x * x);
    const float sideX = -(z * level);
    const float sideZ = x * level;
    const float upX = -(sideZ * y);
    const float upY = sideZ * x - sideX * z;
    const float upZ = sideX * y;
    return Matrix01343890(sideX, upX, -x, 0.0f, 0.0f, upY, -y, 0.0f, sideZ, upZ, -z, 0.0f,
                          sideX * origin.x + sideZ * origin.z,
                          upX * origin.x + upY * origin.y + upZ * origin.z,
                          -x * origin.x + -y * origin.y + -z * origin.z, 1.0f);
}

/* derived names: slot 9 of the vtable at 0x16b8268 ("CameraController"): the
 * node that holds the controller placed to look from the base node's place
 * and offset to the other node's and its own; nothing while the two are one
 * point or nothing holds it */
// NONMATCHING: 848 of 848 B, 198 of 206 instructions (d1066): registers only. The base clears the eye's z ahead of the
// first choice (xmm2 at 0xc1f1a5) and keeps the first point's x and y in xmm0 and xmm1 (0xc1f1ba to 0xc1f1d9); here the
// eye's x is cleared there and the point's x and y stand in xmm1 and xmm2
void Object016b8268::slot9()
{
    if (!node)
        return;
    const Object016b85e0 *target =
        lookAtNode.index ? findNamed<Object016b85e0>(lookAtNode, D_5939080) : 0;
    const Object016b85e0 *base =
        baseNode.index ? findNamed<Object016b85e0>(baseNode, D_5939080) : 0;
    Float4 point(0.0f, 0.0f, 0.0f, 0.0f);
    if (target)
        point = Float4(target->unknown120.x, target->unknown120.y, target->unknown120.z, 0.0f);
    point.x += lookAtOffset.x;
    point.y += lookAtOffset.y;
    point.z += lookAtOffset.z;
    Float4 eye(0.0f, 0.0f, 0.0f, 0.0f);
    if (base)
        eye = Float4(base->unknown120.x, base->unknown120.y, base->unknown120.z, 0.0f);
    eye.x += baseOffset.x;
    eye.y += baseOffset.y;
    eye.z += baseOffset.z;
    const float x = point.x - eye.x;
    const float y = point.y - eye.y;
    const float z = point.z - eye.z;
    const float square = x * x + y * y + z * z;
    if (square > 1e-5f * 1e-5f) {
        const float scale = 1.0f / sqrtf(square);
        const Matrix01343890 view = viewFrom(eye, Float4(x * scale, y * scale, z * scale, 0.0f));
        FUN_00c587f0(node, &view, 0);
    }
}
