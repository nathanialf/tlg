/* src/include/tlg_game_aim010c25d0.h: the object that turns two bones of a
 * pose toward points before them (FUN_010c25d0 the first, FUN_010c2a50 the
 * second; FUN_012ce440 is FUN_010c25d0 in another unit, over that unit's
 * VECTOR_ZERO and VECTOR_W). Every name here is derived; the class's other
 * fields are not traced. */
#ifndef TLG_GAME_AIM010C25D0_H
#define TLG_GAME_AIM010C25D0_H

#include "tlg_libc.h"
#include "tlg_math.h"
#include "tlg_simd.h"
#include "tlg_types.h"
#include "tlg_game_rotation.h"
#include "tlg_game_speed.h"
#include "tlg_game_vector.h"
#include "tlg_game_matrix010c25d0.h"

/* derived names: a bone's position and rotation (FUN_010c1ce0 copies the
 * first, FUN_010c25d0 the second, FUN_010c2a50 the third, each with two
 * aligned vector moves) */
struct Bone010c25d0 {    /* derived name */
    Float4A position;    /* +0x0 */
    Quaternion rotation; /* +0x10: handed whole to FUN_0135b050 (0x10c1d7e) */

    /* derived name: the point an offset in the bone's frame reaches */
    Float4A pointAt(float x, float y, float z);
};

struct Pose010c25d0 { /* derived name */
    Bone010c25d0 bones[3];
};

/* derived names: one bone's limits, three of them from +0xd8 of the
 * settings (the table at +0x180 follows them) */
struct Limit010c25d0 { /* derived name */
    float reach;       /* +0x0: the forward offset's scale (back when not positive) */
    float floor;       /* +0x4: the least of the bone's lift */
    u8 unknown8[0x38 - 0x8];
};

struct Settings010c25d0 { /* derived name */
    u8 unknown0[0xd8];
    Limit010c25d0 limits[3]; /* +0xd8 */
    Float4A directions[3];   /* +0x180: the first bone's, by the aimer's index */
    u8 unknown1b0[0x264 - 0x1b0];
    float weights[3]; /* +0x264 */
    u8 unknown270[0x528 - 0x270];
    float unknown528; /* +0x528: the share the aim's direction moves by */
};

/* derived names: the offsets one bone is aimed by, at +0xe0 and +0x140 of
 * the object */
struct Aim010c25d0 {  /* derived name */
    Float4A base;     /* +0x0 */
    Float4A forward;  /* +0x10 */
    Float4A backward; /* +0x20 */
    Float4A up;       /* +0x30 */
    Float4A down;     /* +0x40 */
    float angle;      /* +0x50: degrees about the bone's x axis */
};

/* derived name: a rotation turned about one axis by an angle given as its
 * sine and cosine */
void FUN_00fbd3b0(Float4A *rotation, float sine, float cosine, int axis); /* derived name */

/* derived name: a rotation turned about an axis by a direction in the plane
 * across it: x and y the direction, z and w its sine and cosine, taken here
 * and left there; the direction is left as its length along x. A direction
 * too short leaves the rotation as it is, the turn none. Every caller hands
 * an aligned vector (x, y, 0, 1), the direction with no turn yet
 * (0x11751aa to 0x11751c0; 0x1012f35 to 0x1012f4c); it is read here without
 * the vector's alignment (`vmovq` of x and y, 0xfbd0cc) */
void FUN_00fbd0c0(Float4A *rotation, int axis, Float4 *turn); /* derived name */

/* derived name: the cross product of a direction and a unit's axis constant:
 * the constant's z times the direction's y and x first, each lane finished in
 * turn after them. The base shows that order: the constant's z stands before
 * axis.y and after axis.x in their products (0x117518a, 0x117518e), and the
 * direction's z, last read for y's lane, holds xmm1 from 0x11750b0 to
 * 0x1175170 where its y holds xmm2 (the copy: FUN_00fe1740) */
inline Float4A crossProduct(const Float4A &a, const Vector4 &b) /* derived name */
{
    const float yz = a.y * lane(b.v, 2);
    const float xz = a.x * lane(b.v, 2);
    return Float4A(yz - a.z * lane(b.v, 1), a.z * lane(b.v, 0) - xz,
                   a.x * lane(b.v, 1) - a.y * lane(b.v, 0), 0.0f);
}

/* derived name: a rotation returned turned about an axis by a direction in
 * the plane across it: the rotation taken over first, then the direction with
 * no turn yet (FUN_01011560 turns one rotation twice, 0x1012f08 and
 * 0x1012f35) */
inline Float4A turnedAbout(const Vector4 &rotation, int axis, float x, float y) /* derived name */
{
    Float4A turned;
    turned = rotation.floats();
    Float4A turn(x, y, 0.0f, 1.0f);
    FUN_00fbd0c0(&turned, axis, &turn.unaligned());
    return turned;
}

inline Float4A Bone010c25d0::pointAt(float x, float y, float z)
{
    Float4A offset(x, y, z, 0.0f);
    FUN_0134b990(&rotation.xyzw, &offset);
    return Float4A(offset.x + position.x, offset.y + position.y, offset.z + position.z, 0.0f);
}

/* derived names: a point turned back by a rotation (leaf_0135b050.cpp); the
 * value four limits give for a direction's angle about the x axis
 * (leaf_013e8270.cpp) */
Float4A *FUN_0135b050(const Quaternion *rotation, Float4A *point); /* derived name */
float FUN_013e8270(const Float4 &direction, const Float4 &values); /* derived name */

/* derived names: a direction taken into the rotation's frame, and out of
 * it: turned in a local of the helper's own (both at [rbp-0x40], 0x10c1d5b
 * and 0x10c211f), its four floats read back whole without the vector's
 * alignment (`vmovdqu`, 0x10c1d83 and 0x10c2148) */
inline Float4 turnedBack(const Quaternion &rotation, const Float4Data &direction)
{
    Float4A point(direction);
    const Float4Data &back = *FUN_0135b050(&rotation, &point);
    return Float4(back);
}

inline Float4A turnedBy(const Quaternion &rotation, const Float4 &direction)
{
    Float4A point(direction);
    const Float4Data &reached = *FUN_0134b990(&rotation.xyzw, &point);
    return Float4A(reached);
}

/* derived name: the angle the limits drawn in to a share of themselves give
 * for a direction */
inline float limitWithin(const Float4 &direction, const Float4 &limits, float share)
{
    const Float4 inner(limits.x * share, limits.y * share, limits.z * share, limits.w * share);
    return FUN_013e8270(direction, inner);
}

class Aimer010c25d0 /* derived name */
{
  public:
    void aimBase();  /* derived name */
    void aimFirst(); /* derived name */

    u8 unknown0[0x10];
    Settings010c25d0 *settings; /* +0x10 */
    u8 unknown18[0x30 - 0x18];
    Pose010c25d0 *pose; /* +0x30 */
    u8 unknown38[0x48 - 0x38];
    Pose010c25d0 *source; /* +0x48 */
    u8 unknown50[0x64 - 0x50];
    int index; /* +0x64 */
    u8 unknown68[0x70 - 0x68];
    Float4A direction70; /* +0x70: the settings' direction of the index */
    Float4A direction80; /* +0x80 */
    Float4A direction90; /* +0x90: the direction aimed at, last the one reached */
    u8 unknowna0[0xb0 - 0xa0];
    Float4 limits;   /* +0xb0: the angles FUN_013e8270 blends */
    float unknownc0; /* +0xc0: the direction's z */
    float unknownc4; /* +0xc4: the direction's y */
    float lifts[2];  /* +0xc8 */
    u8 unknownd0[0xe0 - 0xd0];
    Aim010c25d0 aims[2]; /* +0xe0 */
    float unknown1a0;    /* +0x1a0 */
    float unknown1a4;    /* +0x1a4 */
};

#endif
