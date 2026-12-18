/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016a7650.h"
#include "tlg_game_trackingext.h"
#include "tlg_game_tracking00830610.h"
#include "tlg_game_transform00c587f0.h"
#include "tlg_game_view01336680.h"

/* derived names: the scene node's walks (leaf_00c56950.cpp's under its own
 * model; FUN_00c569b0 as leaf_0092c9d0.cpp declares it) */
int FUN_00c56950(Object016b85e0 *node);            /* derived name */
int FUN_00c569b0(Object016b85e0 *node, int value); /* derived name */

/* derived name: a float's bits */
static inline u32 floatBits(float value)
{
    union {
        float f;
        u32 u;
    } bits;

    bits.f = value;
    return bits.u;
}

/* derived name: a float whose exponent is all ones and whose mantissa is not
 * zero (the exponent tested first) */
static inline bool isNan(float value)
{
    const u32 bits = floatBits(value);
    return (bits & 0x7f800000) == 0x7f800000 && (bits & 0x7fffff) != 0;
}

/* derived name: a float of infinite size */
static inline bool isInf(float value)
{
    return (floatBits(value) & 0x7fffffff) == 0x7f800000;
}

/* derived names: slot 5 of the vtable at 0x16c6bb0 (Object016c6bb0,
 * tlg_game_object016c81c0.h; written as FUN_0133f810 is, without the
 * object, which it does not read): under the lock of the game's tracking,
 * each TrackingExt from the last to the first whose bit 0 of "Flags" is
 * clear and whose node is usable (bit 0 of +0x24) takes its transform from
 * the record of the same index: the rows at +0x10 and +0x20 (no NaN or
 * infinity in the first's three lanes, no NaN in the second's, neither of
 * length 0), the unit of their cross product, and the position at +0x0;
 * then the node's two walks, each under the world's reader lock. */
// NONMATCHING: single-unit 59/298, 1271 bytes for 1402 (round 1994S, 2 compiles): the lock, the
// loop's two counters (the components by a 64-bit index, the record's index truncated to int: the
// base's `shl/sar 32` counter and `imul 0xf0`), the second row's NaN tests, the lengths, the matrix's
// aligned rows and the two walks are the base's order. Left: the first row's NaN and infinity test
// is branchless in the base, six 64-bit masks of 0xffffffff or 0 (`cmovne rax, r8` with r8d
// 0xffffffff, 0x1340da8 to 0x1340e96; the same block in FUN_011a7d40 at 0x11a8d8e), where one `||`
// of the helpers gives branches; the source of a zero-extended all-ones lane mask is not found.
void FUN_01340bf0() /* derived name */
{
    Tracking00830610 *tracking = D_57c9390->tracking();
    tracking->lock.lock();
    const int count = tracking->components.size();
    for (s64 i = count; i-- > 0;) {
        const TrackingExt *ext =
            static_cast<const TrackingExt *>(tracking->components.begin()[i].get());
        if (ext->Flags & 1)
            continue;
        Object016b85e0 *node = ext->node;
        if (!node || !(node->unknown24 & 1))
            continue;
        const Record00217500 &record = D_57c9390->tracking()->record->records30.at(i);
        const Vec4 &a = record.unknown10.quad;
        const Vec4 &b = record.unknown20.quad;
        if (isNan(lane(a, 0)) || isNan(lane(a, 1)) || isNan(lane(a, 2)) || isInf(lane(a, 0)) ||
            isInf(lane(a, 1)) || isInf(lane(a, 2)))
            continue;
        if (isNan(lane(b, 0)) || isNan(lane(b, 1)) || isNan(lane(b, 2)))
            continue;
        if (!(lane(a, 0) * lane(a, 0) + lane(a, 1) * lane(a, 1) + lane(a, 2) * lane(a, 2) > 1e-5f))
            continue;
        if (!(lane(b, 0) * lane(b, 0) + lane(b, 1) * lane(b, 1) + lane(b, 2) * lane(b, 2) > 1e-5f))
            continue;
        Matrix01343890 transform;
        _mm_store_ps(&transform.rows[0].x, a);
        _mm_store_ps(&transform.rows[1].x, b);
        const float x = lane(a, 1) * lane(b, 2) - lane(a, 2) * lane(b, 1);
        const float y = lane(a, 2) * lane(b, 0) - lane(a, 0) * lane(b, 2);
        const float z = lane(a, 0) * lane(b, 1) - lane(a, 1) * lane(b, 0);
        const float lengthSquared = x * x + y * y + z * z;
        const float estimate = _mm_cvtss_f32(_mm_rsqrt_ss(_mm_set_ss(lengthSquared)));
        const float scale = estimate * -0.5f * (estimate * estimate * lengthSquared - 3.0f);
        transform.rows[2] = Float4A(scale * x, scale * y, scale * z, 0.0f);
        _mm_store_ps(&transform.rows[3].x, record.unknown0.quad);
        FUN_00c587f0(node, &transform, 0);
        D_5938c40->world->lockRead();
        FUN_00c56950(node);
        D_5938c40->world->unlockRead();
        D_5938c40->world->lockRead();
        FUN_00c569b0(node, 0);
        D_5938c40->world->unlockRead();
    }
    tracking->lock.unlock();
}
