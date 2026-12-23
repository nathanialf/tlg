/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_block.h"
#include "tlg_game_clamp.h"
#include "tlg_game_object00c14000.h"
#include "tlg_game_stacks00c09610.h"
#include "tlg_game_vector00fdab40.h"
#include "tlg_libc.h"
#include "tlg_math.h"
#include "tlg_types.h"
#include "tlg_game_rotationproduct.h"

/* derived names: the argument of a blend call: the weight of the second
 * pose (+0x0, FUN_00beef20's weight) and which pose is kept whole after the
 * blend when it has as many entries (+0x34: 1 the first, 2 the second) */
struct Argument00c08c00 { /* derived name */
    float weight;
    u8 unknown4[0x30];
    int keep; /* +0x34 */
};

void FUN_00beef20(Entry00c14000 *out, int count, const Entry00c14000 *first,
                  const Entry00c14000 *second, const Entry00c14000 *rest,
                  float weight); /* derived name */

enum {
    BLEND_TRANSLATION = 1, /* derived name */
    BLEND_ROTATION = 2,    /* derived name */
    BLEND_SCALE = 4,       /* derived name */
};

static const float BLEND_EPSILON = 1e-10f; /* derived name */

/* derived names: a rotation as a vector of four, and back */
static Vector4Loop vectorOf(const Float4A &q)
{
    Vector4Loop r;
    for (int k = 0; k < 4; ++k)
        r.v[k] = (&q.x)[k];
    return r;
}

static Float4A float4Of(const Vector4Loop &v)
{
    return Float4A(v.v[0], v.v[1], v.v[2], v.v[3]);
}

/* derived names: a call of the machine: the two transform blocks on top of
 * its first stack blended into a new block for the rest pose's count (at
 * +0xf0), by the weights of the holder on top of the second stack, one per
 * entry, when it holds any, else by the argument's one weight
 * (FUN_00beef20); then the pose the argument names copied over it when the
 * counts agree, the new block pushed and the two released. With fewer than
 * two blocks the one popped is pushed back. Returns 0. */
// NONMATCHING: in a mini with leaf_00ebf3f0.cpp (the release, which the link inlines): 1310 bytes for
// 1302, 218 of 324 instructions in order (round 1792F, six compiles). The loop is the base's (the
// weights read through the holder's signed indexer from a copy of the holder, a 64-bit index: the
// `i << 32` counter and `sar rax, 0x1e` at 0xc07ace; the copy's size `dec; cmovs; shl 6; add 0x50` from
// the unsigned count). Left: (1) the argument stays in r13 where the base spills it at entry (rbp-0x50,
// 0xc07a09) and keeps the stack guard's address in r12; the two popped blocks in r12/r15 for the base's
// r15/r13; (2) the base tests the kept pose 2 before 1 (0xc07d79) where this build makes the chain a
// switch (1 first): lead, one selected pose and one count test (the base duplicates the test into both
// arms); (3) the translation's y lane computed after its x store here. The blocks of the first stack are
// Transform00c09610 in the stacks header and Transforms00beee10 here (reinterpret_cast: no row until
// one model).
int FUN_00c07990(void *vm, const Argument00c08c00 *argument) /* derived name */
{
    Stacks00c09610 *self = static_cast<Stacks00c09610 *>(vm);
    Transform00c09610 *second = self->popTransform();
    Transform00c09610 *first = self->popTransform();
    if (!second || !first) {
        if (first)
            self->pushTransform(first);
        else if (second)
            self->pushTransform(second);
        return 0;
    }
    Holder00c09610 *holder = self->holderTop < 0 ? 0 : self->holders[self->holderTop];
    Transforms00beee10 *blend = FUN_00beee10(
        self->heap18, reinterpret_cast<Transforms00beee10 *>(self->reference)->count, 0);
    const Transforms00beee10 *from = reinterpret_cast<Transforms00beee10 *>(first);
    const Transforms00beee10 *to = reinterpret_cast<Transforms00beee10 *>(second);
    if (holder && holder->count != 0) {
        const Holder00c09610 weights = *holder;
        const u32 count = blend->count;
        const Transforms00beee10 *rest = reinterpret_cast<Transforms00beee10 *>(self->reference);
        for (size_t i = 0; i < count; i++) {
            const float maxWeight = 1.0f; /* derived name */
            const float t = clampTo(weights[i], 0.0f, maxWeight);
            const u32 fromFlags = from->entries[i].unknown30;
            const u32 toFlags = to->entries[i].unknown30;
            const Entry00c14000 &fromEntry = from->entries[i];
            const Entry00c14000 &toEntry = to->entries[i];
            const Entry00c14000 &restEntry = rest->entries[i];
            Entry00c14000 &entry = blend->entries[i];
            const u32 flags = fromFlags | toFlags;
            if (flags & BLEND_TRANSLATION) {
                const Float4A a =
                    (fromFlags & BLEND_TRANSLATION ? fromEntry : restEntry).transform.position;
                const Float4A b =
                    (toFlags & BLEND_TRANSLATION ? toEntry : restEntry).transform.position;
                entry.transform.position.x = (b.x - a.x) * t + a.x;
                entry.transform.position.y = (b.y - a.y) * t + a.y;
                entry.transform.position.z = (b.z - a.z) * t + a.z;
                entry.transform.position.w = a.w;
            }
            if (flags & BLEND_ROTATION) {
                const Vector4Loop a = vectorOf(
                    (fromFlags & BLEND_ROTATION ? fromEntry : restEntry).transform.rotation.xyzw);
                Vector4Loop b = vectorOf(
                    (toFlags & BLEND_ROTATION ? toEntry : restEntry).transform.rotation.xyzw);
                if (dot(a, b) < 0.0f) {
                    for (int k = 0; k < 4; ++k)
                        b.v[k] = -b.v[k];
                }
                const Vector4Loop q = (b - a) * t + a;
                const float lengthSquared = dot(q, q);
                Vector4Loop rotation; /* the identity where the blend is too short to normalize */
                rotation.v[0] = 0.0f;
                rotation.v[1] = 0.0f;
                rotation.v[2] = 0.0f;
                rotation.v[3] = 1.0f;
                if (lengthSquared > BLEND_EPSILON)
                    rotation = q * (1.0f / sqrtf(lengthSquared));
                entry.transform.rotation.xyzw = float4Of(rotation);
            }
            if (flags & BLEND_SCALE) {
                const Float4A a = (fromFlags & BLEND_SCALE ? fromEntry : restEntry).transform.scale;
                const Float4A b = (toFlags & BLEND_SCALE ? toEntry : restEntry).transform.scale;
                entry.transform.scale.x = (b.x - a.x) * t + a.x;
                entry.transform.scale.y = (b.y - a.y) * t + a.y;
                entry.transform.scale.z = (b.z - a.z) * t + a.z;
                entry.transform.scale.w = a.w;
            }
            entry.unknown30 = flags;
        }
    } else {
        const Transforms00beee10 *rest = reinterpret_cast<Transforms00beee10 *>(self->reference);
        FUN_00beef20(blend->entries, blend->count, from->entries, to->entries, rest->entries,
                     argument->weight);
    }
    if (argument->keep == 2) {
        if (to->count == blend->count) {
            int more = to->count - 1;
            if (more < 0)
                more = 0;
            const unsigned size = sizeof(Transforms00beee10) + more * sizeof(Entry00c14000);
            memcpy(blend, to, size);
        }
    } else if (argument->keep == 1) {
        if (from->count == blend->count) {
            int more = from->count - 1;
            if (more < 0)
                more = 0;
            const unsigned size = sizeof(Transforms00beee10) + more * sizeof(Entry00c14000);
            memcpy(blend, from, size);
        }
    }
    self->pushTransform(reinterpret_cast<Transform00c09610 *>(blend));
    FUN_00ebf3f0(first);
    FUN_00ebf3f0(second);
    return 0;
}

/* derived names: a call of the machine: the three transform blocks on top
 * of its first stack (c on top, then b, then a) made into a new block for
 * the rest pose's count, entry by entry where a or b holds the part: a's
 * part moved by the difference from c to b (translation added, rotation
 * composed with c's inverse times b's, scale multiplied by b's over c's;
 * none where b lacks the part, each missing part the rest pose's); the new
 * block pushed and the three released. With any block missing nothing is
 * pushed back. Returns 0. */
// NONMATCHING: 1148 bytes for 1243 in a mini with leaf_00ebf3f0.cpp (the three releases taken in, as the base),
// 20/284 in order (round 1798F, 3 compiles; single-unit the releases are calls: 967 bytes). The flow, the pops,
// the three parts, the products and the push are the base's. Left: (1) the base carries the translation's and
// the scale's difference as integers across the branch (`vmovd ecx, xmm3` at 0xc0764f, the empty arm `xor ecx,
// ecx` / `mov edx, 0x3f800000`): the difference is a copied four-float value whose lanes SROA types as i32;
// here floats; (2) the base copies the rotation it starts from whole with an unaligned load (`vmovups xmm0,
// [rax+0x10]` at 0xc076e4, a copy of 4-byte alignment into an aligned slot); here four integer moves (Float4A's
// own copy constructor); (3) the registers and the 0xb8-byte frame follow. FUN_013439c0 is class K.
int FUN_00c074b0(void *vm) /* derived name */
{
    Stacks00c09610 *self = static_cast<Stacks00c09610 *>(vm);
    Transform00c09610 *top = self->popTransform();
    Transform00c09610 *middle = self->popTransform();
    Transform00c09610 *bottom = self->popTransform();
    if (!top || !middle || !bottom)
        return 0;
    Transforms00beee10 *blend = FUN_00beee10(
        self->heap18, reinterpret_cast<Transforms00beee10 *>(self->reference)->count, 0);
    const Transforms00beee10 *a = reinterpret_cast<Transforms00beee10 *>(bottom);
    const Transforms00beee10 *b = reinterpret_cast<Transforms00beee10 *>(middle);
    const Transforms00beee10 *c = reinterpret_cast<Transforms00beee10 *>(top);
    const Transforms00beee10 *rest = reinterpret_cast<Transforms00beee10 *>(self->reference);
    const u32 count = blend->count;
    for (u32 i = 0; i < count; i++) {
        const u32 aFlags = a->entries[i].unknown30;
        const u32 bFlags = b->entries[i].unknown30;
        const u32 cFlags = c->entries[i].unknown30;
        const Entry00c14000 &aEntry = a->entries[i];
        const Entry00c14000 &bEntry = b->entries[i];
        const Entry00c14000 &cEntry = c->entries[i];
        const Entry00c14000 &restEntry = rest->entries[i];
        Entry00c14000 &entry = blend->entries[i];
        const u32 flags = aFlags | bFlags;
        if (flags & BLEND_TRANSLATION) {
            const Float4A from =
                (aFlags & BLEND_TRANSLATION ? aEntry : restEntry).transform.position;
            const Float4A &base =
                (cFlags & BLEND_TRANSLATION ? cEntry : restEntry).transform.position;
            Float4A move(0.0f, 0.0f, 0.0f, 0.0f);
            if (bFlags & BLEND_TRANSLATION) {
                const Float4A &to = bEntry.transform.position;
                move = Float4A(to.x - base.x, to.y - base.y, to.z - base.z, 0.0f);
            }
            entry.transform.position.x = move.x + from.x;
            entry.transform.position.y = move.y + from.y;
            entry.transform.position.z = move.z + from.z;
            entry.transform.position.w = from.w;
        }
        if (flags & BLEND_ROTATION) {
            const Quaternion from =
                (aFlags & BLEND_ROTATION ? aEntry : restEntry).transform.rotation;
            const Quaternion &base =
                (cFlags & BLEND_ROTATION ? cEntry : restEntry).transform.rotation;
            Quaternion turn;
            if (bFlags & BLEND_ROTATION) {
                const Quaternion inverse(-base.xyzw.x, -base.xyzw.y, -base.xyzw.z, base.xyzw.w);
                FUN_013439c0(&turn.xyzw, &inverse.xyzw, &bEntry.transform.rotation.xyzw);
            } else {
                turn.xyzw = Float4A(0.0f, 0.0f, 0.0f, 1.0f);
            }
            Quaternion rotation;
            FUN_013439c0(&rotation.xyzw, &from.xyzw, &turn.xyzw);
            entry.transform.rotation = rotation;
        }
        if (flags & BLEND_SCALE) {
            const Float4A from = (aFlags & BLEND_SCALE ? aEntry : restEntry).transform.scale;
            const Float4A &base = (cFlags & BLEND_SCALE ? cEntry : restEntry).transform.scale;
            Float4A factor(1.0f, 1.0f, 1.0f, 1.0f);
            if (bFlags & BLEND_SCALE) {
                const Float4A &to = bEntry.transform.scale;
                factor = Float4A(to.x / base.x, to.y / base.y, to.z / base.z, 1.0f);
            }
            entry.transform.scale.x = factor.x * from.x;
            entry.transform.scale.y = factor.y * from.y;
            entry.transform.scale.z = factor.z * from.z;
            entry.transform.scale.w = from.w;
        }
        entry.unknown30 = flags;
    }
    self->pushTransform(reinterpret_cast<Transform00c09610 *>(blend));
    FUN_00ebf3f0(bottom);
    FUN_00ebf3f0(middle);
    FUN_00ebf3f0(top);
    return 0;
}
