/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_aim010c25d0.h"
#include "tlg_libc.h"

/* derived names: a rotation as a quaternion, x, y, z and w, 16-byte
 * aligned (leaf_00616e70.cpp) */
struct alignas(16) Quaternion { /* derived name */
    float x, y, z, w;
};

/* derived name: the rotation multiplied on the right by another, in place
 * (leaf_00616e70.cpp) */
void FUN_00616e70(Quaternion *q, const Quaternion *r);

/* derived names: the turn about one axis (0 x, 1 y, 2 z) by an angle given
 * as its sine and cosine, as a quaternion: the half angle's cosine from the
 * cosine (held between -1 and 1), its sine with the sine's sign in the
 * axis's lane; the rotation multiplied by it in place */
// NONMATCHING: every operation the base's (284 against 286 bytes, 2 compiles); left the schedule:
// the base stores the three zero lanes after the half angle's cosine (0xfbd45a to 0xfbd46d) where
// the build stores them first, and with it one register (-3.0 in xmm8, here xmm7) and the copy's
// two loads made before its stores
void FUN_00fbd3b0(Float4A *rotation, float sine, float cosine, int axis) /* derived name */
{
    float c = cosine < 1.0f ? cosine : 1.0f;
    if (cosine < -1.0f)
        c = -1.0f;
    const float half = c * 0.5f;
    const float plus = 0.5f + half;
    const float minus = 0.5f - half;
    float lanes[4] = {0.0f, 0.0f, 0.0f, sqrtf(0.0f > plus ? 0.0f : plus)};

    union {
        float f;
        u32 bits;
    } size, sign;

    size.f = sqrtf(0.0f > minus ? 0.0f : minus);
    sign.f = sine;
    size.bits = (size.bits & 0x7fffffffu) | (sign.bits >> 31) << 31;
    lanes[axis] = size.f;
    const Quaternion turn = {lanes[0], lanes[1], lanes[2], lanes[3]};
    FUN_00616e70(reinterpret_cast<Quaternion *>(rotation), &turn);
}
