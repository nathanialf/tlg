/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object0140dc00.h"
#include "tlg_math.h"

/* the point projected onto the line through a and b, in place
 * (leaf_0113e080.cpp) */
void FUN_0113e080(Float4A *point, const Float4A *a, const Float4A *b);

/* derived name: the spring at `index` fitted to the part's seven frames as
 * a cubic curve: its ends the first and the last frame's positions (the
 * last one's rotation kept beside them), its two inner points a mix of an
 * end with the fourth frame (0.35 of the first, 0.66 of the last) moved by
 * how far the middle of the second and third frames (of the fifth and
 * sixth) lies from the line through that end and the fourth frame, scaled
 * by 3.62 (2.75) over the value at +0xa0; then each inner point moved by
 * what the curve misses the fourth frame by at 0.485 (the second frame at
 * 0.175) */
// NONMATCHING: 1363 bytes for 1364, 10/250 (round 1766B, 2 compiles): the calls, the two packed
// products and sums (three differences and the fourth frame's w times three scales and 1 - weight,
// added to the mixes: the base's `vinsertps` chains, `vmulps`, `vaddps`) and every constant are
// the base's (1 - 0.66f is 0x3eae147a; the curve's weights are the float products of 0.485f and
// 0.175f, the middle ones 3 * ((u * u) * t)). LEFT: (1) the order of the scalar work before the
// first call (the base reads the fourth frame's x, y, z first and stores the three sums of each
// mix as it goes); (2) the last two blocks: the base keeps the inner point's own lane apart from
// the curve's product of it (`vmulss xmm2, xmm12, xmm11` with -0.363423, then `vaddss xmm2, xmm2,
// xmm12` at 0x1436885), this build folds the two into one weight (0.636577): in the base the sum
// was not seen by the reassociation that ordered the curve's terms, so the curve's value and the
// add were separate functions at the first stage (the point arithmetic inlined by the link); no
// such functions are modelled. (3) the two frames go to FUN_0113e080 through a cast (Vec4 to
// Float4A): Frame016c1128's position needs the type the callee takes before a row.
void Part016d5ce0::FUN_01436470(int index)
{
    springs.at(index).unknown30 = frames40[6].unknown0;
    springs.at(index).unknown0 = frames40[0].unknown0;
    _mm_store_ps(&springs.at(index).unknown40.x, frames40[6].unknown10);

    const Vec4 &tip = frames40[6].unknown0;
    const Vec4 &middle = frames40[3].unknown0;
    const Vec4 &root = frames40[0].unknown0;
    const float tipWeight = 0.66f;
    const Float4A tipSide(lane(middle, 0) * (1.0f - tipWeight) + lane(tip, 0) * tipWeight,
                          lane(middle, 1) * (1.0f - tipWeight) + lane(tip, 1) * tipWeight,
                          lane(middle, 2) * (1.0f - tipWeight) + lane(tip, 2) * tipWeight,
                          lane(middle, 3) * (1.0f - tipWeight) + lane(tip, 3) * tipWeight);
    const float rootWeight = 0.35f;
    const Float4A rootSide(lane(middle, 0) * (1.0f - rootWeight) + lane(root, 0) * rootWeight,
                           lane(middle, 1) * (1.0f - rootWeight) + lane(root, 1) * rootWeight,
                           lane(middle, 2) * (1.0f - rootWeight) + lane(root, 2) * rootWeight,
                           lane(middle, 3) * (1.0f - rootWeight) + lane(root, 3) * rootWeight);
    const Vec4 &fifth = frames40[4].unknown0;
    const Vec4 &sixth = frames40[5].unknown0;
    const Float4A upper((lane(fifth, 0) + lane(sixth, 0)) * 0.5f,
                        (lane(fifth, 1) + lane(sixth, 1)) * 0.5f,
                        (lane(fifth, 2) + lane(sixth, 2)) * 0.5f, lane(sixth, 3));
    const Vec4 &second = frames40[1].unknown0;
    const Vec4 &third = frames40[2].unknown0;
    const Float4A lower((lane(third, 0) + lane(second, 0)) * 0.5f,
                        (lane(third, 1) + lane(second, 1)) * 0.5f,
                        (lane(third, 2) + lane(second, 2)) * 0.5f, lane(second, 3));
    const float rate = 1.0f / unknowna0;

    Float4A onUpper = upper;
    FUN_0113e080(&onUpper, reinterpret_cast<const Float4A *>(&frames40[6].unknown0),
                 reinterpret_cast<const Float4A *>(&frames40[3].unknown0));
    Float4A onLower = lower;
    FUN_0113e080(&onLower, reinterpret_cast<const Float4A *>(&frames40[0].unknown0),
                 reinterpret_cast<const Float4A *>(&frames40[3].unknown0));

    const float upperScale = rate * 2.75f;
    const Float4A upperOffset((upper.x - onUpper.x) * upperScale,
                              (upper.y - onUpper.y) * upperScale,
                              (upper.z - onUpper.z) * upperScale, tipSide.w);
    const float lowerScale = rate * 3.62f;
    const Float4A lowerOffset((lower.x - onLower.x) * lowerScale,
                              (lower.y - onLower.y) * lowerScale,
                              (lower.z - onLower.z) * lowerScale, rootSide.w);
    springs.at(index).unknown20 = _mm_setr_ps(tipSide.x + upperOffset.x, tipSide.y + upperOffset.y,
                                              tipSide.z + upperOffset.z, upperOffset.w);
    springs.at(index).unknown10 =
        _mm_setr_ps(rootSide.x + lowerOffset.x, rootSide.y + lowerOffset.y,
                    rootSide.z + lowerOffset.z, lowerOffset.w);

    {
        const float t = 0.485f;
        const float u = 1.0f - t;
        Spring01078df0 &spring = springs.at(index);
        const Vec4 &target = frames40[3].unknown0;
        const float x =
            lane(target, 0) -
            (u * u * u * lane(spring.unknown0, 0) + 3.0f * u * u * t * lane(spring.unknown10, 0) +
             3.0f * u * t * t * lane(spring.unknown20, 0) + t * t * t * lane(spring.unknown30, 0));
        const float y =
            lane(target, 1) -
            (u * u * u * lane(spring.unknown0, 1) + 3.0f * u * u * t * lane(spring.unknown10, 1) +
             3.0f * u * t * t * lane(spring.unknown20, 1) + t * t * t * lane(spring.unknown30, 1));
        const float z =
            lane(target, 2) -
            (u * u * u * lane(spring.unknown0, 2) + 3.0f * u * u * t * lane(spring.unknown10, 2) +
             3.0f * u * t * t * lane(spring.unknown20, 2) + t * t * t * lane(spring.unknown30, 2));
        const float movedX = lane(spring.unknown20, 0) + x;
        const float movedY = lane(spring.unknown20, 1) + y;
        const float movedZ = lane(spring.unknown20, 2) + z;
        lane(spring.unknown20, 0) = movedX;
        lane(spring.unknown20, 1) = movedY;
        lane(spring.unknown20, 2) = movedZ;
    }
    {
        const float t = 0.175f;
        const float u = 1.0f - t;
        Spring01078df0 &spring = springs.at(index);
        const Vec4 &target = frames40[1].unknown0;
        const float x =
            lane(target, 0) -
            (u * u * u * lane(spring.unknown0, 0) + 3.0f * u * u * t * lane(spring.unknown10, 0) +
             3.0f * u * t * t * lane(spring.unknown20, 0) + t * t * t * lane(spring.unknown30, 0));
        const float y =
            lane(target, 1) -
            (u * u * u * lane(spring.unknown0, 1) + 3.0f * u * u * t * lane(spring.unknown10, 1) +
             3.0f * u * t * t * lane(spring.unknown20, 1) + t * t * t * lane(spring.unknown30, 1));
        const float z =
            lane(target, 2) -
            (u * u * u * lane(spring.unknown0, 2) + 3.0f * u * u * t * lane(spring.unknown10, 2) +
             3.0f * u * t * t * lane(spring.unknown20, 2) + t * t * t * lane(spring.unknown30, 2));
        const float movedX = lane(spring.unknown10, 0) + x;
        const float movedY = lane(spring.unknown10, 1) + y;
        const float movedZ = lane(spring.unknown10, 2) + z;
        lane(spring.unknown10, 0) = movedX;
        lane(spring.unknown10, 1) = movedY;
        lane(spring.unknown10, 2) = movedZ;
    }
}
