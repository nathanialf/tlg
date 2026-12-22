/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_libc.h"
#include "tlg_math.h"
#include "tlg_types.h"

/* derived names: a key of the track FUN_013304f0 samples, 0x40 bytes (a
 * byte, two vectors and an int, FUN_013304f0's stores) */
struct Key013304f0 {   /* derived name */
    u8 unknown0;       /* +0x0 */
    Float4A value;     /* +0x10 */
    Float4A unknown20; /* +0x20 */
    int unknown30;     /* +0x30 */
};

/* derived names: the object FUN_010a2e90 passes FUN_01405660 five times: a
 * track of keys sampled by FUN_013304f0 (its keys at +0x40, their count at
 * +0x48), then two points, the curve's start and its tangents */
struct Path01405660 { /* derived name */
    u8 unknown0[0xb0];
    Float4Data end;   /* +0xb0 */
    Float4Data start; /* +0xc0 */
    u8 unknownd0[0x10];
    Float4Data from;        /* +0xe0 */
    Float4Data fromTangent; /* +0xf0 */
    Float4Data toTangent;   /* +0x100 */
};

/* derived name: the key of the track at a time (FUN_013304f0, not written) */
void FUN_013304f0(Path01405660 *path, Key013304f0 *key, float time, int flag); /* derived name */

/* derived name: leaf_00517a50.cpp (a draft) */
void FUN_00517a50(Float4 *point, Float4 *tangent, const Float4Data *from, const Float4Data *to,
                  float fromX, float fromY, float fromZ, float toX, float toY, float toZ,
                  float t); /* derived name */

/* derived names: the path at `t`: the point between its start and end, the
 * track's value there, the offset of the curve's point from the point
 * between its two ends, and the curve's direction made unit length (scale 0
 * for a length within 1e-10) */
// NONMATCHING: 650 bytes for 703, two compiles (round 1497S): the calls, the stores and the
// arithmetic (the mid point's products before the curve's call, its sums after) are the base's; the
// base loads the four copied vectors whole (`vmovdqu`) and takes their lanes through integer
// registers (`vmovd`/`vpextrd`), where this reads them as floats from the copies and the fields
// (the copies' SROA form: a whole-vector use of each copy not found)
// Round 1569S (read, not compiled): the base's lanes are `vmovd`/`vpextrd` of the loaded register after it is
// stored whole into the copy's slot, the shape of GVN forwarding a lane load from a 16-byte vector store
// (getStoreValueForLoad's integer coercion, then InstCombine's extract); a memcpy copy is never forwarded. Lead: each
// copy a whole vector value stored into the local (an unaligned load: `vmovdqu`), its lanes read from the local.
// Round 2178C (read, not compiled): FUN_00517a50 takes its four vectors by reference, and the link promotes the two
// tangents to six floats (both read whole at 0x1405784 and 0x14057c2, their fourth lanes unused), as FUN_010efc00's in
// func_010ef520.cpp, where the same form is equal: the copies are Float4 locals (the lane constructor), stored whole
// by the unit stage and gone after the promotion. One copy, called from three units: an inline of a header. The link
// makes it local only when a second caller is written (D118): this one waits on FUN_013304f0 (0x1330ce3).
void FUN_01405660(Path01405660 *path, Float4A *value, Float4 *point, Float4 *offset,
                  Float4 *direction, float t) /* derived name */
{
    const Float4Data &start = path->start;
    const Float4Data &end = path->end;
    *point = Float4(start.x + (end.x - start.x) * t, start.y + (end.y - start.y) * t,
                    start.z + (end.z - start.z) * t, start.w);
    Key013304f0 key;
    FUN_013304f0(path, &key, t, 1);
    *value = key.value;

    const Float4Data from = path->from;
    const Float4Data to = path->end;
    const Float4Data fromTangent = path->fromTangent;
    const Float4Data toTangent = path->toTangent;
    const float midX = from.x + (to.x - from.x) * t;
    const float midY = from.y + (to.y - from.y) * t;
    const float midZ = from.z + (to.z - from.z) * t;
    Float4 curve;
    FUN_00517a50(&curve, direction, &from, &to, fromTangent.x, fromTangent.y, fromTangent.z,
                 toTangent.x, toTangent.y, toTangent.z, t);
    *offset = Float4(curve.x - midX, curve.y - midY, curve.z - midZ, curve.w);

    const float squared =
        direction->x * direction->x + direction->y * direction->y + direction->z * direction->z;
    const float scale = squared - 1e-10f > 0.0f ? 1.0f / sqrtf(squared) : 0.0f;
    direction->x = scale * direction->x;
    direction->y = scale * direction->y;
    direction->z = scale * direction->z;
}
