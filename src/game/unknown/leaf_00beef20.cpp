/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_libc.h"
#include "tlg_math.h"
#include "tlg_types.h"

/* derived names: a bone's key of a pose, 0x40 bytes: a translation, a
 * rotation and a scale, each present when its bit of the flags at +0x30 is
 * set (bit 0, 1 and 2) */
struct Key00beef20 {    /* derived name */
    Float4 translation; /* +0x0 */
    Float4 rotation;    /* +0x10 */
    Float4 scale;       /* +0x20 */
    unsigned flags;     /* +0x30 */
    u8 unknown34[0xc];
};

/* derived names: a bone of the blended pose, the key's layout with the
 * rotation 16-byte aligned (`vmovaps` store at 0xbef0cb) */
struct Bone00beef20 {   /* derived name */
    Float4 translation; /* +0x0 */
    Float4A rotation;   /* +0x10 */
    Float4 scale;       /* +0x20 */
    unsigned flags;     /* +0x30 */
    u8 unknown34[0xc];
};

/* derived names: the bones of two poses blended by the weight (clamped to
 * 0 to 1): each part that either pose has, taken from the rest pose where
 * one lacks it; translations and scales lerped (w the first's), rotations
 * by the shorter way, lerped and normalised (the identity when they cancel);
 * the bone keeps both poses' flags. Called by FUN_0059e8d0, FUN_00c07990
 * and FUN_00c07eb0. */
// NONMATCHING: 131/134, 576 bytes as the base (round 1187D, three compiles: copies of the parts,
// the flags read into locals, the first rotation a copy too; round 1566D, two compiles: the
// translation and the scale assigned whole from a four-float Float4, every lane computed before its
// stores, cookbook 36947's constructor order). Left: the latch's pointer steps, the base out (rdi),
// first (rcx), second (rdx), rest (r8); here second, first, rest, out
// Round 1656E (IR and machine dumps, no compile): the latch's IR has the four steps in the base's
// order (out, first, second, rest); loop strength reduction rewrites all four (out biased by 48) and
// its new steps are already second, first, rest, out at instruction selection: the order is LSR's
// (the order its fixups are rewritten in), not a scheduler's.
// Round 3010F, in a mini, refuted: the four records read by one index (593 B, 2/134); the count
// stepped last (the code did not move).
void FUN_00beef20(Bone00beef20 *out, int count, const Key00beef20 *first, const Key00beef20 *second,
                  const Key00beef20 *rest, float weight) /* derived name */
{
    static const float EPSILON = 1e-5f;
    const float t = weight < 0.0f ? 0.0f : (weight < 1.0f ? weight : 1.0f);
    for (; count != 0; --count, ++out, ++first, ++second, ++rest) {
        const unsigned firstFlags = first->flags;
        const unsigned secondFlags = second->flags;
        const unsigned flags = firstFlags | secondFlags;
        if (flags & 1) {
            const Float4 a = firstFlags & 1 ? first->translation : rest->translation;
            const Float4 b = secondFlags & 1 ? second->translation : rest->translation;
            out->translation =
                Float4((b.x - a.x) * t + a.x, (b.y - a.y) * t + a.y, (b.z - a.z) * t + a.z, a.w);
        }
        if (flags & 2) {
            const Float4 a = firstFlags & 2 ? first->rotation : rest->rotation;
            Float4 b = secondFlags & 2 ? second->rotation : rest->rotation;
            if (b.x * a.x + b.y * a.y + b.z * a.z + b.w * a.w < 0.0f) {
                b.x = -b.x;
                b.y = -b.y;
                b.z = -b.z;
                b.w = -b.w;
            }
            Float4A q((b.x - a.x) * t + a.x, (b.y - a.y) * t + a.y, (b.z - a.z) * t + a.z,
                      (b.w - a.w) * t + a.w);
            const float lengthSquared = q.x * q.x + q.y * q.y + q.z * q.z + q.w * q.w;
            if (lengthSquared > EPSILON * EPSILON) {
                const float scale = 1.0f / sqrtf(lengthSquared);
                q.set(q.x * scale, q.y * scale, q.z * scale, q.w * scale);
            } else {
                q.set(0.0f, 0.0f, 0.0f, 1.0f);
            }
            out->rotation = q;
        }
        if (flags & 4) {
            const Float4 a = firstFlags & 4 ? first->scale : rest->scale;
            const Float4 b = secondFlags & 4 ? second->scale : rest->scale;
            out->scale =
                Float4((b.x - a.x) * t + a.x, (b.y - a.y) * t + a.y, (b.z - a.z) * t + a.z, a.w);
        }
        out->flags = flags;
    }
}
