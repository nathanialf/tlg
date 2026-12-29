/* src/include/tlg_game_object00774560.h: the class whose vtable is at
 * 0x16acd78 and whose destructor is 0x774560, a base of several game classes
 * (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT00774560_H
#define TLG_GAME_OBJECT00774560_H

#include <float.h>
#include <stddef.h>

#include "tlg_types.h"
#include "tlg_libc.h"
#include "tlg_game_name.h"
#include "tlg_math.h"
#include "tlg_game_array.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_bhvnode.h"
#include "tlg_game_clamp.h"
#include "tlg_game_node.h"
#include "tlg_game_object016a7620.h"
#include "tlg_game_object016b7e70.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_simd.h"
#include "tlg_game_object01367690.h"
#include "tlg_game_object007540e0.h"
#include "tlg_game_object0136b4f0.h"
#include "tlg_game_joints0148a5e0.h"
#include "tlg_game_path00b0bbf0.h"
#include "tlg_game_pointrotation.h"
#include "tlg_game_record0136a480.h"
#include "tlg_game_result013685a0.h"
#include "tlg_game_rigidbodyext.h"
#include "tlg_game_rotationproduct.h"
#include "tlg_game_transform00c14000.h"
#include "tlg_game_vector.h"
#include "tlg_game_vector00fdab40.h"

class Object016a76f8; /* tlg_game_object013d35e0.h */

/* derived names: a rotation scaled to unit length; the identity where its
 * squared length is no more than the epsilon squared (0x2edbe6fe, one ulp
 * under the float nearest 1e-10). In FUN_00764ff0 and twice in FUN_0077a2d0
 * (0x77a322 to 0x77a3b4, 0x77a585 to 0x77a5ee). Under -ffast-math
 * the inverse length is the estimate and one Newton step (`vrsqrtss`, the
 * factors -0.5 and -3.0: LLVM 3.7's reciprocal square root estimate,
 * DAGCombiner::BuildRsqrtEstimate) */
static inline Quaternion normalized(const Quaternion &q) /* derived name */
{
    const float lengthSquared =
        q.xyzw.x * q.xyzw.x + q.xyzw.y * q.xyzw.y + q.xyzw.z * q.xyzw.z + q.xyzw.w * q.xyzw.w;
    if (lengthSquared > VECTOR_EPSILON_SQ_VALUE) {
        const float scale = 1.0f / sqrtf(lengthSquared);
        return Quaternion(q.xyzw.x * scale, q.xyzw.y * scale, q.xyzw.z * scale, q.xyzw.w * scale);
    }
    return Quaternion(0.0f, 0.0f, 0.0f, 1.0f);
}

/* derived names: a three-float vector, added lane by lane into a new value
 * (0x77bb12 to 0x77bb52: the three loads of one operand and the three adds
 * before the three stores, each lane a scalar add: with its own copy
 * constructor a vector returned by value travels through the hidden pointer,
 * not as two lanes in one register and a third in another; four-byte
 * aligned: FUN_01343bb0's result sits below the 16-byte product in
 * FUN_00777b10's frame) */
struct Vector0077bac0 { /* derived name */
    float x;
    float y;
    float z;

    /* left unset: DynamicsAerial's constructor leaves its +0x110 alone (no
     * store there in FUN_00760f90) */
    Vector0077bac0() {}

    Vector0077bac0(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}

    Vector0077bac0(const Vector0077bac0 &o) : x(o.x), y(o.y), z(o.z) {}

    /* a point's x, y and z */
    explicit Vector0077bac0(const Float4A &p) : x(p.x), y(p.y), z(p.z) {}

    /* the same with a float's alignment: three 4-byte loads of a body's vector (0x79f5c4 to 0x79f5d0
     * of +0x13d0 in FUN_0079f570; 0x7614e3 to 0x7614f0 and 0x761543 to 0x761550 of +0x1bb0 in
     * FUN_00761220) */
    explicit Vector0077bac0(const Float4 &p) : x(p.x), y(p.y), z(p.z) {}
};

inline Vector0077bac0 operator+(const Vector0077bac0 &a, const Vector0077bac0 &b)
{
    return Vector0077bac0(a.x + b.x, a.y + b.y, a.z + b.z);
}

inline Vector0077bac0 operator-(const Vector0077bac0 &a, const Vector0077bac0 &b)
{
    return Vector0077bac0(a.x - b.x, a.y - b.y, a.z - b.z);
}

/* derived name: a vector scaled, the factor read first (0x762b6e) */
inline Vector0077bac0 operator*(float s, const Vector0077bac0 &v)
{
    return Vector0077bac0(s * v.x, s * v.y, s * v.z);
}

/* derived names: a point moved by a vector, its w kept (0x777bdf to
 * 0x777c71: the w read as an int and stored back as one) */
inline Float4A operator+(const Float4A &point, const Vector0077bac0 &v)
{
    return Float4A(point.x + v.x, point.y + v.y, point.z + v.z, point.w);
}

/* derived name: a four-float vector scaled, its w kept (FUN_00761f10: x, y and
 * z multiplied and w moved as an integer, 0x76246d, 0x7625cf and 0x762809;
 * slot 14 of the same class at 0x762b6e, whose w goes back unchanged) */
inline Float4A operator*(float s, const Float4A &v)
{
    return Float4A(s * v.x, s * v.y, s * v.z, v.w);
}

/* derived name: the same divided, by one division (FUN_00761f10 at 0x76247a
 * and 0x7625af: the point is taken before the division is made, so its owner
 * is read ahead of the test at 0x76245c); Vector4Loop's has the same form */
inline Float4A operator/(const Float4A &v, float s)
{
    const float inverse = 1.0f / s;
    return Float4A(v.x * inverse, v.y * inverse, v.z * inverse, v.w);
}

/* derived names: the same with the vector first, its lanes read behind the
 * point's (0x7a9777 to 0x7a97a3: the point's lanes in registers, the
 * vector's added from memory; on the left at 0x78fa76 to 0x78fa8d). Defined
 * in func_00775420.cpp and in line at the link: FUN_0078ef00 keeps the point it
 * hands on whole over its calls (0x78f3d4, 0x78f673) and takes the w out of
 * that copy (0x78f972) */
Float4A operator+(const Vector0077bac0 &v, Float4A point);

/* derived names: a tracker of the body's (+0x50e0): its value at +0x30
 * set by slot 17 of the holders, the whole cleared to its start when the
 * held object's int at +0x58 is zero (FUN_00777cb0) */
struct alignas(16) TrackerA00777cb0 { /* derived name */

    void reset() /* derived name */
    {
        unknown0 = 0;
        unknown10 = Float4A(0.0f, 0.0f, 0.0f, 1.0f);
        unknown20 = FLT_MAX;
        unknown24 = 0.0f;
        unknown28 = 0.0f;
        unknown2c = -1;
        unknown30 = 0;
    }

    int unknown0; /* +0x0 */
    u8 unknown4[0xc];
    Float4A unknown10; /* +0x10 */
    float unknown20;   /* +0x20 */
    /* +0x24, +0x28: floats, their zero stores kept apart from the ints'
     * (four int stores in a row are one vector store) */
    float unknown24;
    float unknown28;
    int unknown2c; /* +0x2c */
    int unknown30; /* +0x30 */
};

/* derived names: the body's other trackers (+0x5180 and +0x51e0, 0x60
 * bytes each): the value at +0x5c set by slot 17 of the holders, the whole
 * cleared when the held object's int at +0x58 is zero (FUN_0079c700) */
struct alignas(16) TrackerB0079c700 { /* derived name */

    void reset() /* derived name */
    {
        unknown0 = Float4A(0.0f, 0.0f, 0.0f, 1.0f);
        unknown10 = Float4A(0.0f, 0.0f, 0.0f, 1.0f);
        unknown20 = Float4A(0.0f, 0.0f, 0.0f, 1.0f);
        unknown30 = 0;
        unknown34 = FLT_MAX;
        unknown38 = FLT_MAX;
        unknown3c = FLT_MAX;
        unknown44 = -1;
        unknown48 = 0;
        unknown4c = 0;
        unknown50 = 0;
        unknown54 = 0;
        unknown58 = 0;
        unknown5c = 0;
    }

    Float4A unknown0;  /* +0x0 */
    Float4A unknown10; /* +0x10 */
    Float4A unknown20; /* +0x20 */
    int unknown30;     /* +0x30 */
    float unknown34;   /* +0x34 */
    float unknown38;   /* +0x38 */
    float unknown3c;   /* +0x3c */
    int unknown40;     /* +0x40: not cleared */
    int unknown44;     /* +0x44 */
    int unknown48;     /* +0x48 */
    int unknown4c;     /* +0x4c */
    int unknown50;     /* +0x50 */
    int unknown54;     /* +0x54 */
    int unknown58;     /* +0x58 */
    int unknown5c;     /* +0x5c */
};

/* derived names: the plain fields of the tracker below, copied as one block
 * of 0x3c bytes (two overlapping 32-byte moves, at +0x30 and +0x4c: 0x7563fe
 * to 0x756413) */
struct Values00799560 { /* derived name */
    int isSet;       /* +0x30: 1 from FUN_00755d60; nothing is asked while it is zero (0x75641c) */
    float unknown34; /* +0x34 */
    float unknown38; /* +0x38 */
    float unknown3c; /* +0x3c */
    float unknown40; /* +0x40 */
    int unknown44;   /* +0x44 */
    int index;       /* +0x48: the record's among the part's (0x75642a) */
    float unknown4c; /* +0x4c */
    float unknown50; /* +0x50: what FUN_0075cee0 gives FUN_00755d60 (0x756099) */
    float unknown54; /* +0x54: a length, from FUN_00755d60 (0x75609e) */
    /* +0x58: whether the way one way and the other was answered (0x75680a,
     * 0x75698b) */
    int hasFound[2];
    float found[2]; /* +0x60: the answers (0x756819, 0x75699a) */
    int unknown68;  /* +0x68 */
};

/* derived names: the body's tracker at +0x4fe0, the int at +0x68 set by
 * Object016ad7a0's slot 17, the whole cleared when its first link's held
 * object has a zero at +0x58 (FUN_00799560) */
struct alignas(16) TrackerC00799560 { /* derived name */

    void reset() /* derived name */
    {
        unknown0 = Float4A(0.0f, 0.0f, 0.0f, 1.0f);
        unknown10 = Float4A(0.0f, 0.0f, 0.0f, 1.0f);
        unknown20 = Float4A(0.0f, 0.0f, 0.0f, 1.0f);
        values.isSet = 0;
        values.unknown34 = FLT_MAX;
        values.unknown38 = FLT_MAX;
        values.unknown3c = FLT_MAX;
        values.unknown40 = FLT_MAX;
        values.unknown44 = 0;
        values.index = -1;
        values.unknown4c = 1.0f;
        values.unknown50 = 0.0f;
        values.unknown54 = 0.0f;
        values.hasFound[0] = 0;
        values.hasFound[1] = 0;
        values.found[0] = FLT_MAX;
        values.found[1] = FLT_MAX;
        values.unknown68 = 0;
    }

    /* INFERRED that it is written; the bytes show the copy alone: the vectors
     * one by one, the rest as one block (0x7563d8 to 0x756413) */
    TrackerC00799560 &operator=(const TrackerC00799560 &other)
    {
        unknown0 = other.unknown0;
        unknown10 = other.unknown10;
        unknown20 = other.unknown20;
        values = other.values;
        return *this;
    }

    Float4A unknown0;      /* +0x0 */
    Float4A unknown10;     /* +0x10 */
    Float4A unknown20;     /* +0x20 */
    Values00799560 values; /* +0x30 */
};

/* derived names: the body's part at +0x4f80: its records at +0x38, points
 * of a path; the tracker is its own (FUN_007563b0 writes it at +0x60 of the
 * part, and FUN_00799560 hands that one in with the part); the rest is not
 * traced */
struct Part00799560 { /* derived name */
    u8 unknown0[0x4];
    u32 unknown4; /* +0x4: bits 0x1 and 0x10 let the debug geometry be handed on (0x798ac9) */
    int id;       /* +0x8: handed on in FUN_007a5aa0's request (0x7567e3) */
    u8 unknownc[0x4];
    float
        unknown10; /* +0x10: the most a hit lies off the place FUN_00797d40 holds the body to (0x798d2f) */
    u8 unknown14[0xc];
    Edges007a5270 way; /* +0x20: handed on whole to FUN_007a5270 (0x798422), its edges at +0x38 */
    u8 unknown48[0x14];
    float unknown5c;          /* +0x5c: the most a length counts in FUN_00755d60 (0x755f42) */
    TrackerC00799560 tracker; /* +0x60 */
    Float4A direction;        /* +0xd0: the tracked record's (0x75644e) */
};

/* derived names: the body's part at +0x5120: a path's points at +0x38 (0x79b0b8) and the most a
 * length counts along them (0x79b1b6), as the part at +0x4f80 begins; the rest is not traced */
struct Part0079af40 { /* derived name */
    u8 unknown0[0x8];
    int id; /* +0x8 */
    u8 unknownc[0x14];
    Edges007a5270 way; /* +0x20: its edges at +0x38, their number at +0x40 */
    u8 unknown48[0x14];
    float unknown5c; /* +0x5c */
};

/* derived names: the body's object at +0xc00 keeps two ints at +0x60 and
 * +0x64; a change to either sets its flag bit 2 (`or byte [rax+0x20], 4`
 * only where the value differs: the overrides of slot 6 in func_00775420.cpp,
 * Object016accb0's slot 7) */
struct State00774760 : public Object016b9108 { /* derived name */

    void setUnknown60(int value) /* derived name */
    {
        if (unknown60 != value) {
            unknown60 = value;
            flags |= 4;
        }
    }

    void setUnknown64(int value) /* derived name */
    {
        if (unknown64 != value) {
            unknown64 = value;
            flags |= 4;
        }
    }

    /* derived name: a float with the flag bit 1, set when it differs by
     * more than 0.0001 (FUN_0076c070 at 0x76c29f) */
    void setUnknownb8(float value)
    {
        if (fabsf(unknownb8 - value) > 0.0001f) {
            unknownb8 = value;
            flags |= 2;
        }
    }

    u8 unknown24[0x3c];
    int unknown60; /* +0x60 */
    int unknown64; /* +0x64 */
    u8 unknown68[0x50];
    float unknownb8; /* +0xb8 */
};

/* derived names: what the pointer at +0x68 of the class below holds: a
 * rotation at +0xb90, a point at +0xba0 and where they are put back to
 * (the slot-14 overrides FUN_0077bac0 and on); the rest is not traced */
/* derived names: a group of the body's (+0x5c18): its members and their
 * count (FUN_00773aa0, FUN_00773e40) */
struct Group00773aa0 {        /* derived name */
    Object016b9108 **members; /* +0x0 */
    int count;                /* +0x8 */
};

/* derived names: what Body0077bac0 holds at +0x5f50, handed to FUN_007595d0
 * with the body; not traced */
struct Part007595d0 { /* derived name */
    u8 unknown0[0x90];
};

/* derived names: an item of the body's array at +0x5fe0: a counted object
 * with a Name at +0x14 (FUN_0079d640 looks the scene node it names up) */
struct Item0079d640 : public Counted00c14bc0 { /* derived name */
    u8 unknownc[0x8];
    Name name14; /* +0x14 */
};

class Object016ac7c8;

/* derived names: what the body holds at +0x6000 of the place it is drawn to, read by Object016ad9f8's
 * slot 9 (FUN_0079ce90): two heights, a point and a velocity, each with the int that says it is set */
struct Placement6000 { /* derived name */
    int hasHeight10;   /* +0x0 (0x79d20b) */
    u8 unknown4[0x8];
    float heightc;  /* +0xc (0x79d13b) */
    float height10; /* +0x10 (0x79d218) */
    u8 unknown14[0x10];
    int hasPoint; /* +0x24 (0x79d16a) */
    u8 unknown28[0x8];
    Float4A point; /* +0x30 (0x79d1be) */
    u8 unknown40[0x10];
    int hasVelocity; /* +0x50 (0x79d074) */
    u8 unknown54[0xc];
    Float4A velocity; /* +0x60 (0x79d087) */
};

/* the character itself, the class of the type "CustomProxyExt" (tlg_game_object016ac7c8.h), as its
 * dynamics read it. The registration names its parent, "CharacterProxyExt" (FUN_006e1f00, 0x70407e):
 * the node at +0x28, the "mass" at +0xd0 and the int at +0xd4 are that class's and its bases' */
struct Body0077bac0 : CharacterProxyExt { /* derived name */

    /* the rotation turned by another, handed as the vector inside: its
     * address is formed at the call, before the body's own (`lea rdx,
     * [r14+0x160]` before `lea rsi, [r12+0xb90]` at 0x79d4fa, 0x76512f) */
    void turn(const Float4A &by) /* derived name */
    {
        Quaternion product;
        FUN_013439c0(&product.xyzw, &rotation.xyzw, &by);
        rotation = product;
    }

    /* by a point, its x, y and z read where they stand: the step's position, stored whole in the
     * record (0x7209e4 to 0x720aa3) and read lane by lane by each slot 14 (FUN_0077bac0) */
    void move(const Float4A &by) /* derived name */
    {
        position = Float4A(position.x + by.x, position.y + by.y, position.z + by.z, position.w);
    }

    /* the point moved by a vector, its w left as it is */
    void move(const Vector0077bac0 &by) /* derived name */
    {
        position = position + by;
    }

    u8 unknowne4[0x640 - 0xe4];
    float unknown640; /* +0x640: the value Object016ad9f8's slot 9 eases (0x79d34c) */
    u8 unknown644[0x1c];
    /* +0x660: a reference emptied by compare-and-swap (FUN_0076c070) */
    AtomicRef0045c470<Object016b9108> held660;
    u8 unknown668[0x10];
    int unknown678; /* +0x678: a kind: 2 read by Object016ad868's slot 6, 2, 3 and 24 by Object016ad9f8's */
    u8 unknown67c[0x458];
    int unknownad4; /* +0xad4: bit 0 has the animation follow another's (0x763de4) */
    u8 unknownad8;
    u8 unknownad9; /* +0xad9: its bit 2 read by Object016ad480's slot 6 (FUN_00785d40) */
    u8 unknownada[0x6];
    /* +0xae0: bit 8 lets DynamicsAerial's slot 7 add the inherited velocity
     * to the root motion (0x7624f3) */
    unsigned flagsae0;
    /* +0xae4: bit 8 lets Object016acb20's slot 19 turn the step into the frame of its up (0x7677e6) */
    unsigned flagsae4;
    u8 unknownae8[0x10];
    /* +0xaf8, +0xafc, +0xb00: flags Object016ad480's slot 6 joins to those at +0x3928 (FUN_00785d40) */
    int unknownaf8;
    int unknownafc;
    int unknownb00;
    u8 unknownb04[0x4];
    int unknownb08; /* +0xb08: masked by Object016accb0's int at +0x168 in its slot 7 */
    /* +0xb0c: the state's at +0x64 (the overrides of slot 6 in
     * func_00775420.cpp); Object016acbe8's slot 7 hands it over with bit 31
     * set (0x76aad2), its slot 9 without it */
    int unknownb0c;
    u8 unknownb10[0x80];
    Quaternion rotation; /* +0xb90 */
    /* +0xba0: a point; slot 14 moves its x, y and z (follow(), the w left
     * as it is), FUN_0079d4a0 sets it whole from +0x13c0, one aligned copy */
    Float4A position;
    u8 unknownbb0[0x44];
    float unknownbf4; /* +0xbf4: the state's at +0xb8 (FUN_0076c070) */
    u8 unknownbf8[0x8];
    Ref00503fb0<RigidBodyExt> bodyc00; /* +0xc00 */
    u8 unknownc08[0x8];
    Ref00503fb0<Object016ac7c8> heldc10; /* +0xc10: Object016ac990's at +0x120 (FUN_00764ef0) */
    u8 unknownc18[0x38];
    Float4A unknownc50; /* +0xc50: (0, 0, 0, 1) from Object016ad480's slot 6 (FUN_00785d40) */
    u8 unknownc60[0x6d0];
    int unknown1330; /* +0x1330: while it is not zero slot 14 leaves the body where it put it back (FUN_0079d4a0) */
    u8 unknown1334[0x5c];
    /* +0x1390, +0x13a0, +0x13d0, +0x13f0: copied out with +0x1330, +0x13c0
     * and +0x13e0 by Object016ad480's slot 11 (FUN_0078b710); not traced */
    Float4A unknown1390;
    Float4A unknown13a0;
    u8 unknown13b0[0x10];
    Float4A unknown13c0; /* +0x13c0: the point the body is put back to */
    Float4A unknown13d0;
    Float4A unknown13e0; /* +0x13e0: the rotation the body is put back to */
    Float4A unknown13f0;
    u8 unknown1400[0x40];
    Vector0077bac0 unknown1440; /* +0x1440: taken off the pose's position by FUN_00799350 */
    u8 unknown144c[0x8c];
    int unknown14d8; /* +0x14d8: while it is zero slot 20 queues nothing (FUN_00774950) */
    u8 unknown14dc[0x2c];
    /* +0x1508: a node whose parent's mover takes slot 20's requests, its
     * point at +0x120 their base (FUN_00774950) */
    Object016b85e0 *node1508;
    u8 unknown1510[0x250];
    Float4A unknown1760; /* +0x1760: a vector FUN_007786b0 hands on while it is longer than 5e-5 */
    u8 unknown1770[0x330];
    Object016b7e70
        joints1aa0; /* +0x1aa0: the joints' placements, handed to FUN_00c14490 (0x762267) */
    u8 unknown1af8[0x14];
    int unknown1b0c; /* +0x1b0c: copied to +0x3c of the object by FUN_007950a0 */
    u8 unknown1b10[0x104];
    /* +0x1c14: 7 where FUN_0078e160 asks the walker's elements for the edge to
     * count its steps on (0x78e73d) */
    int unknown1c14;
    /* +0x1c18: 39, 40 or 41 choose where Object016accb0's slot 7 takes the
     * rotation from (FUN_007701b0) */
    int unknown1c18;
    u8 unknown1c1c[0x4c4];
    /* +0x20e0: while it is set, Object016ad868's slot 17 turns its direction
     * toward +0x2100 and copies it to +0x2110 (FUN_0079a690) */
    int unknown20e0;
    u8 unknown20e4[0x4];
    /* +0x20e8: while it is set, slot 17 stores an offset at +0x2130
     * (FUN_0079a690, FUN_00762bd0) */
    int unknown20e8;
    u8 unknown20ec[0x14];
    Float4A unknown2100; /* +0x2100 */
    Float4A unknown2110; /* +0x2110 */
    Float4A unknown2120; /* +0x2120: a point Object016ad868's slot 6 copies (FUN_00799ae0) */
    Float4A offset2130;  /* +0x2130: a point less the context's position */
    u8 unknown2140[0x30];
    Result013685a0
        result2170; /* +0x2170: copied whole into the hit of the object at +0x70 when found (0x77c502 to 0x77c555) */
    u8 unknown21e0[0xe8];
    /* +0x22c8: a total that starts from zero again when a step of the other
     * sign is added (FUN_0079a690, FUN_007790f0) */
    float total22c8;
    u8 unknown22cc[0xc4];
    Vector0077bac0
        unknown2390; /* +0x2390: the offsets of slot 20's requests added up (FUN_00774950) */
    u8 unknown239c[0x300];
    Name name269c; /* +0x269c: the held node's attribute is found by it (0x79f611) */
    u8 unknown26a0[0x1288];
    int unknown3928; /* +0x3928: flags Object016ad480's slot 6 copies (FUN_00785d40) */
    u8 unknown392c[0xd04];
    Object007540e0 edges4630; /* +0x4630: its path at +0x46d0 */
    u8 unknown4ae0[0x480];
    Float4A unknown4f60; /* +0x4f60: the up of the hit FUN_0077b4f0 makes of a point */
    u8 unknown4f70[0x10];
    Part00799560 part4f80; /* +0x4f80 */
    Float4A unknown5060;   /* +0x5060: a copy of the point FUN_00799350 sets */
    u8 unknown5070[0x70];
    TrackerA00777cb0 trackerA;  /* +0x50e0 */
    Part0079af40 part5120;      /* +0x5120: walked by Object016ad930's slot 6 */
    TrackerB0079c700 trackerB1; /* +0x5180 */
    TrackerB0079c700 trackerB2; /* +0x51e0 */
    u8 unknown5240[0x53c0 - 0x5240];
    Object01367690 walker53c0; /* +0x53c0: walked by Object016ad548's slot 17 (FUN_00790260) */
    u8 unknown56a0[0x20];
    Float4A
        unknown56c0; /* +0x56c0: the point FUN_0077c1b0 puts the body by (0x77c295 to 0x77c2ab) */
    u8 unknown56d0[0x30];
    /* +0x5700: a direction, four floats read whole without the vector's
     * alignment (`vmovdqu` at 0x77c001, FUN_0077bec0) */
    Float4 unknown5700;
    u8 unknown5710[0x5758 - 0x5710];
    /* +0x5758, +0x5760: counted references Object016adb88's slot 6 takes
     * over into its own at +0x100 and +0x108 (0x79ff03, 0x79ffc3): a node,
     * by its rotation at +0x140, and an object */
    Ref00503fb0<Object016b85e0> held5758;
    Ref00503fb0<Object016b9108> held5760;
    u8 unknown5768[0x57d4 - 0x5768];
    int unknown57d4; /* +0x57d4: its bit 0 has FUN_0076d6d0 turn a direction it does not use */
    u8 unknown57d8[0x58fc - 0x57d8];
    int unknown58fc; /* +0x58fc: cleared by Object016acbe8's slot 15 (FUN_0076cd70) */
    u8 unknown5900[0x198];
    int unknown5a98; /* +0x5a98: zero and the pair below is not taken (FUN_007633f0, 0x763603) */
    u8 unknown5a9c[0x1c];
    /* +0x5ab8, +0x5ac0: the pair of nodes FUN_007251f0 sets (tlg_game_object016ac7c8.h); FUN_007633f0
     * holds the first and hangs on the second (0x763633, 0x763827) */
    AtomicRef0045c470<Object016b85e0> unknown5ab8;
    AtomicRef0045c470<Object016b85e0> unknown5ac0;
    u8 unknown5ac8[0x12a];
    u8 flags5bf2; /* +0x5bf2: bit 0x10 makes FUN_00773aa0 ask the object at +0x5c70 */
    u8 unknown5bf3[0x25];
    /* +0x5c18: the groups Object016accb0's int at +0x10c picks among
     * (FUN_00773aa0, FUN_00773e40), their count at +0x5c20 */
    Group00773aa0 **groups5c18;
    unsigned groupCount5c20;
    u8 unknown5c24[0x4c];
    Object0136b4f0 unknown5c70; /* +0x5c70: read by FUN_0136b4f0 */
    u8 unknown5df0[0x68];
    /* +0x5e58 to +0x5ea8: set from Object016accb0's fields by its slot 17
     * (FUN_00773aa0) */
    int first5e58; /* +0x5e58: whether the member picked is the group's first */
    int last5e5c;  /* +0x5e5c: whether it is the group's last */
    int unknown5e60;
    float unknown5e64;
    float unknown5e68;
    float unknown5e6c;
    u8 unknown5e70[0x14];
    Name name5e84;
    Name name5e88;
    u8 unknown5e8c[0x4];
    /* +0x5e90: the member picked, a counted reference another thread may
     * replace */
    AtomicRef0045c470<Object016b9108> member5e90;
    u8 unknown5e98[0x8];
    int unknown5ea0; /* +0x5ea0: 1, or whether a side of +0x5c70 is active when bit 0x10 of +0x5bf2 is set */
    int unknown5ea4; /* +0x5ea4: FUN_0136b4f0's flags of +0x5c70 */
    float unknown5ea8;
    u8 unknown5eac[0x5f50 - 0x5eac];
    Part007595d0 part5f50; /* +0x5f50: handed to FUN_007595d0 by Object016ad9f8's slot 17 */
    /* +0x5fe0: counted items, each with a Name at +0x14; +0x5ff8 the one
     * picked, -1 for none (Object016ad9f8's slot 17, FUN_0079d640) */
    Array05943280<AtomicRef0045c470<Item0079d640>> items5fe0;
    int current5ff8;
    u8 unknown5ffc[0x4];
    Placement6000 placement6000; /* +0x6000: read by Object016ad9f8's slot 9 (FUN_0079ce90) */
    u8 unknown6070[0x210];
    int unknown6280; /* +0x6280: zero and the model below is not taken (FUN_007633f0, 0x7635ad) */
    u8 unknown6284[0x1c];
    AtomicRef0045c470<Object016b85e0>
        held62a0; /* +0x62a0: the model a joint is looked for in (0x7635ba) */
    u8 unknown62a8[0x28];
    /* +0x62d0: the int at +0x3e0 of the component Object016ac990's slot 17
     * finds (FUN_00765280) */
    int unknown62d0;
    u8 unknown62d4[0xc];
    /* +0x62e0, +0x62e8: counted references another thread may replace,
     * set from Object016ac990's at +0x110 and +0x118 by its slot 17 */
    AtomicRef0045c470<Object016b85e0> unknown62e0;
    AtomicRef0045c470<Object016b85e0> unknown62e8;
    u8 unknown62f0[0x14];
    Name name6304; /* +0x6304: emptied by FUN_0076c070 */
    u8 unknown6308[0xadd0 - 0x6308];
    /* +0xadd0, +0xadd8: two debug geometries, those of Object016ac7c8 (tlg_game_object016ac7c8.h); the
     * second is taken in FUN_00797d40 (0x798add) */
    Object016a76f8 *unknownadd0[2];
};

/* derived names: the object at +0x58 of a pose: points at +0xe0 (FUN_00761f10)
 * and +0x110 (Object016accb0's slot 19), four-byte aligned (`vmovups`); the
 * rest is not traced */
struct Held00773d80 { /* derived name */
    u8 unknown0[0x58];
    float
        level; /* +0x58: what FUN_00b09040 eases toward where no marker names another (derived name) */
    u8 unknown5c[0x14];
    float unknown70; /* +0x70: what Object016ad9f8's slot 9 eases its value to (0x79cfb8) */
    u8 unknown74[0x1c];
    int unknown90; /* +0x90: the flags an edge is walked with (0x793eae) */
    int unknown94; /* +0x94: the other flags (0x793eb4) */
    u8 unknown98[0x34];
    float convergeTime; /* +0xcc: stands for DynamicsAerial's own unless below zero (0x76267d) */
    u8 unknownd0[0x10];
    Float4 unknowne0; /* +0xe0: stands for DynamicsAerial's FallMaxVelocityOs (0x762646) */
    u8 unknownf0[0x20];
    Float4 unknown110; /* +0x110 */
    int unknown120;    /* +0x120: picks the body's second tracker when it is 1 (FUN_0079c700) */
    u8 unknown124[0x18];
    int unknown13c; /* +0x13c: tested by Object016ad480's slot 6 (FUN_00785d40) */
    /* +0x140, +0x144: the two scales Object016ad9f8's slot 6 takes when its
     * own is below zero (FUN_0079cbe0) */
    float unknown140;
    float unknown144;
    u8 unknown148[0x4];
    int unknown14c; /* +0x14c: its bit 0 tested by Object016ad548's slot 9 (0x78f456) */
    /* +0x150 to +0x15c: what Object016ac990 takes over (FUN_007633f0, 0x763409 to 0x763593): its two
     * names, its int at +0x104 and bit 1 for the one at +0x108 */
    Name name150;
    Name name154;
    int unknown158;
    int unknown15c;
    u8 unknown160[0x18];
    int unknown178; /* +0x178: whether the wind pushes the bodies (0x728549) */
    u8 unknown17c[0x4];
    /* +0x180, +0x188: where the impulse's easing starts, going in and out (0x76d978 to 0x76d98b);
     * the names are the fields' that "AnimationAssociationData" registers there */
    float EaseImpulseStart;
    float EaseImpulseTime;
    float EaseImpulseOutStart;
};

/* the character's step; its class is made of what this header declares, so it can only be named here
 * (tlg_game_object016ac7c8.h) */
class Object016ac7c8;
struct CharacterAnimationExt; /* tlg_game_characteranimationext.h */
struct Start00774760;         /* derived name */
void FUN_007755e0(Start00774760 *self, Object016ac7c8 *character, float elapsed); /* derived name */
void FUN_0072bd40(Object016ac7c8 *self, CustomAnimationClip *clip);               /* derived name */

/* derived name: the list of parameters the association names, in the group named as the clip, else in
 * the character's own list (leaf_0072d250.cpp) */
Object016b9108 *FUN_0072d250(Object016ac7c8 *self, const CustomAnimationClip *clip,
                             const PhysicsAssociationData *association);

/* derived names: a character's step as FUN_007755e0 sets it up (its last store is at +0x120): the
 * first part of what the dynamics' slots are handed. The animation at +0x38, the object at +0x58
 * (Object016accb0's slot 19), a rotation and a point at +0x80 and +0x90 (Object016accb0's slot 7), the
 * rotation and the point the character stands at at +0xd0 and +0xe0 (slot 7 of the class at 0x16ac8c8,
 * FUN_00761f10, reads them as slot 14 does); the rest is not traced. It ends at +0x128: the record
 * below has its first member there, made behind the call (0x72095f). The dynamics' slots 6 and 9 are
 * handed this part alone (FUN_00719c40, 0x71bded and 0x71be00): the record once typed apart as slot
 * 6's argument is this one and keeps that name, which eleven rows carry; the object at +0x58 was
 * typed twice too (slot 6's int at +0x13c and scales at +0x140, slot 19's members below +0x124) */
struct Start00774760 { /* derived name */

    Start00774760(Object016ac7c8 *character, float elapsed)
    {
        FUN_007755e0(this, character, elapsed);
    }

    u8 unknown0[0x4];
    float unknown4; /* +0x4: a step, scaled by the object's +0xe8 (FUN_00774c00) */
    float length;   /* +0x8: the length slot 6 starts the object with (FUN_00774760) */
    u8 unknownc[0x4];
    Object016b85e0
        *node10; /* +0x10: put back under the world, and at the start's place (FUN_00763d70) */
    u8 unknown18[0x8];
    Skeleton0148a5e0 skeleton; /* +0x20 */
    /* +0x28: the node whose children the named bodies are looked for among (0x728875) */
    Object016b85e0 *node28;
    Object016b85e0
        *node30; /* +0x30: its part of D_5946a58's type read by Object016ad868's slot 17 */
    /* +0x38: the character's, whose markers at +0x4dc0 are searched (FUN_0072c040, 0x72c0a5) */
    CharacterAnimationExt *animation; /* derived name */
    u8 unknown40[0x8];
    /* +0x48: the joints' transforms, 0x40 bytes each, by joint index
     * (FUN_0077b4f0, FUN_007a01e0) */
    const Entry00c14000 *transforms;
    /* +0x50: the clip, handed to FUN_0072bd40 by FUN_00719c40 (0x71bdb2): its array at +0xd8 is the
     * registered one of PhysicsAssociationData, its name at +0x28 AnimationClip's */
    CustomAnimationClip *unknown50;
    Held00773d80 *unknown58; /* +0x58 */
    Float4A rotation60;      /* +0x60: turns the object's +0xb0 (FUN_0077b4f0) */
    /* +0x70: a direction (FUN_0076d6d0, 0x76d77f, 0x76e021); its y's sign chooses the side of the
     * edge and its size goes into the record (FUN_0078ef00, 0x78f20f) */
    Float4A unknown70;
    Float4A rotation80; /* +0x80 */
    Float4A point90;    /* +0x90 */
    u8 unknowna0[0x30];
    Quaternion rotationd0; /* +0xd0 */
    Float4A pointe0;       /* +0xe0 */
    Float4A acceleration;  /* +0xf0: the fall's, its y read by FUN_00761f10 (0x7626ac) */
    Float4A fallStep;      /* +0x100: added to the fall velocity by FUN_00761f10 (0x762793) */
    u8 unknown110[0x18];
};

/* Slot 7 is handed the first part alone (Start00774760): FUN_00719c40 hands it the record
 * FUN_007755e0 made by itself (0x71bf37 to 0x71bf87), FUN_007204d0 its own whole one, and none of
 * the slot's six rowed bodies reads behind the record's end at +0x128 (the largest offset off the
 * argument is +0xec, 0x7a051b; FUN_00774820 and FUN_00778080 do not read it). */
/* derived names: the argument of slots 13 to 19 and 21 (0x723f1c, 0x723f2b, 0x723f42, 0x723f51 and
 * 0x723f9b hand the one address to slots 18, 16, 17, 19 and 21): the record FUN_007204d0 makes at
 * [rsp+0x510], 0x230 bytes, whole, and hands to slots 15, 13 and 14 (0x7231b2, 0x7231be, 0x7231d2):
 * behind FUN_007755e0's part two arrays of messages (0x72095f to 0x7209ce, each with its lock at
 * +0x14), then what the character holds, assigned in the members' order (0x7209e4 to 0x720aa3): each
 * vector goes over in one 16-byte move, the position too, of which the dynamics take x, y and z.
 * INFERRED: that the assignments stand in the constructor, from that order. The constructor reads
 * the character: tlg_game_step007755e0.h has it */
struct Pose0077bac0 : Start00774760 { /* derived name */
    Pose0077bac0(Object016ac7c8 *character, float elapsed);

    /* +0x128: the messages for the object at +0xb38 of the character (0x721060) */
    Array01343a80<Ref00503fb0<Object016a7620>> messages128;
    /* +0x140: those of one kind for the rigid body at +0xe80 (0x720fc0) */
    Array01343a80<Ref00503fb0<Object016a7620>> messages140;
    int unknown158;      /* +0x158: the int at +0x44 of the queue at +0xb40 (0x720af1) */
    Quaternion rotation; /* +0x160 */
    Float4A position;    /* +0x170 */
    /* +0x180, +0x190: the place stood on and the body there, as the step's detectors and hits leave
     * them (0x7230fc to 0x723119: four floats, then the body); no body to begin with. The place is
     * read whole by an aligned load at 0x767755 */
    Float4A standing;     /* derived name */
    RigidBodyExt *ground; /* derived name */
    u8 unknown198[0x8];
    Result013685a0 result1a0; /* +0x1a0 */
    Float4A posDelta;         /* +0x210 */
    Quaternion rotDelta;      /* +0x220 */
};

static_assert(sizeof(Pose0077bac0) == 0x230 && offsetof(Pose0077bac0, node30) == 0x30 &&
                  offsetof(Pose0077bac0, unknown58) == 0x58 &&
                  offsetof(Pose0077bac0, standing) == 0x180 &&
                  offsetof(Pose0077bac0, rotation) == 0x160 &&
                  offsetof(Pose0077bac0, position) == 0x170,
              "Pose0077bac0");

/* derived names: what the dynamics leave the character about its way, at +0x70 of the class below; the
 * character holds it at +0x560 (Object016ac7c8): its array at +0xb0 is what the step appends to at
 * +0x610 (0x724042), its int and point at +0xc8 and +0xd0 what slot 21 is handed (0x723f82, 0x723f89),
 * its reference at +0x100 the detectors' owner at +0x660. +0x0 is the part of a landing's height made
 * in one step, the first two at +0x4 the heights it is used between (0x7232b6 to 0x7232f7). Handed to
 * FUN_0136b6f0 by slot 6 (func_00775420.cpp), which resets every field
 * named here; a point at +0xd0 set by Object016accb0's slot 19
 * (FUN_00773d80); the meaning of the fields is not traced */
struct Object0136b6f0 { /* derived name */
    float unknown0;     /* +0x0: 1.0 from the reset */
    /* +0x4: zero from the reset (two overlapping 32-byte stores that go on
     * through the first members of the hit); 0.01 and 0.4 in the first two
     * from FUN_00778370 */
    float unknown4[2];
    int unknownc; /* +0xc: whether the character follows what it is on (0x71e0f2 to 0x71e15a) */
    Result013685a0 hit; /* +0x10: what the body is on (FUN_0077b4f0) */
    int unknown80;      /* +0x80: 0 from the reset */
    u8 unknown84[0xc];
    Float4A unknown90; /* +0x90: VECTOR_W from the reset */
    Float4A unknowna0; /* +0xa0: VECTOR_W from the reset */
    /* +0xb0: the requests slot 20 queues (FUN_00774950); emptied, its
     * block released, by the reset */
    RequestList0136a480 arrayb0;
    int unknownc8; /* +0xc8: cleared by Object016ad480's slot 6 (FUN_00785d40) and the reset */
    u8 unknowncc[0x4];
    Float4A unknownd0; /* +0xd0: VECTOR_W from the reset */
    float unknowne0;   /* +0xe0: 0 from the reset; an angle FUN_00774c00 sets and lowers */
    u8 unknowne4[0xc];
    Float4A unknownf0; /* +0xf0: VECTOR_W from the reset */
    /* +0x100: emptied by compare-and-swap by the reset */
    AtomicRef0045c470<Object016b9108> ref100;
};

static_assert(sizeof(Object0136b6f0) == 0x110 && offsetof(Object0136b6f0, arrayb0) == 0xb0 &&
                  offsetof(Object0136b6f0, ref100) == 0x100,
              "Object0136b6f0");

/* derived names: the block at +0x24 of Object00774560, 0x40 bytes the
 * constructor clears whole before anything else (0x77438c, 0x774391: a
 * value-initialised member, the names' zeros after it) and slot 6 clears
 * whole again (FUN_00774760), with the ints the overrides set after it */
struct Block00774760 { /* derived name */
    /* +0x24: whether FUN_00774c00 found its member last time */
    int unknown0;
    int unknown4;              /* +0x28 */
    int unknown8;              /* +0x2c */
    int unknownc;              /* +0x30 */
    int LandUpperVelocityTest; /* +0x34: "AvailableFeatures_LandUpperVelocityTest" */
    int unknown14;             /* +0x38 */
    /* +0x3c, +0x40: both set by Object016ad548's slot 14 (FUN_00790150) to
     * whether the pose's group holds a member of this object's name; +0x3c
     * by Object016ad6d8's (FUN_007950a0) to the body's int at +0x1b0c */
    int unknown18;
    int unknown1c;
    /* +0x44: 1 when slot 20 queued a request (FUN_00774950; FUN_00762d20
     * sets and clears it) */
    int requested;
    int unknown24; /* +0x48 */
    int unknown28; /* +0x4c */
    int unknown2c; /* +0x50 */
    int unknown30; /* +0x54 */
    int unknown34; /* +0x58 */
    int unknown38; /* +0x5c: the fall's points move with a joint (0x71f9a0) */
    int unknown3c; /* +0x60 */
};

/* derived names: the class whose vtable is at 0x16acd78
 * (config/vtables.derived.base.txt, stored by FUN_00774370 and its two
 * destructors), derived from Object016b9108: its slots 2 to 4 are the
 * base's, slots 5 to 22 its own (declared; their bodies are not written).
 * The classes of leaf_00761150.cpp, leaf_00765600.cpp and the others that
 * include this header derive from it: their destructors tail-call its
 * complete destructor (FUN_00774560, leaf_00774560.cpp), the key function.
 * Its own fields from +0x24 are traced only where that destructor releases
 * them (the Names at +0xe4, +0xe0). */
class Object00774560 : public Object016b9108 /* derived name */
{
  public:
    Object00774560(
        const Name &
            name); /* 0x774370, its row named after it (D15): the derived classes' creators call it (FUN_00763020) */
    virtual ~Object00774560();
    virtual void slot5(); /* derived name; FUN_001af750, not traced */
    /* FUN_00774760 (func_00775420.cpp): the object made ready to start again from what rsi
     * carries (every body of the slot reads it: the float at +0x8 here) */
    virtual void slot6(const Start00774760 *start); /* derived name */

    /* derived name: the transition's clock moved on by the step's time, ahead of slot 7 (in line in
     * FUN_00719c40, 0x71bec5 to 0x71bf7e, the stores in this order: its one site among the seven
     * callers of FUN_007755e0; the base holds the body out of line nowhere, so it is defined here,
     * in the class; a member because it writes the class's private members at +0x88, +0x94, +0xf4
     * and +0xf8): whether the transition is entered now, the time, the fraction's old value kept,
     * the fraction (the time over the length slot 6 took, kept between zero and one: `vminss`, then
     * `vcmpltss` and `vandnps`; one where the length is zero), whether it still ran before this
     * step and whether it ended in it, then the count of steps. The constant at 0x14d6e38 (both
     * operands, 0x71bee7 and 0x71bf1a) is 1.0, read from the base (00 00 80 3f) */
    void advance(const Start00774760 *start) /* derived name */
    {
        IsTransitEnter = ElapsedTime == 0.0f;
        ElapsedTime += start->unknown4;
        unknown88 = unknown84;
        unknown84 = unknown80 != 0.0f ? clampBetween(ElapsedTime / unknown80, 0.0f, 1.0f) : 1.0f;
        IsTransitioning = unknown88 < 1.0f;
        unknown94 = IsTransitioning && unknown84 == 1.0f;
        unknownf4 = unknownf8 == 0;
        ++unknownf8;
    }

    virtual void slot7(Start00774760 *pose); /* derived name; FUN_00774820 (func_00775420.cpp) */
    /* FUN_00774890 (leaf_00774890.cpp), empty; handed the step's record by FUN_00719c40 (0x71c47d to
     * 0x71c48b) */
    virtual void slot8(Start00774760 *pose);        /* derived name */
    virtual void slot9(const Start00774760 *start); /* derived name; FUN_007748a0, not traced */
    virtual void slot10(Pose0077bac0 *pose);        /* derived name; FUN_007748b0, not traced */
    virtual void slot11(Pose0077bac0 *pose);        /* derived name; FUN_007748c0, not traced */
    virtual void slot12(Pose0077bac0 *pose);        /* derived name; FUN_007748d0, not traced */
    virtual void slot13(Pose0077bac0 *pose);        /* derived name; FUN_007748e0, not traced */
    /* FUN_007748f0, empty; the derived classes' FUN_0077bac0 and
     * FUN_0077c5a0 turn the body at +0x68 by the pose and move it */
    virtual void slot14(Pose0077bac0 *pose); /* derived name */
    virtual void slot15(Pose0077bac0 *pose); /* derived name; FUN_00774900, not traced */
    virtual void slot16(Pose0077bac0 *pose); /* derived name; FUN_00774910, not traced */
    virtual void slot17(Pose0077bac0 *pose); /* derived name; FUN_00774920, not traced */
    virtual void slot18(Pose0077bac0 *pose); /* derived name; FUN_00774930, not traced */
    virtual void slot19(Pose0077bac0 *pose); /* derived name; FUN_00774940, empty */
    /* FUN_00774950 (func_00775420.cpp): a request of a rotation, the
     * node's point at +0x120 moved by `point`, an offset and two ints
     * (slot 21 passes 1 and its own) queued at +0xb0 of the object at +0x70
     * for the mover of the body's node's parent, the offset added up in the
     * body at +0x2390; 1 when queued */
    virtual int slot20(const Float4A &rotation, const Float4A &point, const Float4A &offset,
                       int unknown, int flag); /* derived name */
    /* FUN_00774b50 (func_00775420.cpp): slot 20 with this file's VECTOR_W
     * and an offset up by the source's lift (+0x94, when below zero, and
     * +0x104) times the body's scale at +0xd0, slot 20's answer returned
     * (rax kept over the stack check) */
    virtual int slot21(const Pose0077bac0 *pose, const Float4A &point, int flag); /* derived name */
    /* FUN_000058a0 returns 1; tested `test eax, eax` before slot 14's work
     * (FUN_00777b10) */
    virtual int slot22(); /* derived name */

  protected:
    /* the rotation at +0xc0 turned toward the unit rotation by the fraction
     * at +0x84, handed back by value. Its body stands in the class: 0x136b280
     * is among the inline functions behind 0x1331000, reads the constants of
     * the unit of its first caller (FUN_00761f10; VECTOR_W at 0x5817490 is
     * func_00762e20.cpp's), and has no `mov rax` for the value it hands back,
     * which the link drops only from a function local to the module. Nineteen
     * callers, FUN_00761f10 to FUN_007a01e0, call it. The value is written
     * through the subscript, as FUN_013439c0 writes the product: one store at
     * a float's alignment behind the blend's three ways out (0x136b4d1) */
    Float4A FUN_0136b280() const /* derived name */
    {
        const Float4A left = slerp(unknownc0, unitRotation(), unknown84);
        Float4A result;
        result[0] = left[0];
        result[1] = left[1];
        result[2] = left[2];
        result[3] = left[3];
        return result;
    }

    /* FUN_00774c00, called by three derived classes' slots (0x779e30,
     * 0x78ef00, 0x791820): while the pose's group holds a member of the name
     * at +0xe4, the angle at +0xe0 of the object at +0x70 is set once (the
     * rotation between this file's VECTOR_Y and VECTOR_Y turned back by the
     * pose's rotation after the body's) and then lowered by the pose's step
     * times +0xe8, not below zero; +0x24 says whether it was set */
    void trackMember(const Start00774760 *pose); /* derived name */

    /* the body at +0x68 turned by the pose's rotation (the body read once
     * for the product and its store) and moved by the pose's position (the
     * body read again): the whole of Object016ad2f0's slot 14
     * (FUN_0077bac0) and the start of Object016ace40's (FUN_00777b10, whose
     * second product reuses this one's slot: the temporary of an inlined
     * call ends with it) */
    void follow(const Pose0077bac0 *pose) /* derived name */
    {
        unknown68->turn(pose->rotation.xyzw);
        unknown68->move(pose->position);
    }

    /* the body at +0x68 put back to its point and rotation at +0x13c0 and
     * +0x13e0, then, unless its int at +0x1330 is set, turned and moved by
     * the pose (FUN_0079d4a0, FUN_007950a0, FUN_007a0710; the body read
     * again for each statement: `mov rax, [rbx+0x68]` before each copy) */
    void followFromHome(const Pose0077bac0 *pose) /* derived name */
    {
        goHome();
        if (!unknown68->unknown1330)
            follow(pose);
    }

    /* the body at +0x68 put back to its point and rotation at +0x13c0 and
     * +0x13e0 (also the start of FUN_00762b30) */
    void goHome() /* derived name */
    {
        unknown68->position = unknown68->unknown13c0;
        unknown68->rotation.xyzw = unknown68->unknown13e0;
    }

  public:
    /* +0x24: the character's step reads three of its ints from outside the class, of the dynamics in
     * force (0x721fc4, 0x7222fc and 0x72251a in FUN_007204d0) */
    Block00774760 unknown24;

  protected:
    u8 unknown64[0x4];
    Body0077bac0 *unknown68;   /* +0x68 */
    Object0136b6f0 *unknown70; /* +0x70 */
    float ElapsedTime;         /* +0x78: "ElapsedTime"; zero from the constructor */
    /* +0x7c: zero from this constructor, and again in the body of FUN_00763020's
     * (`mov dword [r15+0x7c], 0` last); 0.2 in FUN_00794290's (`mov dword
     * [rbx+0x7c], 0x3e4ccccd`): a float; not traced */
    float unknown7c;

    /* +0x80 to +0x94: zero from the constructor; slot 6 sets the length
     * (FUN_00774760) and Object016ad9f8's reads it back (FUN_0079cbe0) */
    float unknown80;
    float unknown84; /* +0x84: a fraction (FUN_0136b280, FUN_0077b4f0) */

  private:
    float unknown88;

  protected:
    int IsTransitEnter;  /* +0x8c: "IsTransitEnter" */
    int IsTransitioning; /* +0x90: "IsTransitioning" */

  private:
    int unknown94;
    u8 unknown98[0x8];
    /* +0xa0 to +0xdc: four points or rotations, each this file's VECTOR_W
     * from the constructor (copied as plain floats, then lane by lane) */
    Float4 unknowna0;

  protected:
    Float4A unknownb0; /* +0xb0: a rotation, one aligned store (0x77b72c) */

    /* +0xc0: a rotation, one aligned store (0x79a3e8); set by the slot 6 of
     * Object016acfd0 and of Object016ad3b8 (FUN_00778370, FUN_0077bec0) */
    Float4A unknownc0;

    Float4 unknownd0; /* +0xd0: written by Object016ad548's slot 9 (0x78f9bf to 0x78f9dd) */

    Name namee0; /* +0xe0: released by the destructor (`mov eax, [rbx+0xe0]; shl 5`) */

  private:
    Name namee4;     /* +0xe4: released by the destructor (`mov eax, [rbx+0xe4]; shl 5`) */
    float unknowne8; /* +0xe8: 90.0 from the constructor */
    float unknownec; /* +0xec: 1.0 from the constructor */

  protected:
    /* +0xf0: 0.25 from Object016accb0's constructor (FUN_0076e4a0), 0.3
     * from Object016ad9f8's (FUN_0079c900); not traced */
    float unknownf0;

  private:
    /* +0xf4, +0xf8: 0 and 0.0 from the constructor, 1 and 0.0 from slot 6
     * (FUN_00774760); the derived
     * classes' own fields start after them, at +0xfc */
    /* +0xf8 is an int: the steps counted since slot 6 started the object (`inc eax`, 0x71bf73), and
     * +0xf4 is set while that count is still zero (0x71bf68 to 0x71bf7e) */
    int unknownf4;
    int unknownf8;
};

static_assert(sizeof(Values00799560) == 0x3c && __builtin_offsetof(Part00799560, tracker) == 0x60 &&
                  __builtin_offsetof(Part00799560, direction) == 0xd0 &&
                  __builtin_offsetof(Body0077bac0, unknown5060) == 0x5060,
              "Part00799560");
static_assert(__builtin_offsetof(Body0077bac0, unknown20e0) == 0x20e0 &&
                  __builtin_offsetof(Body0077bac0, offset2130) == 0x2130 &&
                  __builtin_offsetof(Body0077bac0, total22c8) == 0x22c8 &&
                  __builtin_offsetof(Body0077bac0, unknown2390) == 0x2390,
              "Body0077bac0");

#endif
