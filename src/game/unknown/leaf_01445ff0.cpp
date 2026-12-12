/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_chain010efa90.h"

void FUN_01166900(Float4A *point, const Float4A *a, const Float4A *b); /* derived name */

/* derived name: moves one of a curve's two control points so that the cubic
 * passes through a point at the parameter t: the point less the cubic there
 * (Bernstein's four weights of t, the middle two computed in double), added
 * to the control point's first three lanes */
static inline void fitControl(const Curve01445ff0 &curve, Float4A &control, const Float4A &point,
                              float t) /* derived name */
{
    const float u = 1.0f - t;
    const float weight0 = u * u * u;
    const float weight1 = 3.0 * t * u * u;
    const float weight2 = 3.0 * t * t * u;
    const float weight3 = t * t * t;
    const float x = -weight2 * curve.control2.x - weight1 * curve.control1.x -
                    weight3 * curve.end.x - weight0 * curve.start.x + point.x + control.x;
    const float y = -weight2 * curve.control2.y - weight1 * curve.control1.y -
                    weight3 * curve.end.y - weight0 * curve.start.y + point.y + control.y;
    const float z = -weight2 * curve.control2.z - weight1 * curve.control1.z -
                    weight3 * curve.end.z - weight0 * curve.start.z + point.z + control.z;
    control.x = x;
    control.y = y;
    control.z = z;
}

/* derived names: fits curve `index` of the chain to its seven poses: a cubic
 * from the first pose to the seventh (whose rotation it keeps), its control
 * points between the ends and the fourth pose, each pushed off the line from
 * its end to the fourth pose by the offset of the midpoint of the two poses
 * between them from that line (over the chain's stretch), then moved so that
 * the cubic passes through the fourth pose (t = 0.485) and through the
 * second (t = 0.175). Called twice by FUN_01152ef0 (0x1159ebb, 0x115a0e0). */
// NONMATCHING: 96/255, 1382 bytes for 1364 (round 1768C, four compiles). The module is fast-math: Reassociate
// orders every sum by the rank of its loads, so the source's operand order is free and the LOAD order is the
// lever (the fourth pose read before the seventh and the first: landed). Left: (1) the fit's weights: the base's
// constant pool holds them as c0, c1, c3, -c2 (0x14df7e4) and loads the four early, here -c2, c1, c3, c0 loaded
// at their uses: the base's products are made in the cubic's own order and the negative weight last, i.e. the
// point less the whole cubic (`point - (w0 * start + w1 * control1 + w2 * control2 + w3 * end) + control`), the
// negation distributed by Reassociate and folded into the deepest product by InstCombine: not compiled; (2) the
// frame is 0xf0 for 0xe0: the base spills the stretch's inverse (4 bytes, -0xe4) before the fourth pose's w
// (16 bytes, -0x100), here after; (3) the base multiplies the seventh pose's z before its x and the first
// pose's y before its x, and folds the spilled sums into `vinsertps` where the build reloads them.
void FUN_01445ff0(Chain010efa90 *chain, int index) /* derived name */
{
    chain->curves[index].end = chain->restPoses[6].position;
    chain->curves[index].start = chain->restPoses[0].position;
    chain->curves[index].endRotation = chain->restPoses[6].rotation;

    const Pose010efa90 *poses = chain->restPoses;
    const Float4A &first = poses[0].position;
    const Float4A &middle = poses[3].position;
    const Float4A &last = poses[6].position;
    const float upperMiddleX = middle.x * 0.34f;
    const float upperMiddleY = middle.y * 0.34f;
    const float upperMiddleZ = middle.z * 0.34f;
    const float lastX = 0.66f * last.x;
    const float lastY = 0.66f * last.y;
    const float lastZ = 0.66f * last.z;
    const float control2X = upperMiddleX + lastX;
    const float control2Y = upperMiddleY + lastY;
    const float control2Z = upperMiddleZ + lastZ;
    const float lowerMiddleX = middle.x * 0.65f;
    const float lowerMiddleY = middle.y * 0.65f;
    const float lowerMiddleZ = middle.z * 0.65f;
    const float firstX = 0.35f * first.x;
    const float firstY = 0.35f * first.y;
    const float firstZ = 0.35f * first.z;
    const float control1X = lowerMiddleX + firstX;
    const float control1Y = lowerMiddleY + firstY;
    const float control1Z = lowerMiddleZ + firstZ;
    const float upperSumX = poses[4].position.x + poses[5].position.x;
    const float upperSumY = poses[4].position.y + poses[5].position.y;
    const float upperSumZ = poses[4].position.z + poses[5].position.z;
    const Float4A upper(upperSumX * 0.5f, upperSumY * 0.5f, upperSumZ * 0.5f, poses[5].position.w);
    const float lowerSumX = poses[2].position.x + poses[1].position.x;
    const float lowerSumY = poses[2].position.y + poses[1].position.y;
    const float lowerSumZ = poses[2].position.z + poses[1].position.z;
    const Float4A lower(lowerSumX * 0.5f, lowerSumY * 0.5f, lowerSumZ * 0.5f, poses[1].position.w);
    const float inverse = 1.0f / chain->stretch;
    const float middleW = middle.w;
    const float lastW = 0.66f * last.w;
    const float firstW = 0.35f * first.w;

    Float4A upperFoot(upper);
    FUN_01166900(&upperFoot, &last, &middle);
    Float4A lowerFoot(lower);
    FUN_01166900(&lowerFoot, &chain->restPoses[0].position, &chain->restPoses[3].position);

    const float upperScale = inverse * 2.75f;
    const float upperPushX = (upper.x - upperFoot.x) * upperScale;
    const float upperPushY = (upper.y - upperFoot.y) * upperScale;
    const float upperPushZ = (upper.z - upperFoot.z) * upperScale;
    const float upperPushW = middleW * 0.34f;
    const float lowerScale = inverse * 3.62f;
    const float lowerPushX = (lower.x - lowerFoot.x) * lowerScale;
    const float lowerPushY = (lower.y - lowerFoot.y) * lowerScale;
    const float lowerPushZ = (lower.z - lowerFoot.z) * lowerScale;
    const float lowerPushW = middleW * 0.65f;
    chain->curves[index].control2.set(control2X + upperPushX, control2Y + upperPushY,
                                      control2Z + upperPushZ, lastW + upperPushW);
    chain->curves[index].control1.set(control1X + lowerPushX, control1Y + lowerPushY,
                                      control1Z + lowerPushZ, firstW + lowerPushW);

    Curve01445ff0 &upperCurve = chain->curves[index];
    fitControl(upperCurve, upperCurve.control2, chain->restPoses[3].position, 0.485f);
    Curve01445ff0 &lowerCurve = chain->curves[index];
    fitControl(lowerCurve, lowerCurve.control1, chain->restPoses[1].position, 0.175f);
}
