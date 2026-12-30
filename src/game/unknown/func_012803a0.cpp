/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their
 * translation unit is known. */
#include "tlg_game_name.h"
#include "tlg_game_object016c2da8.h"
#include "tlg_game_vector.h"
#include "tlg_libc.h"
#include "tlg_game_rotation.h"

/* derived names: FUN_012803a0 is this file's static initializer. It builds
 * the vector constants of tlg_game_vector.h into the file's own copies
 * (config/header_statics.base.txt), then 2 names from strings, in this order,
 * each registered with Name's destructor (0x1331800). */

extern const char D_15cb5dd[9];
extern const char D_15cb5e6[13];

Name D_5ad8290(D_15cb5dd, false);
Name D_5ad8294(D_15cb5e6, false);

/* derived name: the axis of a direction's smallest lane (func_0102fcb0.cpp) */
void FUN_013f3530(Float4 &out, const Float4 &direction); /* derived name */

/* derived name: a vector's first three lanes brought to a length, to zero where the vector is
 * shorter than 1e-30's root. Two sites in FUN_012805f0: the blend of the two directions (0x1280b54
 * to 0x1280b81, its test answered by the branch at 0x1280828) and the blend turned a quarter
 * (0x12808ef to 0x128094b) */
static inline void setLength(Float4A &v, float length)
{
    const float sq = v.x * v.x + v.y * v.y + v.z * v.z;
    const float scale = (sq < 1e-30f ? 0.0f : 1.0f / sqrtf(sq)) * length;
    v.x = v.x * scale;
    v.y = v.y * scale;
    v.z = v.z * scale;
}

/* derived names: a vector turned from one direction toward another by the
 * fraction `t` of the angle between them, its length the lengths' blend:
 * zero when either is shorter than 1e-30's root; where the two are parallel
 * the plain blend set and its length restored, and where that vanishes too
 * (opposite directions) the blend of the two turned a quarter about
 * FUN_013f3530's axis; otherwise the first direction turned through
 * FUN_0134b990 about the cross product by `t` of the angle (acosf of the
 * clamped cosine, in degrees), the turn's half angle's sine as the cosine a
 * quarter turn back over this file's VECTOR_HALF, its cosine in w. The
 * same work as FUN_0102ff00's (func_0102fcb0.cpp), over this file's constants. */
// NONMATCHING: round 3132F: linked, 1493 bytes against 1472 and 300 instructions against 296, 23 of
// them equal in place; the frame is the base's (0xa8).
// Left: the second direction's loads, x, z, y here and z, x, y in the base (0x1280647); the
// fraction, stored at the entry here and kept in xmm10 in the base (0x1280607 to 0x1280698); the
// registers that follow from the two.
void FUN_012805f0(Float4A *out, const Float4 *from, const Float4 *to, float t) /* derived name */
{
    const float fromSq = from->x * from->x + from->y * from->y + from->z * from->z;
    const float toSq = to->x * to->x + to->y * to->y + to->z * to->z;
    if (fromSq < 1e-30f || toSq < 1e-30f) {
        out->set(0.0f, 0.0f, 0.0f, 0.0f);
        return;
    }
    const float fromInv = 1.0f / sqrtf(fromSq);
    const float toInv = 1.0f / sqrtf(toSq);
    const Float4 a(from->x * fromInv, from->y * fromInv, from->z * fromInv, from->w);
    const float bx = to->x * toInv;
    const float by = to->y * toInv;
    const float bz = to->z * toInv;
    const float s = 1.0f - t;
    const float length = fromSq * fromInv * s + toSq * toInv * t;
    const float cx = a.y * bz - a.z * by;
    const float cy = a.z * bx - a.x * bz;
    const float cz = a.x * by - a.y * bx;
    const float crossSq = cx * cx + cy * cy + cz * cz;
    Float4 p;
    if (crossSq < 1e-30f) {
        out->set(s * from->x + t * to->x, s * from->y + t * to->y, s * from->z + t * to->z,
                 s * from->w + t * to->w);
        const float sq = out->x * out->x + out->y * out->y + out->z * out->z;
        if (sq < 1e-30f) {
            FUN_013f3530(p, a);
            const float ux = p.y * a.z - p.z * a.y;
            const float uy = p.z * a.x - p.x * a.z;
            const float uz = p.x * a.y - p.y * a.x;
            const float vx = by * p.z - bz * p.y;
            const float vy = bz * p.x - bx * p.z;
            const float vz = bx * p.y - by * p.x;
            out->set(ux * s + vx * t, uy * s + vy * t, uz * s + vz * t, 0.0f);
            setLength(*out, length);
        } else {
            setLength(*out, length);
        }
        return;
    }
    const float crossInv = 1.0f / sqrtf(crossSq);
    const float x = cx * crossInv;
    const float y = cy * crossInv;
    const float z = cz * crossInv;
    const float cosine = a.x * bx + a.y * by + a.z * bz;
    const float degrees =
        acosf(cosine < -1.0f ? -1.0f : (cosine < 1.0f ? cosine : 1.0f)) * 57.295776f * t;
    Vector4 turn = VECTOR_W;
    const Vector4 &half = VECTOR_HALF;
    const float hx = (degrees * lane(half.v, 0) - 90.0f) * 0.017453292f;
    const float hy = (degrees * lane(half.v, 1) - 90.0f) * 0.017453292f;
    const float hz = (degrees * lane(half.v, 2) - 90.0f) * 0.017453292f;
    const float hw = degrees * 0.017453292f * lane(half.v, 3);
    const float sx = cosf(hx);
    const float sy = cosf(hy);
    const float sz = cosf(hz);
    const float cw = cosf(hw);
    lane(turn.v, 0) = x * sx;
    lane(turn.v, 1) = y * sy;
    lane(turn.v, 2) = z * sz;
    lane(turn.v, 3) = cw;
    out->set(a.x, a.y, a.z, a.w);
    FUN_0134b990(&reinterpret_cast<const Float4A &>(turn), out);
    out->set(length * out->x, length * out->y, length * out->z, out->w);
}

/* derived name: the name the object is made under */
extern const char D_15c9ffc[17];

/* derived name: the complete constructor (called by the creator
 * FUN_01276d60): Object00c1b7f0's and the part's constructors inlined, the
 * vptr, the fields after the part, the five arrays given their sizes, then
 * the name set and the pointers after it cleared (FUN_00f6f220's form) */
Object016c2da8::Object016c2da8(const Name &name)
    : Object00c1b7f0(name), unknown194(), DisableFlag(0), _bank_max_angle(10.0f),
      _axis_offset_y(0.58f), _bank_interp_lv(4.5f), _recover_interp_lv(7.0f), _enable_4dir_bank(0),
      _disp_axis(1), _disp_pose(1), unknown3b0(0), unknown4d0(VECTOR_W.v), unknown4e0(VECTOR_W.v)
{
    sizeArrays();
    unknown230 = false;
    unknown234 = -1;
    unknown238 = -1;
    active23c = 0;
    unknown240 = 0;
    name22c = Name(D_15c9ffc, false);
    registry = 0;
    unknown260 = 0;
    unknown268 = 0;
}
