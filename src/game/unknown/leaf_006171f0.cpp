/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_libc.h"
#include "tlg_math.h"
#include "tlg_simd.h"

/* derived names: the distance from the second point to the line from the
 * first through `point` while it lies between them (the first point's
 * offsets from both ends not behind it), else to the nearer end: the
 * direction made unit lane by lane (by 1 where its length is under 1e-5, z
 * up then); 4 callers in FUN_00671470 */
// NONMATCHING: 5/136, 616 bytes for 558 (round 1487B, two compiles): the blocks are the base's
// (the far end's offsets computed at the entry, the else arm testing the first dot again with
// its own compare, which JumpThreading does not fold into the first: written `along >= 0` both
// times the build sends that arm straight to the negation, 23/125 at 559 bytes); left: register
// allocation: the base keeps the far end's y and z on the stack from the entry (`vmovss
// [rbp-0x54], xmm5; vmovss [rbp-0x58], xmm4`) and spills the segment's x and z as vectors, where
// this build spills x, y and z of the segment and moves the end points between registers
float FUN_006171f0(const Float4 &point, float ax, float ay, float az, float bx, float by,
                   float bz) /* derived name */
{
    const float abx = bx - ax;
    const float aby = by - ay;
    const float abz = bz - az;
    const float apx = point.x - ax;
    const float apy = point.y - ay;
    const float apz = point.z - az;
    const float bpx = point.x - bx;
    const float bpy = point.y - by;
    const float bpz = point.z - bz;
    const float along = abx * apx + aby * apy + abz * apz;
    float rx;
    float ry;
    float rz;
    if (along >= 0.0f && bpx * apx + bpy * apy + bpz * apz >= 0.0f) {
        const float length = sqrtf(apx * apx + apy * apy + apz * apz);
        Vec4 divisor = _mm_setr_ps(1.0f, 1.0f, 1.0f, 1.0f);
        if (length >= 1e-5f)
            divisor = _mm_setr_ps(length, length, length, length);
        Vec4 quotient;
        lane(quotient, 0) = apx / lane(divisor, 0);
        lane(quotient, 1) = apy / lane(divisor, 1);
        lane(quotient, 2) = apz / lane(divisor, 2);
        lane(quotient, 3) = point.w / lane(divisor, 3);
        const Vec4 up = _mm_setr_ps(0.0f, 0.0f, 1.0f, 0.0f);
        const Vec4 &direction = length < 1e-5f ? up : quotient;
        const float t =
            lane(direction, 0) * abx + lane(direction, 1) * aby + lane(direction, 2) * abz;
        rx = (ax - bx) + lane(direction, 0) * t;
        ry = (ay - by) + lane(direction, 1) * t;
        rz = (az - bz) + lane(direction, 2) * t;
    } else if (along < 0.0f) {
        rx = -abx;
        ry = -aby;
        rz = -abz;
    } else {
        rx = bpx;
        ry = bpy;
        rz = bpz;
    }
    return sqrtf(rx * rx + ry * ry + rz * rz);
}
