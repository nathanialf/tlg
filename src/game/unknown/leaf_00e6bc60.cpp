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
 * node's matrix; the view matrix that looks from the eye to the target (its
 * columns the side, the up axis and the forward axis turned round, its fourth
 * row the eye's products with them: 0xe6c366, 0xe6c38b, 0xe6c3a4) is inverted
 * and given to the world's camera (+0x2c8). INFERRED: the up vector (0, 1, 0)
 * as an operand (its products are folded). derived name */
// NONMATCHING: 2481 bytes of 2471, 507 of 507 instructions, 378 aligned in a mini; every arithmetic
// instruction at the base's count. Left: registers, one spill's load and one copy, from 0xe6c099 to
// 0xe6c58a. The sums of three products are written y, x, z: with one division a point the three have one
// rank in the compiler's reassociation, so the base's order (0xe6c26d and 0xe6c279, 0xe6c393 and
// 0xe6c3a4) is the source's.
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
    Object016b85e0 *camera = static_cast<Object016b85e0 *>(D_5938c40->world->Camera.get());
    const Matrix01343890 &space = localTransform(node);
    const Float4A eye = projected(space, Float4A(eyeX, eyeY, eyeZ, 1.0f));
    const Float4A target = projected(space, Float4A(targetX, targetY, targetZ, 1.0f));
    float forwardX = target.x - eye.x;
    float forwardY = target.y - eye.y;
    float forwardZ = target.z - eye.z;
    const float forwardScale =
        1.0f / sqrtf(forwardY * forwardY + forwardX * forwardX + forwardZ * forwardZ);
    forwardX *= forwardScale;
    forwardY *= forwardScale;
    forwardZ *= forwardScale;
    const Float4A up(0.0f, 1.0f, 0.0f, 0.0f);
    float sideX = forwardY * up.z - forwardZ * up.y;
    float sideY = forwardZ * up.x - forwardX * up.z;
    float sideZ = forwardX * up.y - forwardY * up.x;
    const float sideScale = 1.0f / sqrtf(sideX * sideX + sideY * sideY + sideZ * sideZ);
    sideX *= sideScale;
    sideY *= sideScale;
    sideZ *= sideScale;
    const float upX = sideY * forwardZ - sideZ * forwardY;
    const float upY = sideZ * forwardX - sideX * forwardZ;
    const float upZ = sideX * forwardY - sideY * forwardX;
    Matrix01343890 view;
    view.rows[0][0] = sideX;
    view.rows[0][1] = upX;
    view.rows[0][2] = -forwardX;
    view.rows[0][3] = 0.0f;
    view.rows[1][0] = sideY;
    view.rows[1][1] = upY;
    view.rows[1][2] = -forwardY;
    view.rows[1][3] = 0.0f;
    view.rows[2][0] = sideZ;
    view.rows[2][1] = upZ;
    view.rows[2][2] = -forwardZ;
    view.rows[2][3] = 0.0f;
    view.rows[3][0] = -sideX * eye.x - sideY * eye.y - sideZ * eye.z;
    view.rows[3][1] = -upX * eye.x - upY * eye.y - upZ * eye.z;
    view.rows[3][2] = forwardY * eye.y + forwardX * eye.x + forwardZ * eye.z;
    view.rows[3][3] = 1.0f;
    const Matrix01343890 placed = inverse(view);
    FUN_00c587f0(camera, &placed, 0);
    return 0;
}
