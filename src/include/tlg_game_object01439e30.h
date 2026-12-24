/* src/include/tlg_game_object01439e30.h: the two 0x150-byte members whose
 * destructors are 0x1439e30 and 0x1491e40, and the 0x500-byte members their
 * holders keep before them (game region; docs/TARGETS.md). Every name here
 * is derived. */
#ifndef TLG_GAME_OBJECT01439E30_H
#define TLG_GAME_OBJECT01439E30_H

#include "tlg_types.h"
#include "tlg_game_array.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_fade013e7030.h"
#include "tlg_game_fadetrack013e8390.h"
#include "tlg_game_object016d7eb0.h"
#include "tlg_game_object0134f620.h"
#include "tlg_game_object0139b6b0.h"
#include "tlg_game_frame.h"
#include "tlg_game_frames013fb310.h"
#include "tlg_game_vector.h"
#include "tlg_math.h"

struct FadeModel013d4610; /* tlg_game_fade013d2490.h */

/* derived names: 0x70 bytes, 16-byte aligned: three pairs of a vector set to
 * zero and one set to the including unit's VECTOR_W, then a pointer cleared, by the
 * default constructor (Element0140d5c0 of func_010ef520.cpp, over its
 * unit's VECTOR_W); the elements of Object016d5eb8's array at +0xc8, sized by
 * FUN_01439d50 (func_0114ccd0.cpp); not traced further. */
struct Element01439d50 { /* derived name */

    Element01439d50() : lengths() {}

    Frame016c1128 frame0;  /* +0x0 */
    Frame016c1128 frame20; /* +0x20 */
    Frame016c1128 frame40; /* +0x40 */
    float
        lengths[2]; /* +0x60: between the frames' positions, first to second and second to third */
};

/* derived names: the class whose vtable is at 0x16d5e90 (three slots; the
 * row of config/vtables.derived.base.txt names it), the part of
 * Object016d5eb8 that FUN_01439e30 destroys after storing this vtable
 * (0x01439e30 + 0x99): four arrays, at +0x10 and +0x80 of 4-byte values (the
 * constructor FUN_014397e0 sizes them 0x14 bytes for five, aligned 4), at
 * +0x28 of lists of pairs (List013e72e0: the constructor sizes it by
 * FUN_013e71b0) and at +0x40 of 32-byte pairs (0x1439a2c: `vmovaps
 * [rdx+rcx], xmm0; vmovaps [rdx+rcx+0x10], xmm1` over `shl rcx, 5`); the
 * fields of Object016d52c8 (tlg_game_object016d7a28.h).
 * No destructor of its own in the executable. The slots are not traced. */
class Object016d5e90 /* derived name */
{
  public:
    /* in line in FUN_014397e0 with five keys: Object016d52c8's constructor
     * (FUN_013ef390, tlg_game_object016d7a28.h) with the 4-byte arrays and
     * the frames reallocated through the owner their header names (`movzx
     * ecx, byte [rsi-0x10]; cmp ecx, 0xa`); each frame's first vector
     * cleared by a memset (the base's second induction variable for the
     * frames, `add rax, 0x20`, as Object016d7eb0's: cookbook 36020) */
    explicit Object016d5e90(unsigned count)
        : model(0),
          frame60(Float4A(0.0f, 0.0f, 0.0f, 0.0f), reinterpret_cast<const Float4A &>(VECTOR_W)),
          count(count)
    {
        values10.resize(count);
        sets28.resize(count);
        frames40.resize(count);
        values80.resize(count);
        for (u8 key = 0; key < count; ++key) {
            values10[key] = 0;
            values80[key] = 0;
            memset(&frames40[key].unknown0, 0, sizeof(Vec4));
            frames40[key].resetSecond();
        }
    }

    /* every key's frame set made `frames` long */
    void setFrames(int frames); /* derived name */

    virtual void slot0(); /* derived name; not traced */
    /* slot 1, FUN_0143c7b0 (leaf_0143c7b0.cpp): Object016d4d28's toLocal, the
     * same bytes */
    virtual void toLocal(int index); /* derived name */
    virtual void slot2();            /* derived name; not traced */

  protected:
    FadeModel013d4610 *model; /* +0x8: null from the constructor */
    Array01343a80<u32>
        values10; /* +0x10: 4-byte values, made one for each key (the count at +0x98) */
    Array01343a80<FrameSet00fda5c0> sets28; /* +0x28: one for each key (FUN_013e71b0) */
    Array01343a80<Frame016c1128> frames40;  /* +0x40: made one for each key */
    u8 unknown58[0x8];
    Frame016c1128 frame60;       /* +0x60 */
    Array01343a80<u32> values80; /* +0x80: 4-byte values, made one for each key */
    unsigned count;              /* +0x98: the number of keys */
};

/* FUN_013fae50's body (func_0108cf60.cpp) for this class: the sibling tracks'
 * constructors call theirs at this place (tlg_game_object016c1280.h). In line
 * at both of FUN_01142c80's tracks (0x1143360, 0x11434d0), and no copy of
 * it in the executable, where the five files whose slot 3 calls theirs keep
 * one: an inline definition in the header. */
inline void Object016d5e90::setFrames(int frames)
{
    for (unsigned i = 0; i < count; ++i)
        sets28.at(i).frames.resize(frames);
}

/* derived names: the class whose vtable is at 0x16d5eb8 (eight slots), over
 * Object016d5e90: 0x150 bytes (two of them 0x150 apart in the class whose
 * constructor is FUN_01142c80). Its destructor FUN_01439e30 is not virtual
 * (no slot holds it) and is called by the holders' destructors; it
 * releases the block of the array of ints at +0xf0 (FUN_014397e0 sizes it
 * 0x14 bytes for five and clears them) and the block at +0xc8 (an array
 * whose elements are not traced: its allocator's index at +0xd8). */
class Object016d5eb8 : public Object016d5e90 /* derived name */
{
  public:
    /* FUN_014397e0 (func_0114ccd0.cpp, the unit of the VECTOR_W it reads).
     * It and FUN_01142c80 (the same unit) are the two
     * callers of the elements' resize (FUN_01439d50): with one of them
     * alone the link inlines the member (cookbook 16982). The body as
     * Object016d6468's constructor (tlg_game_object0143e060.h): five keys,
     * the frame at +0x60 assigned anew, arrayf0 made five and cleared,
     * unknowne8 1, unknowne0 2, elementsc8 made two, unknown110 the floats
     * 0.98, 0.992, 0.25, 0.35, then slot 6 through the vtable. */
    Object016d5eb8();

    ~Object016d5eb8();

    /* slot 3: the model kept at +0x8 and the int at +0x9c (FUN_014328e0,
     * leaf_014328e0.cpp, holds the body); the key function, defined in
     * func_0114ccd0.cpp with the constructor */
    virtual void FUN_014328e0(FadeModel013d4610 *model, int value);
    /* slot 4 (the vtable 0x16d5eb8 holds it at +0x30): the current record set
     * from the rest pose of the side (func_0114ccd0.cpp): FUN_01459630's body */
    virtual void FUN_0143a060(int side);
    /* slot 5, FUN_0143ca50 (func_0114ccd0.cpp): the frame between two about a pivot,
     * FUN_01401a00's body with unknown110.z and unknown110.w as its two factors */
    virtual Frame016c1128 slot5(float t, const Frame016c1128 &from, const Frame016c1128 &to,
                                const Float4A &pivot); /* derived name */
    virtual void slot6();                              /* derived name; not traced */
    virtual void slot7();                              /* derived name; not traced */

  protected:
    int unknown9c;  /* +0x9c: in the base's tail padding; 0 from the constructor */
    int unknowna0;  /* +0xa0: 0 from the constructor */
    int unknowna4;  /* +0xa4: 0 from the constructor */
    int unknowna8;  /* +0xa8: 0 from the constructor */
    int unknownac;  /* +0xac: 0 from the constructor */
    Vec4 unknownb0; /* +0xb0: VECTOR_W from the constructor */
    int unknownc0;  /* +0xc0: 0 from the constructor */
    int unknownc4;  /* +0xc4: 0 from the constructor, 2 from the track's */
    Array01343a80<Element01439d50> elementsc8; /* +0xc8: two from the constructor */
    int unknowne0; /* +0xe0: 2 from the constructor (one qword store with +0xe4) */
    int unknowne4; /* +0xe4: 0 from the constructor; the current record */
    int unknowne8; /* +0xe8: 1 from the constructor */
    u8 unknownec[0x4];
    Array01343a80<float> arrayf0; /* +0xf0: five zeros from the constructor */
    float unknown108[2];          /* +0x108: zeros from the constructor; two sums of the lengths */
    Float4 unknown110;            /* +0x110 */
};

/* derived names: the two members FUN_01142c80 builds with FUN_014397e0
 * (0x11432fa, 0x114346d): a class over Object016d5eb8 that adds no slot (its
 * vtable 0x16d5eb8's constant, merged, stored again after the part's
 * constructor): the fields after its part, every frame set three frames
 * long, four elements, two floats (Track016d6468's form,
 * tlg_game_object0143e060.h). 0x150 bytes. */
class Track016d5eb8 : public Object016d5eb8 /* derived name */
{
  public:
    /* held in line twice by FUN_01142c80 (0x11432ff, 0x1143472: the holder's
     * array of two, built one after the other), where Track016d6468's stays
     * out of line (FUN_01458df0) */
    Track016d5eb8() : unknown128(0), unknown130(0), unknown138(0.0f), unknown13c(0.0f)
    {
        /* the count first: the clear of the four members stands ahead of the pair's store */
        unknownc4 = 2;
        unknownc0 = 0;
        setFrames(3);
        unknowne8 = 3;
        unknowne0 = 4;
        unknowne4 = 0;
        elementsc8.resize(4);
        unknown140 = 1.1f;
        unknown144 = 1.35f;
    }

  private:
    u8 unknown120[0x8];
    /* +0x128: four members, each cleared by the constructor (one 24-byte clear) */
    void *unknown128; /* +0x128: set by the holder (0x1147f51, 0x1148365) */
    void *
        unknown130; /* +0x130: set by the holder (0x1147f59, 0x114836d; read as one at 0x1145c73) */
    float unknown138; /* +0x138: set by the holder (0x1145cf1) */
    float unknown13c; /* +0x13c: set by the holder (0x1145d4f) */
    float unknown140; /* +0x140: 1.1 from the constructor */
    float unknown144; /* +0x144: 1.35 from the constructor */
    u8 unknown148[0x8];
};

/* derived names: the class whose vtable is at 0x16d7dc0 (three slots; the
 * row of config/vtables.derived.base.txt names it), the part of
 * Object016d7de8 that FUN_01491e40 destroys after storing this vtable
 * (0x01491e40 + 0x99): four arrays, at +0x10 and +0x80 of 4-byte values (the
 * constructor FUN_014917f0 sizes them 0x14 bytes for five, aligned 4), at
 * +0x28 of lists of pairs (List013e72e0: the constructor sizes it by
 * FUN_013e71b0) and at +0x40 of 32-byte pairs (0x1439a2c: `vmovaps
 * [rdx+rcx], xmm0; vmovaps [rdx+rcx+0x10], xmm1` over `shl rcx, 5`); the
 * fields of Object016d52c8 (tlg_game_object016d7a28.h).
 * No destructor of its own in the executable. The slots are not traced. */
class Object016d7dc0 /* derived name */
{
  public:
    /* in line in FUN_014917f0 with five keys: Object016d5e90's constructor
     * for this class */
    explicit Object016d7dc0(unsigned count)
        : model(0), frame60(Float4A(0.0f, 0.0f, 0.0f, 0.0f), VECTOR_W.floats()), count(count)
    {
        values10.resize(count);
        sets28.resize(count);
        frames40.resize(count);
        values80.resize(count);
        for (u8 key = 0; key < count; ++key) {
            values10[key] = 0;
            values80[key] = 0;
            memset(&frames40[key].unknown0, 0, sizeof(Vec4));
            frames40[key].resetSecond();
        }
    }

    /* every key's frame set made `frames` long */
    void setFrames(int frames); /* derived name */

    virtual void slot0(); /* derived name; not traced */
    /* slot 1, FUN_01494370 (leaf_01494370.cpp): Object016d4d28's toLocal, the
     * same bytes */
    virtual void toLocal(int index); /* derived name */
    virtual void slot2();            /* derived name; not traced */

  protected:
    FadeModel013d4610 *model; /* +0x8: null from the constructor */
    Array01343a80<u32>
        values10; /* +0x10: 4-byte values, made one for each key (the count at +0x98) */
    Array01343a80<FrameSet00fda5c0> sets28; /* +0x28: one for each key (FUN_013e71b0) */
    Array01343a80<Frame016c1128> frames40;  /* +0x40: made one for each key */
    u8 unknown58[0x8];
    Frame016c1128 frame60;       /* +0x60 */
    Array01343a80<u32> values80; /* +0x80: 4-byte values, made one for each key */
    unsigned count;              /* +0x98: the number of keys */
};

/* FUN_013fae50's body (func_0108cf60.cpp) for this class: the sibling tracks'
 * constructors call theirs at this place (tlg_game_object016c1280.h). In line
 * at both of FUN_012e12b0's tracks (0x12e1990, 0x12e1b00), and no copy of
 * it in the executable, where the five files whose slot 3 calls theirs keep
 * one: an inline definition in the header. */
inline void Object016d7dc0::setFrames(int frames)
{
    for (unsigned i = 0; i < count; ++i)
        sets28.at(i).frames.resize(frames);
}

/* derived names: the class whose vtable is at 0x16d7de8 (eight slots), over
 * Object016d7dc0: 0x150 bytes (two of them 0x150 apart in the class whose
 * constructor is FUN_012e12b0). Its destructor FUN_01491e40 is not virtual
 * (no slot holds it) and is called by the holders' destructors; it
 * releases the block of the array of ints at +0xf0 (FUN_014917f0 sizes it
 * 0x14 bytes for five and clears them) and the block at +0xc8 (an array
 * whose elements are not traced: its allocator's index at +0xd8). */
/* derived names: 0x70 bytes, 16-byte aligned: three pairs of a vector set to
 * zero and one set to the including unit's VECTOR_W, then a pointer cleared, by the
 * default constructor (Element0140d5c0 of func_010ef520.cpp, over its
 * unit's VECTOR_W); the elements of Object016d7de8's array at +0xc8, sized by
 * FUN_01491d60 (func_012eb300.cpp); not traced further. */
struct Element01491d60 { /* derived name */

    Element01491d60() : lengths() {}

    Frame016c1128 frame0;  /* +0x0 */
    Frame016c1128 frame20; /* +0x20 */
    Frame016c1128 frame40; /* +0x40 */
    float
        lengths[2]; /* +0x60: between the frames' positions, first to second and second to third */
};

class Object016d7de8 : public Object016d7dc0 /* derived name */
{
  public:
    /* FUN_014917f0 (func_012eb300.cpp, the unit of the VECTOR_W it reads):
     * FUN_014397e0's body for this class. It and FUN_012e12b0 (the same unit)
     * are the two callers of the elements' resize (FUN_01491d60) */
    Object016d7de8();

    ~Object016d7de8();

    /* slot 3: the model kept at +0x8 and the int at +0x9c (FUN_014328e0,
     * leaf_014328e0.cpp, holds the body); the key function, defined in
     * func_012eb300.cpp with the constructor */
    virtual void FUN_014328e0(FadeModel013d4610 *model, int value);
    /* slot 4 (the vtable 0x16d7de8 holds it at +0x30): the current record set
     * from the rest pose of the side (func_012eb300.cpp): FUN_01459630's body */
    virtual void FUN_01492070(int side);
    /* slot 5, FUN_01494610 (func_012eb300.cpp): the frame between two about a pivot,
     * FUN_01401a00's body with unknown110.z and unknown110.w as its two factors */
    virtual Frame016c1128 slot5(float t, const Frame016c1128 &from, const Frame016c1128 &to,
                                const Float4A &pivot); /* derived name */
    virtual void slot6();                              /* derived name; not traced */
    virtual void slot7();                              /* derived name; not traced */

  protected:
    int unknown9c;  /* +0x9c: in the base's tail padding; 0 from the constructor */
    int unknowna0;  /* +0xa0: 0 from the constructor */
    int unknowna4;  /* +0xa4: 0 from the constructor */
    int unknowna8;  /* +0xa8: 0 from the constructor */
    int unknownac;  /* +0xac: 0 from the constructor */
    Vec4 unknownb0; /* +0xb0: VECTOR_W from the constructor */
    int unknownc0;  /* +0xc0: 0 from the constructor */
    int unknownc4;  /* +0xc4: 0 from the constructor, 2 from the track's */
    Array01343a80<Element01491d60> elementsc8; /* +0xc8: two from the constructor */
    int unknowne0; /* +0xe0: 2 from the constructor (one qword store with +0xe4) */
    int unknowne4; /* +0xe4: 0 from the constructor; the current record */
    int unknowne8; /* +0xe8: 1 from the constructor */
    u8 unknownec[0x4];
    Array01343a80<float> arrayf0; /* +0xf0: five zeros from the constructor */
    float unknown108[2];          /* +0x108: zeros from the constructor; two sums of the lengths */
    Float4 unknown110;            /* +0x110: D_1556890 from the constructor */
};

/* derived names: the two members FUN_012e12b0 builds with FUN_014917f0
 * (0x12e192a, 0x12e1a9d): Track016d5eb8's fields and constructor over
 * Object016d7de8, no slot added (its vtable 0x16d7de8's constant, merged,
 * stored again after the part's constructor). 0x150 bytes. */
class Track016d7de8 : public Object016d7de8 /* derived name */
{
  public:
    /* held in line twice by FUN_012e12b0 (0x12e192f, 0x12e1aa2) */
    Track016d7de8() : unknown128(0), unknown130(0), unknown138(0.0f), unknown13c(0.0f)
    {
        /* the count first: the clear of the four members stands ahead of the pair's store */
        unknownc4 = 2;
        unknownc0 = 0;
        setFrames(3);
        unknowne8 = 3;
        unknowne0 = 4;
        unknowne4 = 0;
        elementsc8.resize(4);
        unknown140 = 1.1f;
        unknown144 = 1.35f;
    }

  private:
    u8 unknown120[0x8];
    /* +0x128: four members, each cleared by the constructor (one 24-byte clear) */
    void *unknown128; /* +0x128: set by the holder (0x12e6581) */
    void *unknown130; /* +0x130: set by the holder (0x12e6589; read as one at 0x12e42a3) */
    float unknown138; /* +0x138: set by the holder (0x12e4321) */
    float unknown13c; /* +0x13c: set by the holder (0x12e437f) */
    float unknown140; /* +0x140: 1.1 from the constructor */
    float unknown144; /* +0x144: 1.35 from the constructor */
    u8 unknown148[0x8];
};

/* derived names: the class whose vtable is at 0x16d5f08 (the row of
 * config/vtables.derived.base.txt names it; stored by FUN_01142c80 before
 * Object016d5e60's; slots FUN_013e8390, FUN_013e84b0, FUN_001af750,
 * FUN_0143c630), the part of Object016d5e60 below its second joint: a fading
 * track (Object016d7b50's fields, tlg_game_object016c3120.h) with the
 * rotation's two axes. Its constructor is held inlined by FUN_01142c80
 * (0x1142ea1 to 0x1142f04: the position cleared before the 20 bytes below
 * it: the frame's constructor's one clear stays in place, MemCpyOpt gathers
 * the fields before it into theirs after it; the axes and the two floats after them one 40-byte
 * clear). */
class Object016d5f08 : public FadeTrack013e8390 /* derived name */
{
  public:
    Object016d5f08()
        : model(0), control(0), joint(0), axisX(0.0f, 0.0f, 0.0f, 0.0f),
          axisY(0.0f, 0.0f, 0.0f, 0.0f), value(0.0f), time(0.0f), duration(0.75f), restarted(0)
    {
    }

    /* slot 3: one step of the sine fade (leaf_0143c630.cpp) */
    virtual void FUN_0143c630();

  protected:
    FadeModel013d4610 *model;     /* +0x8 */
    FadeControl013e7030 *control; /* +0x10: null from the constructor */
    int joint;                    /* +0x18 */
    Frame016c1128 pose;           /* +0x20: the joint's position and rotation */
    Float4 axisX;                 /* +0x40 */
    Float4 axisY;                 /* +0x50 */
    float value;                  /* +0x60 */
    float time;                   /* +0x64 */
    float duration;               /* +0x68: 0.75 from the constructor */
    int restarted;                /* +0x6c */
};

/* derived names: the 0x80-byte element of Object016d5e60's two at +0x1a0
 * (FUN_01142c80 at 0x11430d6: two vectors zero, the unit's VECTOR_W, two
 * zero, then the bounds 1e9 and -1e9 with w 1); not traced further */
struct Sample016d5e60 { /* derived name */

    Sample016d5e60()
        : unknown0(_mm_setzero_ps()), unknown10(_mm_setzero_ps()), unknown20(VECTOR_W.v),
          unknown30(_mm_setzero_ps()), unknown40(_mm_setzero_ps()), high(1e9f, 1e9f, 1e9f, 1.0f),
          low(-1e9f, -1e9f, -1e9f, 1.0f)
    {
    }

    Vec4 unknown0;  /* +0x0 */
    Vec4 unknown10; /* +0x10 */
    Vec4 unknown20; /* +0x20 */
    Vec4 unknown30; /* +0x30 */
    Vec4 unknown40; /* +0x40 */
    Float4A high;   /* +0x50 */
    Float4A low;    /* +0x60 */
    u8 unknown70[0x10];
};

/* derived names: the 0x90 bytes at +0x110 of Object016d5e60 (16-byte
 * aligned: it follows an int at +0x100): two ints, the
 * arrays the holder's destructor releases (0x011436d0 + 0x181), and a list
 * over storage its holder gives it (FUN_01142c80: the capacity 2 and the
 * address of the holder's two samples stored at 0x1143092, then the list's
 * count, the third array's count and the two ints at +0x38 cleared: one
 * 8-byte store) */
struct Pair016d5e60 { /* derived name: the two ints at +0x38 of the pool */

    Pair016d5e60() : unknown0(0) {}

    Pair016d5e60(u32 unknown0_, u32 unknown4_) : unknown0(unknown0_), unknown4(unknown4_) {}

    u32 unknown0; /* +0x0: cleared by slot 1 */
    u32 unknown4; /* +0x4: cleared by slot 1 */
};

struct Pool016d5e60 { /* derived name */

    Pool016d5e60(Sample016d5e60 *storage, unsigned capacity)
        : unknown0(0x4000000), unknown4(-1), capacity7c(capacity), samples80(storage)
    {
        count78 = 0;
        array60.removeAll();
        setPair(Pair016d5e60(0, 0));
    }

    /* the pair handed over by value: one 8-byte store (FUN_01142c80 at
     * 0x11430be, `mov qword [r12+0x388], 0`, after the first int's own
     * store at 0x1143040) */
    void setPair(Pair016d5e60 pair) /* derived name */
    {
        pair38 = pair;
    }

    int unknown0;                                       /* +0x0: 0x4000000 */
    int unknown4;                                       /* +0x4: -1 */
    Array01343a80<Entry01347230> array8;                /* +0x8 */
    Array01343a80<Ref00503fb0<Object016b9108>> array20; /* +0x20 */
    Pair016d5e60 pair38;                                /* +0x38 */
    Vec4 unknown40[2];                                  /* +0x40: not set by the constructor */
    Array01343a80<void *> array60; /* +0x60: emptied by slot 1 (the elements not traced) */
    u32 count78;                   /* +0x78: cleared by slot 1 */
    u32 capacity7c;                /* +0x7c: 2 */
    Sample016d5e60 *samples80;     /* +0x80: the holder's two */
};

/* derived names: the 0xc0 bytes at +0x2a0 of Object016d5e60: four ints (-1,
 * -1, 0, 0 after slot 1), four frames and three pointers; the frames are
 * made first, then the ints and the pointers cleared (FUN_01142c80: 0x500
 * to 0x570 of the holder stored before 0x4e0 and 0x580) */
struct State016d5e60 { /* derived name */

    State016d5e60()
    {
        unknown0[0] = 0;
        unknown0[1] = 0;
        unknown0[2] = 0;
        unknown0[3] = 0;
        unknown10 = 0;
        unknowna0[0] = 0;
        unknowna0[1] = 0;
        unknowna0[2] = 0;
    }

    int unknown0[4]; /* +0x0 */
    void *unknown10; /* +0x10 */
    u8 unknown18[0x8];
    Frame016c1128 frames[4]; /* +0x20 */
    void *unknowna0[3];      /* +0xa0 */
    u8 unknownb8[0x8];
};

/* derived names: the 0xd0-byte element of Object016d5e60's two at +0x360
 * (FUN_01142c80 at 0x11431ee: three pointers null, stored after the
 * frame's first vector (MemCpyOpt's order for three stores), a frame, two
 * vectors zero, two the unit's VECTOR_W, a frame, two vectors zero); not
 * traced further */
struct Leg016d5e60 { /* derived name */

    Leg016d5e60()
        : unknown0(0), unknown8(0), unknown10(0), unknown40(_mm_setzero_ps()),
          unknown50(_mm_setzero_ps()), unknown60(VECTOR_W.v), unknown70(VECTOR_W.v),
          unknowna0(_mm_setzero_ps()), unknownb0(_mm_setzero_ps())
    {
    }

    void *unknown0;  /* +0x0 */
    void *unknown8;  /* +0x8 */
    void *unknown10; /* +0x10 */
    u8 unknown18[0x8];
    Frame016c1128 frame20; /* +0x20 */
    Vec4 unknown40;        /* +0x40 */
    Vec4 unknown50;        /* +0x50 */
    Vec4 unknown60;        /* +0x60 */
    Vec4 unknown70;        /* +0x70 */
    Frame016c1128 frame80; /* +0x80 */
    Vec4 unknowna0;        /* +0xa0 */
    Vec4 unknownb0;        /* +0xb0 */
    u8 unknownc0[0x10];
};

/* derived names: the class whose vtable is at 0x16d5e60 (four slots; the
 * row of config/vtables.derived.base.txt names it), over Object016d5f08:
 * the member at +0x240 of the class whose destructor is FUN_011436d0, which
 * holds its destructor inlined (0x011436d0 + 0x181: the vtable stored, the
 * block at +0x170 released, then `lea rdi, [r14+0x370]; call 0x134f620` and
 * `lea rdi, [r14+0x358]; call 0x1347230`: the arrays at +0x130 and +0x118).
 * No destructor of its own in the executable. 0x500 bytes to the member
 * after it. Its constructor is held inlined by FUN_01142c80 (0x1142f10 to
 * 0x11432f0). Slot 1 (FUN_0143adc0, leaf_0143adc0.cpp) takes two joints'
 * poses from the model, the first as slot 1 of the tracks does
 * (FUN_013e84b0, leaf_013e84b0.cpp: its axes kept too), and clears the
 * state after them; the other slots are Object016d5f08's. */
class Object016d5e60 : public Object016d5f08 /* derived name */
{
  public:
    Object016d5e60()
        : joint70(0), unknownc0(0), unknownc8(0), unknownd0(0), unknownd8(0),
          unknowne0(_mm_setzero_ps()), unknownf0(VECTOR_W.v), unknown100(0), pool110(samples1a0, 2)
    {
    }

    virtual void FUN_013e84b0(); /* slot 1, FUN_0143adc0 here (leaf_0143adc0.cpp) */

  private:
    int joint70;                  /* +0x70: the second joint */
    Frame016c1128 pose80;         /* +0x80: its position and rotation */
    Frame016c1128 framea0;        /* +0xa0 */
    int unknownc0;                /* +0xc0: 0 from the constructor */
    void *unknownc8;              /* +0xc8: null from the constructor */
    void *unknownd0;              /* +0xd0: null from the constructor */
    int unknownd8;                /* +0xd8: 0 from the constructor */
    Vec4 unknowne0;               /* +0xe0: zero from the constructor */
    Vec4 unknownf0;               /* +0xf0: VECTOR_W from the constructor */
    int unknown100;               /* +0x100: 0 from the constructor */
    Pool016d5e60 pool110;         /* +0x110 */
    Sample016d5e60 samples1a0[2]; /* +0x1a0: the pool's storage */
    State016d5e60 state2a0;       /* +0x2a0 */
    Leg016d5e60 legs360[2];       /* +0x360 */
};

/* derived names: the class whose vtable is at 0x16d7e38 (stored by
 * FUN_012e12b0 before Object016d7d90's; slots FUN_013e8390, FUN_013e84b0,
 * FUN_001af750, FUN_014941f0): Object016d5f08's fields and constructor */
class Object016d7e38 : public FadeTrack013e8390 /* derived name */
{
  public:
    Object016d7e38()
        : model(0), control(0), joint(0), axisX(0.0f, 0.0f, 0.0f, 0.0f),
          axisY(0.0f, 0.0f, 0.0f, 0.0f), value(0.0f), time(0.0f), duration(0.75f), restarted(0)
    {
    }

    /* slot 3: one step of the sine fade (leaf_014941f0.cpp) */
    virtual void FUN_014941f0();

  protected:
    FadeModel013d4610 *model;     /* +0x8 */
    FadeControl013e7030 *control; /* +0x10: null from the constructor */
    int joint;                    /* +0x18 */
    Frame016c1128 pose;           /* +0x20: the joint's position and rotation */
    Float4 axisX;                 /* +0x40 */
    Float4 axisY;                 /* +0x50 */
    float value;                  /* +0x60 */
    float time;                   /* +0x64 */
    float duration;               /* +0x68: 0.75 from the constructor */
    int restarted;                /* +0x6c */
};

/* derived names: the class whose vtable is at 0x16d7d90 (the row of
 * config/vtables.derived.base.txt names it), over Object016d7e38: the member
 * at +0x240 of the class whose destructor is FUN_012e1d00, which holds its
 * destructor inlined (0x012e1d00 + 0x181: the vtable stored, the block at
 * +0x170 released, then `lea rdi, [r14+0x370]; call 0x134f620` and `lea rdi,
 * [r14+0x358]; call 0x1347230`: the arrays at +0x130 and +0x118). No
 * destructor of its own in the executable. Object016d5e60's fields and
 * constructor (held inlined by FUN_012e12b0, 0x12e1540 to 0x12e1920), its
 * slot 1 (FUN_01492980, leaf_01492980.cpp) byte for byte. */
class Object016d7d90 : public Object016d7e38 /* derived name */
{
  public:
    Object016d7d90()
        : joint70(0), unknownc0(0), unknownc8(0), unknownd0(0), unknownd8(0),
          unknowne0(_mm_setzero_ps()), unknownf0(VECTOR_W.v), unknown100(0), pool110(samples1a0, 2)
    {
    }

    virtual void FUN_013e84b0(); /* slot 1, FUN_01492980 here (leaf_01492980.cpp) */

  private:
    int joint70;                  /* +0x70: the second joint */
    Frame016c1128 pose80;         /* +0x80: its position and rotation */
    Frame016c1128 framea0;        /* +0xa0 */
    int unknownc0;                /* +0xc0: 0 from the constructor */
    void *unknownc8;              /* +0xc8: null from the constructor */
    void *unknownd0;              /* +0xd0: null from the constructor */
    int unknownd8;                /* +0xd8: 0 from the constructor */
    Vec4 unknowne0;               /* +0xe0: zero from the constructor */
    Vec4 unknownf0;               /* +0xf0: VECTOR_W from the constructor */
    int unknown100;               /* +0x100: 0 from the constructor */
    Pool016d5e60 pool110;         /* +0x110 */
    Sample016d5e60 samples1a0[2]; /* +0x1a0: the pool's storage */
    State016d5e60 state2a0;       /* +0x2a0 */
    Leg016d5e60 legs360[2];       /* +0x360 */
};

#endif
