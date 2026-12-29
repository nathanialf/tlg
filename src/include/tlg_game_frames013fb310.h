/* src/include/tlg_game_frames013fb310.h: the frame records of the eight
 * files whose resize FUN_013fb310 is (game region; docs/TARGETS.md). Every
 * name here is derived. */
#ifndef TLG_GAME_FRAMES013FB310_H
#define TLG_GAME_FRAMES013FB310_H

#include "tlg_game_array.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_fade013d2490.h"
#include "tlg_game_frame.h"
#include "tlg_game_joint013eb0a0.h"

/* derived names: 0x90 bytes, four frames and a float cleared after them, in
 * member order (FUN_013fb310 and its seven copies, one per file: the
 * elements built from the file's own VECTOR_W); the float is the distance
 * from the second frame's position to the third's (FUN_01459de0: `vmovss
 * [rax+rcx+0x80]` at 0x145a492) */
struct FrameEntry013fb310 { /* derived name */

    FrameEntry013fb310() : unknown80(0.0f) {}

    Frame016c1128 frames[4]; /* +0x0 */
    float unknown80;         /* +0x80 */
};

/* derived names: a frame as the track constructors make one to assign it
 * (FUN_013fac20, FUN_013fb0e0 and their twelve copies): the second vector
 * four floats copied whole from the unit's VECTOR_W, so the copy of it goes
 * through the frame (`vmovaps xmm0, [VECTOR_W]; vmovaps [rbp-0x40], xmm0`
 * before the zero is stored at +0x60, then read back for +0x70; cookbook
 * 16980). A lead for Frame016c1128's own second member. */
struct FrameValue013fac20 { /* derived name */

    FrameValue013fac20()
        : unknown0(_mm_setzero_ps()), unknown10(reinterpret_cast<const Float4Data &>(VECTOR_W))
    {
    }

    Vec4 unknown0;        /* +0x0 */
    Float4Data unknown10; /* +0x10 */
};

/* derived names: an array of frames with its lock, made four frames long by
 * its constructor (FUN_013fa8d0 and its six copies, one per file: the
 * array's and the lock's constructors, then the resize to 4 with the frames
 * built from the file's own VECTOR_W) */
struct FrameSet013fa8d0 {                /* derived name */
    Array01343a80<Frame016c1128> frames; /* +0x0 */
};

/* derived name: the frame set of func_00fda5c0.cpp, its two frames made
 * with that file's VECTOR_W by its constructor (FUN_013e72e0, out of line
 * there); the lists of the track classes' constructors (FUN_013ef390 and
 * nineteen more) are an array of it, sized by FUN_013e71b0 */
struct FrameSet00fda5c0 : FrameSet013fa8d0 { /* derived name */
    FrameSet00fda5c0();
};

/* derived name: a vector its constructor makes zero (the elements of the
 * first set of FrameRecord013ef6b0) */
struct ZeroVector013ef6b0 { /* derived name */

    ZeroVector013ef6b0() : v(_mm_setzero_ps()) {}

    /* the four lanes, as Vector4's floats(): written one by one by FUN_01114f30 (0x1115bbc to 0x1115bd1) */
    Float4A &floats() /* derived name */
    {
        return *reinterpret_cast<Float4A *>(this);
    }

    Vec4 v;
};

/* derived name: an element of FrameRecord013ef6b0's vectors: zero from its constructor
 * (FUN_013ef6b0's loop, 0x13ef7c0 to 0x13ef7d4, stores the zeros at 0x13ef7cc), copied lane by
 * lane (FUN_01282210's loop at 0x1284a30) */
struct ZeroPoint013ef6b0 { /* derived name */

    ZeroPoint013ef6b0() : v(Float4A::zero()) {}

    Float4A &floats() /* derived name */
    {
        return v;
    }

    Float4A v;
};

/* derived names: the 0x50-byte link of Object016d56b0's array at +0xa8 (and
 * Object016d5b90's, tlg_game_object0140dc00.h):
 * two frames and a vector its constructor makes zero (FUN_01078df0's loop
 * at 0x10793e0; slot 4 of the class pulls the current one, leaf_01401530.cpp) */
struct Link01078df0 {          /* derived name */
    Frame016c1128 first;       /* +0x0 */
    Frame016c1128 second;      /* +0x20 */
    ZeroVector013ef6b0 vector; /* +0x40 */
};

/* derived names: the 0x50-byte element of Part016d56e8's array at +0xa8 (and
 * Part016d5bc8's):
 * four vectors made zero and four floats copied lane by lane from the unit's
 * VECTOR_W (FUN_01078df0's loop at 0x1079800: two 64-bit loads, four 32-bit
 * stores) */
struct Spring01078df0 { /* derived name */

    /* the rotation first, then the four points cleared: the resize's loop
     * stores VECTOR_W's four lanes ahead of the 64 zero bytes in all three
     * files that hold it in line (0x1079821 to 0x107983f, 0x10dac71 to
     * 0x10dac8f, 0x10f3731 to 0x10f374f), read as two 64-bit halves
     * (0x1079807, 0x10dac57, 0x10f3717): a temporary's copy assigned */
    Spring01078df0()
    {
        unknown40 = Float4A(VECTOR_W);
        unknown0 = _mm_setzero_ps();
        unknown10 = _mm_setzero_ps();
        unknown20 = _mm_setzero_ps();
        unknown30 = _mm_setzero_ps();
    }

    Vec4 unknown0;     /* +0x0 */
    Vec4 unknown10;    /* +0x10 */
    Vec4 unknown20;    /* +0x20 */
    Vec4 unknown30;    /* +0x30 */
    Float4A unknown40; /* +0x40 */
};

/* derived names: 0x70 bytes, a frame, an array of vectors and an array of
 * frames, each made two long by the constructor of each file's copy, then
 * two vectors made zero (FUN_013ef6b0, FUN_013f3d10 and FUN_01485320, one
 * per file: the frames built from the file's own VECTOR_W; FUN_01016390
 * makes two at +0x7b0 and +0x820). The frames are an array of the record's
 * own, not a FrameSet013fa8d0: through the set's member the second array's
 * address is folded into its store, where the base keeps it in r14 from
 * before the first array's loop. */
struct FrameRecord013ef6b0 {                  /* derived name */
    Frame016c1128 frame;                      /* +0x0 */
    Array01343a80<ZeroPoint013ef6b0> vectors; /* +0x20 */
    Array01343a80<Frame016c1128> frames;      /* +0x38 */
    ZeroVector013ef6b0 unknown50;             /* +0x50 */
    ZeroVector013ef6b0 unknown60;             /* +0x60 */
};

/* derived names: an array of vectors, one per frame (FUN_01404660 and its
 * copies: a pose's vector at +0x20 copied into one) */
struct VectorSet01404660 { /* derived name */
    /* two zero vectors, the capacity made 2 exactly (FUN_013fcc20, out of
     * line: the outer arrays' resize calls it for each set, FUN_0108d540;
     * leaf_013fcc20.cpp) */
    VectorSet01404660();

    Array01343a80<Vector4> vectors; /* +0x0 */
};

/* derived names: an object holding a frame set per pose of a model: the
 * model at +0x8, each set's pose index (an array at +0x10), the sets (an
 * array at +0x28) and their count at +0x98 (FUN_013fccf0 and its copies,
 * one per file: an unsigned counter passed to at(int), each element's
 * index sign-extended in the loop) and an int at +0x9c that the slot 3
 * functions store (FUN_013e7a30, FUN_013e7a50); the classes built on it
 * add their own fields from +0xa0 */
struct FramePoser013fccf0 { /* derived name */
    u8 unknown0[0x8];
    FadeModel013d4610 *model;             /* +0x8 */
    Array05943280<int> indices;           /* +0x10 */
    Array05943280<FrameSet013fa8d0> sets; /* +0x28 */
    u8 unknown40[0x58];
    unsigned count; /* +0x98 */
    int unknown9c;  /* +0x9c */
};

/* derived name: a poser with a vector set per pose at +0xa0 (FUN_01404660
 * and its copies) */
struct VectorPoser01404660 : FramePoser013fccf0 { /* derived name */
    Array05943280<VectorSet01404660> vectorSets;  /* +0xa0 */
};

/* derived name: every frame set of the poser made `count` frames long, with
 * func_0108cf60.cpp's VECTOR_W (FUN_013e5560's body in that file; the tail
 * call of FUN_01404cc0) */
void FUN_013fae50(FramePoser013fccf0 *self, int count); /* derived name */

/* derived name: the same with func_00fda5c0.cpp's VECTOR_W (its definition
 * there); the slot 3 functions of the classes built on the poser end with it
 * (FUN_013e5550, FUN_013e7a30, FUN_013e7a50) */
void FUN_013e5560(FramePoser013fccf0 *self, int count); /* derived name */

/* derived name: the direction from a point to another made unit length, its
 * w the second point's (the estimate's Newton step, cookbook 3380); the
 * slot 6 functions of the track classes (FUN_014622f0 and its seven copies) */
inline Float4 direction(const Float4 &from, const Float4A &to)
{
    const float x = to.x - from.x;
    const float y = to.y - from.y;
    const float z = to.z - from.z;
    const float scale = 1.0f / sqrtf(x * x + y * y + z * z);
    return Float4(scale * x, scale * y, scale * z, to.w);
}

/* derived name: a frame set from another, its two vectors one by one */
inline void setFrame(Frame016c1128 &frame, const Frame016c1128 &from)
{
    frame.unknown0 = from.unknown0;
    frame.unknown10 = from.unknown10;
}

/* derived name: the same from a position and a rotation just made */
inline void setFrame(Frame016c1128 &frame, const JointFrame013eb0a0 &from)
{
    frame.unknown0 = from.position;
    frame.unknown10.xyzw = from.rotation;
}

/* derived name: the frame between two at a fraction, the rotation turned to
 * w not negative, written into the frame given: a parameter, not a result
 * (its position stored at 0xf86210 and `from`'s read again before the second
 * store at 0xf86218: the two may be one object, which a returned value's
 * may not). The frame given is a position and a rotation left unset: its
 * callers do not write it before the call (0x1431aa2 to 0x1431ada, 0x140482d
 * to 0x140488e), as the joint's frame leaves them. */
void FUN_00f861d0(JointFrame013eb0a0 &frame, const Frame016c1128 &from, const Frame016c1128 &to,
                  float fraction); /* derived name */

/* derived name: the turn between two directions (derived from the object at
 * the second argument and the third), into out; its body is
 * leaf_01401f60.cpp */
void FUN_01401f60(void *out, const void *from, const Float4 &to); /* derived name */

/* derived names: FUN_01401a00 and its copies scale that turn by a weight
 * through FUN_013f33a0 (leaf_013f33a0.cpp), the turn of FUN_013f3670 (no
 * row) through its out-of-line caller, untyped
 * (its out stored by `vmovups` at 0x13f37e9, its rotation read by `vmovups`
 * at 0x13f3690, both given 16-byte aligned locals by the callers) */
void FUN_013f33a0(void *result, const void *value, float scale); /* derived name */

/* derived name: a rotation turned in place by another before it
 * (leaf_013cf1d0.cpp) */
Float4A *FUN_013cf1d0(Float4A *self, const Float4A &turn); /* derived name */

#endif
