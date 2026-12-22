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
struct Bone010c25d0 {  /* derived name */
    Float4A position;  /* +0x0 */
    Rotation rotation; /* +0x10: handed whole to FUN_0135b050 (0x10c1d7e) */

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

/* derived names: a turn given as a direction in a plane; the direction's
 * sine and cosine are taken, the rotation turned by them about the axis,
 * and the direction left as its length along x. A direction too short
 * leaves the rotation as it is, the turn none (FUN_00fbd0c0; FUN_00fe1740
 * passes a direction with no turn yet, sine 0 and cosine 1) */
struct Turn00fbd0c0 { /* derived name */
    float x;          /* +0x0 */
    float y;          /* +0x4 */
    float sine;       /* +0x8 */
    float cosine;     /* +0xc */
};

void FUN_00fbd0c0(Float4A *rotation, int axis, Turn00fbd0c0 *turn); /* derived name */

inline Float4A Bone010c25d0::pointAt(float x, float y, float z)
{
    Float4A offset(x, y, z, 0.0f);
    FUN_0134b990(&rotation.xyzw, &offset);
    return Float4A(offset.x + position.x, offset.y + position.y, offset.z + position.z, 0.0f);
}

/* derived names: a point turned back by a rotation (leaf_0135b050.cpp); the
 * value four limits give for a direction's angle about the x axis
 * (leaf_013e8270.cpp) */
Float4A *FUN_0135b050(const Rotation *rotation, Float4A *point);   /* derived name */
float FUN_013e8270(const Float4 &direction, const Float4 &values); /* derived name */

/* derived names: a direction taken into the rotation's frame, and out of
 * it: turned in a local of the helper's own (both at [rbp-0x40], 0x10c1d5b
 * and 0x10c211f), its four floats read back whole without the vector's
 * alignment (`vmovdqu`, 0x10c1d83 and 0x10c2148) */
inline Float4 turnedBack(const Rotation &rotation, const Float4Data &direction)
{
    Float4A point(direction);
    const Float4Data &back = *FUN_0135b050(&rotation, &point);
    return Float4(back);
}

inline Float4A turnedBy(const Rotation &rotation, const Float4 &direction)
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
