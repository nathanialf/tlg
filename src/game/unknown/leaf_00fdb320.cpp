/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_libc.h"
#include "tlg_math.h"

/* derived names: the owner FUN_00fce150 passes first (its +0x6c is read
 * here only: non-zero stops the motion) */
struct Spring00fdb320 { /* derived name */
    u8 unknown0[0x6c];
    int unknown6c;
};

/* derived name: a point moved by an offset scaled, then pulled toward the
 * offset in two steps of a damped spring, its velocity kept; the pull
 * scaled down by how far the point lies past a limit, the point then put
 * at the last step's pull times the limit; the offset taken off again at
 * the end. Both zeroed when the point is at the origin or the owner's
 * +0x6c is set (FUN_00fce150 passes its +0x430, +0x440 and a copy of
 * +0x3f0) */
// NONMATCHING: 693 bytes for 592, 15 of 129 by an aligned diff single-unit (round 1479E, 2 compiles): the
// entry, the length (sqrtf's estimate), the zeroing and the unswitched loop's arms the base's. Left: the
// base keeps the two steps a counted loop (`mov ecx, 2; dec ecx; jne`) in each unswitched copy, which
// stage 1's LoopUnroll would have unrolled (it is here): the count was not a constant to the unit's
// own optimiser (the link pipeline has no LoopUnroll, PassManagerBuilder.cpp addLTOOptimizationPasses),
// so it comes from another unit or argument the link folds; and the register numbering throughout.
void FUN_00fdb320(const Spring00fdb320 *owner, Float4A &position, Float4A &velocity, Float4A offset,
                  float damping, float drag, float limit, float scale)
{
    const float sx = offset.x * scale;
    const float sy = offset.y * scale;
    const float sz = offset.z * scale;
    const float px = position.x + sx;
    const float py = position.y + sy;
    const float pz = position.z + sz;
    position.x = px;
    position.y = py;
    position.z = pz;
    const float length = sqrtf(px * px + py * py + pz * pz);
    if (!(length >= 1e-5f) || owner->unknown6c != 0) {
        position.set(0.0f, 0.0f, 0.0f, 0.0f);
        velocity.set(0.0f, 0.0f, 0.0f, 0.0f);
        return;
    }
    const float ratio = length / limit;
    const float pull = (1.0f - damping) * 0.5f;
    const float kx = (offset.x - px) * pull;
    const float ky = (offset.y - py) * pull;
    const float kz = (offset.z - pz) * pull;
    float ax, ay, az;
    for (int i = 0; i < 2; ++i) {
        ax = kx - velocity.x * drag;
        ay = ky - velocity.y * drag;
        az = kz - velocity.z * drag;
        if (ratio > 1.0f) {
            ax *= 1.0f / ratio;
            ay *= 1.0f / ratio;
            az *= 1.0f / ratio;
        }
        const float vx = velocity.x + ax;
        const float vy = velocity.y + ay;
        const float vz = velocity.z + az;
        velocity.x = vx;
        velocity.y = vy;
        velocity.z = vz;
        const float nx = vx + position.x;
        const float ny = vy + position.y;
        const float nz = vz + position.z;
        position.x = nx;
        position.y = ny;
        position.z = nz;
    }
    if (ratio > 1.0f)
        position.set(ax * limit + sx, ay * limit + sy, az * limit + sz, offset.w);
    position.x -= sx;
    position.y -= sy;
    position.z -= sz;
}
