/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b85e0.h"
#include "tlg_game_transform00c587f0.h"
#include "tlg_game_words00c90d90.h"
#include "tlg_hks.h"
#include "tlg_libc.h"

extern Type00503fb0 *D_5939080; /* derived name: the node's type (tlg_game_command003e4440.h) */

/* FUN_00e6bc60: the script's "SetFollowCamera" (the name FUN_00e6e060
 * registers it under), three strings: a node's name and two points in the
 * node's space ("x y z"): the eye and the target. Both points go through the
 * node's matrix; the frame that looks from the eye at the target (the side
 * axis level, the up axis from the two) is inverted and given to the node
 * the world holds at +0x2c8. derived name */
// NONMATCHING: 229/516 in a mini with func_00503fb0.cpp and words_00c90d90.cpp, 2351 bytes of
// 2471 (1 compile). The first 246 instructions (the three strings, the name's node, the two
// splits, the six conversions) are the base's but for the frame's size and the slots that
// follow from it. Residual: the float half (0xe6c0c0 to 0xe6c594): the base keeps the six
// converted values as vectors (16-byte spills, `vmovaps [rbp-0xac0], xmm0`) and works the x and
// y of both points, of the forward axis and of the inverse's last row as pairs (lane 0 y, lane 1
// x: `vinsertps xmm14, [r15+0x74], [r15+0x70]`; `vsubps` at 0xe6c248; `vmulps` at 0xe6c590),
// this build works every value alone. Read from the base and kept here: the fourth column's
// sum and the division by it, both square roots as `vrsqrtss` with one step, the side axis
// (z, 0, -x) of the forward axis scaled, the up axis as forward x side, the determinant as
// side . (up x forward) against 1e-5 (0x14d9f80) and the identity's four rows (0x1557390).
// Lead: the expression trees the pairs start from (the stores of the inverse's elements),
// not derived.
int FUN_00e6bc60(lua_State *state) /* derived name */
{
    if (argumentCount(state) != 3)
        return 0;
    const char *nodeName = stringAtUnchecked(state, 1);
    if (!nodeName)
        return 0;
    const char *eyeText = stringAtUnchecked(state, 2);
    if (!eyeText)
        return 0;
    const char *targetText = stringAtUnchecked(state, 3);
    if (!targetText)
        return 0;
    const Object016b85e0 *node = findNamed<Object016b85e0>(Name(Name::intern(nodeName)), D_5939080);
    if (!node)
        return 0;
    Words00c90d90 eyeWords(eyeText);
    Words00c90d90 targetWords(targetText);
    if (eyeWords.count < 3 || targetWords.count < 3)
        return 0;
    const float eyeX = atof(eyeWords.items[0]);
    const float eyeY = atof(eyeWords.items[1]);
    const float eyeZ = atof(eyeWords.items[2]);
    const float targetX = atof(targetWords.items[0]);
    const float targetY = atof(targetWords.items[1]);
    const float targetZ = atof(targetWords.items[2]);
    const Matrix01343890 &space = localTransform(node);
    const Float4A eye = projected(space, eyeX, eyeY, eyeZ);
    const Float4A target = projected(space, targetX, targetY, targetZ);
    float forwardX = target.x - eye.x;
    float forwardY = target.y - eye.y;
    float forwardZ = target.z - eye.z;
    const float forwardScale =
        1.0f / sqrtf(forwardX * forwardX + forwardY * forwardY + forwardZ * forwardZ);
    forwardX *= forwardScale;
    forwardY *= forwardScale;
    forwardZ *= forwardScale;
    const float sideScale = 1.0f / sqrtf(forwardZ * forwardZ + forwardX * forwardX);
    const float sideX = forwardZ * sideScale;
    const float sideZ = -forwardX * sideScale;
    Matrix01343890 frame;
    frame.rows[0][0] = sideX;
    frame.rows[0][1] = 0.0f;
    frame.rows[0][2] = sideZ;
    frame.rows[0][3] = 0.0f;
    frame.rows[1][0] = forwardY * sideZ;
    frame.rows[1][1] = forwardZ * sideX - forwardX * sideZ;
    frame.rows[1][2] = -forwardY * sideX;
    frame.rows[1][3] = 0.0f;
    frame.rows[2][0] = forwardX;
    frame.rows[2][1] = forwardY;
    frame.rows[2][2] = forwardZ;
    frame.rows[2][3] = 0.0f;
    frame.rows[3][0] = eye.x;
    frame.rows[3][1] = eye.y;
    frame.rows[3][2] = eye.z;
    frame.rows[3][3] = 1.0f;
    const Matrix01343890 view = inverse(frame);
    FUN_00c587f0(static_cast<Object016b85e0 *>(D_5938c40->world->Camera.get()), &view, 0);
    return 0;
}
