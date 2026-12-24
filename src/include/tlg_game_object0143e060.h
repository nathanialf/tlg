/* src/include/tlg_game_object0143e060.h: four classes of the shape of
 * Object016d5e90 (tlg_game_object01439e30.h), each the part of two
 * 0x150-byte classes whose destructors are of 0x1439e30's shape (game
 * region; docs/TARGETS.md). Every name here is derived. Each part has
 * the fields of Object016d52c8 (tlg_game_object016d7a28.h): arrays at
 * +0x10, +0x40 and +0x80 of elements with no destructor and at +0x28 the
 * lists of pairs (List013e72e0, whose constructor FUN_014397e0's resize
 * FUN_013e71b0 calls for each). Each of their blocks then goes back through
 * FUN_00ebf3f0 at the unit stage (tlg_game_array.h) and the part's implicit
 * destructor is cheap enough to be inlined into both wholes over it, as the
 * base holds it (FUN_0143e060 to FUN_01468170); with the inline release it
 * stayed a call there. */
#ifndef TLG_GAME_OBJECT0143E060_H
#define TLG_GAME_OBJECT0143E060_H

#include "tlg_game_axis01353470.h"
#include "tlg_game_object01439e30.h"
#include "tlg_game_frames013fb310.h"
#include "tlg_game_joint01403320.h"
#include "tlg_game_record01442a60.h"
#include "tlg_game_object016d7eb0.h"
#include "tlg_libc.h"

/* derived names: the class whose vtable is at 0x16d5fb0 (the row of
 * config/vtables.derived.base.txt names it; stored by FUN_0114db30), the part of
 * Object016d6060 and Object016d6010 that their destructors destroy after storing this vtable,
 * laid out as Object016d5e90. The slots are not traced. */
class Object016d5fb0 /* derived name */
{
  public:
    /* FUN_01442270: each array made one element for each key, then every key
     * cleared (the file's own VECTOR_W) */
    explicit Object016d5fb0(unsigned count);

    /* slot 0: the frame at +0x60 set from the argument (0x13e7660, the
     * body 65 vtables hold); the key function, defined in func_01165170.cpp
     * with the constructor */
    virtual void FUN_013e7660(const Frame016c1128 &frame);
    /* slot 1, FUN_01440550 (leaf_01440550.cpp): Object016d4d28's toLocal, the
     * same bytes */
    virtual void toLocal(int index); /* derived name */
    virtual void FUN_001af750();     /* slot 2, not written */

  protected:
    /* derived name: Object016d56e8's layKey, in line four times in
     * FUN_01441400 */
    void layKey(int index)
    {
        const Frame016c1128 &previous = frames40.at(index - 1);
        Frame016c1128 &key = frames40.at(index);
        Float4A axis;
        FUN_01353470(&axis, previous.unknown10.xyzw);
        const float length = values80[index];
        key.unknown0 =
            Float4A(previous.unknown0.x + axis.x * length, previous.unknown0.y + axis.y * length,
                    previous.unknown0.z + axis.z * length, previous.unknown0.w);
    }

    FadeModel013d4610 *model;               /* +0x8: null from the constructor */
    Array01343a80<u32> values10;            /* +0x10: one for each key, cleared */
    Array01343a80<FrameSet00fda5c0> sets28; /* +0x28: one for each key (FUN_013e71b0) */
    Array01343a80<Frame016c1128> frames40;  /* +0x40: one for each key */
    u8 unknown58[0x8];
    Frame016c1128 frame60; /* +0x60 */
    /* +0x80: one for each key, cleared: the lengths between the keys, read
     * as floats (`vmovss xmm0, [rcx+8]` and `[rax+4]`: FUN_01441400) */
    Array01343a80<float> values80;
    unsigned count; /* +0x98: the number of keys */
};

/* derived names: 0x70 bytes, 16-byte aligned: a limb's three joints (three
 * frames, each its position zero and its rotation the unit's VECTOR_W) and
 * the two lengths between them (cleared: one qword store), by the default
 * constructor (Element01415ee0 of tlg_game_object0140dc00.h); the
 * elements of Object016d6010's array at +0xc8, their resize FUN_0143db70 in
 * func_01165170.cpp. */
struct Element0143db70 { /* derived name */

    Element0143db70() : lengths() {}

    Frame016c1128 frame0;  /* +0x0 */
    Frame016c1128 frame20; /* +0x20 */
    Frame016c1128 frame40; /* +0x40 */
    /* +0x60, +0x64: the lengths from the first joint's position to the
     * second's and from the second's to the third's (FUN_0143f890: `vmovss`
     * at +0x2aa and +0x307, the twins of 0x13fd4fa and 0x13fd557) */
    float lengths[2];
};

/* derived name: func_01165170.cpp's frame entry (tlg_game_frames013fb310.h):
 * one element type per file, as the base holds one resize of them per file
 * (FUN_0143de80, instantiated there) */
struct FrameEntry01165170 : FrameEntry013fb310 { /* derived name */
};

/* derived name: every frame set of a poser made `count` frames long,
 * defined in func_01165170.cpp; the track classes over Object016d6010 and
 * Object016d6060 call it from their constructors (tlg_game_object016c1740.h) */
void FUN_0143d9c0(FramePoser013fccf0 *self, int count); /* derived name */

/* derived names: the class whose vtable is at 0x16d6060 (the row of
 * config/vtables.derived.base.txt names it), over Object016d5fb0, its data
 * ending at +0x11c: Object016d6668's fields with func_01165170.cpp's frame
 * entry. Its constructor is FUN_0143dc50 (func_01165170.cpp, byte for byte
 * FUN_01467a30 but for the callees), which ends in slot 10; its destructor
 * FUN_0143e060 is not virtual: the blocks of the arrays at +0xf0 and +0xc8,
 * then its part's. The slots are not traced. */
class Object016d6060 : public Object016d5fb0 /* derived name */
{
  public:
    Object016d6060();
    ~Object016d6060();

    /* the current record set from the rest pose of the side
     * (func_01165170.cpp): FUN_01459de0's body */
    void FUN_0143ec70(int side);

    /* FUN_01441400 (func_01165170.cpp; FUN_01152ef0 calls it twice): FUN_01400700's form */
    void FUN_01441400();

    virtual void slot3(); /* derived name; not traced */
    virtual void slot4(); /* derived name; not traced */
    virtual void slot5(); /* derived name; not traced */
    /* slot 6: the current entry's second frame turned toward the target,
     * then its third and fourth frames the two given (FUN_014622f0's body,
     * func_011af640.cpp) */
    virtual void FUN_01444550(const Frame016c1128 &target, const Frame016c1128 &next);
    /* slot 7, FUN_01444740: FUN_013ff4e0's body
     * (Object016d5760's slot 7, func_0108cf60.cpp) */
    virtual void slot7(const Frame016c1128 &target); /* derived name */
    virtual void slot8();                            /* derived name; not traced */
    /* slot 9, FUN_01445170: the frame between two about a pivot,
     * FUN_01401a00's body with unknown114 and unknown118 as its two factors
     * (written beside slot 5 in its file since round 1942C) */
    virtual Frame016c1128 slot9(float t, const Frame016c1128 &from, const Frame016c1128 &to,
                                const Float4A &pivot); /* derived name */
    virtual void slot10(); /* derived name; the constructor's last call */
    virtual void slot11(); /* derived name; not traced */

  protected:
    Frame016c1128 framea0;                     /* +0xa0 */
    int unknownc0;                             /* +0xc0: 0 from the constructor */
    int unknownc4;                             /* +0xc4: 0 from the constructor */
    Array01343a80<FrameEntry01165170> entries; /* +0xc8: two (FUN_0143de80) */
    int unknowne0;                 /* +0xe0: 2 from the constructor (one qword store with +0xe4) */
    int unknowne4;                 /* +0xe4: 0 from the constructor; the current record */
    int unknowne8;                 /* +0xe8: 1 from the constructor */
    Array01343a80<float> valuesf0; /* +0xf0: five, cleared */
    float unknown108;              /* +0x108: 0 from the constructor */
    float
        unknown10c[2]; /* +0x10c: zeros from the constructor; a distance and a sum of the lengths */
    float unknown114;  /* +0x114: 0.25 from the constructor */
    float unknown118;  /* +0x118: 0.35 from the constructor */
};

/* derived names: the class whose vtable is at 0x16d6010 (the row of
 * config/vtables.derived.base.txt names it), over Object016d5fb0, 0x120
 * bytes: Object016d6618's fields with func_01165170.cpp's element. Its
 * constructor is FUN_0143d790 (func_01165170.cpp, byte for byte FUN_01467570
 * but for the callees), which ends in slot 6; its destructor FUN_0143e290 is
 * not virtual: the blocks of the arrays at +0xf0 and +0xc8, then its part's.
 * The slots are not traced. */
class Object016d6010 : public Object016d5fb0 /* derived name */
{
  public:
    Object016d6010();
    ~Object016d6010();

    /* the current record set from the rest pose of the side
     * (func_01165170.cpp): FUN_01459630's body */
    void FUN_0143e4c0(int side);

    virtual void slot3(); /* derived name; not traced */
    virtual void slot4(); /* derived name; not traced */
    /* slot 5, FUN_01442b30 (func_01165170.cpp): the frame between two about a pivot,
     * FUN_01401a00's body with unknown110[2] and unknown110[3] as its two factors */
    virtual Frame016c1128 slot5(float t, const Frame016c1128 &from, const Frame016c1128 &to,
                                const Float4A &pivot); /* derived name */
    virtual void slot6(); /* derived name; the constructor's last call */
    virtual void slot7(); /* derived name; not traced */

    /* FUN_0143f890 (leaf_0143f890.cpp): the current record's limb set from the
     * frames, FUN_013fd250's twin */
    void FUN_0143f890(); /* derived name */

    /* FUN_01440160 (func_01165170.cpp; FUN_01152ef0 calls it twice): the keys set from the
     * current record, FUN_01410130's twin */
    void FUN_01440160(); /* derived name */

  protected:
    int unknown9c;                            /* +0x9c: in the base's tail padding; 0 */
    Frame016c1128 framea0;                    /* +0xa0 */
    int unknownc0;                            /* +0xc0: 0 from the constructor */
    int unknownc4;                            /* +0xc4: 0 from the constructor */
    Array01343a80<Element0143db70> recordsc8; /* +0xc8: two (FUN_0143db70) */
    int unknowne0;                 /* +0xe0: 2 from the constructor (one qword store with +0xe4) */
    int unknowne4;                 /* +0xe4: 0 from the constructor; the current record */
    int unknowne8;                 /* +0xe8: 1 from the constructor */
    Array01343a80<float> valuesf0; /* +0xf0: five, cleared */
    float unknown108[2];           /* +0x108: zeros from the constructor; two sums of the lengths */
    float unknown110[4];           /* +0x110: 0.98, 0.992, 0.25, 0.35 */
};

/* derived names: the class whose vtable is at 0x16d5fd8 (five slots; stored
 * by FUN_0114db30 and FUN_0114f080), over Object016d5fb0: the member at
 * +0x520 of Object016c1740, its destructor held inlined (the vtable stored,
 * the blocks at +0xd0 and +0xa8 released, then the part's). Slot 1 is its
 * own (0x143fdb0); slots 3 and 4 0x1432050 and 0x1442590. Built in line by
 * FUN_0114db30 from 0x114df88: Object016d56b0's constructor
 * (tlg_game_object016d4d28.h) over this file's part, the same constants. */
class Object016d5fd8 : public Object016d5fb0 /* derived name */
{
  public:
    Object016d5fd8()
        : Object016d5fb0(7), unknown9c(0), unknowna0(0), scale(0.0f), unknowncc(1.0f), unknowne8(0)
    {
        valuesd0.resize(7);
        for (int i = 0; i < 7; ++i)
            valuesd0[i] = 0;
        current = 0;
        unknownc0 = 1;
        links.resize(1);
        unknown110 = 3;
        shortest = 0.999f;
        longest = 0.9f;
        softness = 0.05f;
        unknown120 = 0.935f;
        unknown124 = 0.995f;
    }

    /* slot 1, FUN_0143fdb0 (leaf_0143fdb0.cpp): key 1's rotation made frame60's
     * turned by the rotation of its frame `unknown9c`, then the keys taken
     * relative, keys 6 to 2 each to the one before, key 0 to key 1 and key 1 to
     * frame60, each stored as frame `index` of its set */
    virtual void toLocal(int index); /* derived name */
    /* slot 3, FUN_01432050 (leaf_01432050.cpp; one body for seven vtables):
     * frame `index` of the keys' sets posed under a frame */
    virtual void FUN_01432050(const Frame016c1128 &under, int index);
    virtual void FUN_01442590(); /* slot 4, not written */

  protected:
    int unknown9c;                     /* +0x9c: in the base's tail padding */
    int unknowna0;                     /* +0xa0 */
    Array01343a80<Link01078df0> links; /* +0xa8: one */
    int unknownc0;                     /* +0xc0: 1 from the constructor */
    int current;                       /* +0xc4: the current link */
    float scale;                       /* +0xc8 */
    float unknowncc;                   /* +0xcc: 1.0 from the constructor */
    Array01343a80<int> valuesd0;       /* +0xd0: seven, cleared */
    int unknowne8;                     /* +0xe8: 0 from the constructor */
    Frame016c1128 framef0;             /* +0xf0 */
    int unknown110;                    /* +0x110: 3 from the constructor */
    float shortest;                    /* +0x114 */
    float longest;                     /* +0x118 */
    float softness;                    /* +0x11c */
    float unknown120;                  /* +0x120 */
    float unknown124;                  /* +0x124 */
};

/* derived names: a class over Object016d5fb0 that adds no slot, its vtable
 * the part's constant, merged by the link stage (as Part016d5bc8,
 * tlg_game_object0140dc00.h): the blocks at +0xa8, +0xc8, +0xe8 and +0x100,
 * released last first, then the part's. Built in line by FUN_0114db30 from
 * 0x114e2c9: Part016d65f0's constructor over this file's part, the same
 * constants. */
class Part016d5fb0 : public Object016d5fb0 /* derived name */
{
  public:
    Part016d5fb0() : Object016d5fb0(7), unknown9c(0), unknowna0(1.0f), unknowne0(0)
    {
        valuesc8.resize(7);
        valuese8.resize(7);
        values100.resize(7);
        current = 1;
        unknownc4 = 0;
        springs.resize(1);
        unknown118[0] = 0.45f;
        unknown118[1] = 0.55f;
        unknown118[2] = 0.94f;
        unknown118[3] = 0.55f;
        unknown128 = 0.45f;
        unknown12c = 1.05f;
        unknown130 = 3;
        unknown134 = 0.65f;
        unknown138 = 0.2f;
        unknown13c = 0.925f;
        setAngle(0, 60.0f);
        setAngle(1, 65.0f);
        setAngle(2, 65.0f);
        setAngle(3, 65.0f);
        setAngle(4, 65.0f);
        setAngle(5, 75.0f);
        setAngle(6, 85.0f);
        unknown178[0] = 135.0f;
        unknown178[1] = 125.0f;
        unknown178[2] = 125.0f;
        unknown178[3] = 125.0f;
        unknown178[4] = 125.0f;
        unknown178[5] = 135.0f;
        unknown178[6] = 150.0f;
        for (int i = 0; i < 7; ++i) {
            valuesc8[i] = 0;
            valuese8[i] = 0;
        }
    }

  protected:
    /* an angle in degrees and its cosine (Part016d5bc8::setAngle) */
    void setAngle(int i, float degrees) /* derived name */
    {
        angles[i] = degrees;
        cosines[i] = cosf(degrees * (3.14159265f / 180.0f));
    }

    int unknown9c;                         /* +0x9c: in the base's tail padding; 0 */
    float unknowna0;                       /* +0xa0: 1.0 from the constructor */
    Array01343a80<Record01442a60> springs; /* +0xa8: one (FUN_01442a60) */
    int current;                           /* +0xc0: 1 from the constructor */
    int unknownc4;                         /* +0xc4: 0 from the constructor */
    Array01343a80<int> valuesc8;           /* +0xc8: seven, cleared */
    int unknowne0;                         /* +0xe0: 0 from the constructor */
    Array01343a80<int> valuese8;           /* +0xe8: seven, cleared */
    Array01343a80<float> values100;        /* +0x100: seven */
    float unknown118[4];                   /* +0x118: 0.45, 0.55, 0.94, 0.55 */
    float unknown128;                      /* +0x128: 0.45 */
    float unknown12c;                      /* +0x12c: 1.05 */
    int unknown130;                        /* +0x130: 3 */
    float unknown134;                      /* +0x134: 0.65 */
    float unknown138;                      /* +0x138: 0.2 */
    float unknown13c;                      /* +0x13c: 0.925 */
    float angles[7];                       /* +0x140: degrees */
    float cosines[7];                      /* +0x15c: their cosines */
    float unknown178[7];                   /* +0x178 */
};

/* derived names: the class whose vtable is at 0x16d5f98 (one slot; stored by
 * FUN_0114db30 at +0xa60 and, three times, in the member at +0x240 of
 * Object016c1740): a scale of three floats and its rate, a zero vector,
 * -1, two ints and 1.0. The slot is not traced. */
class Object016d5f98 /* derived name */
{
  public:
    Object016d5f98() : unknown14(), unknown24(-1.0f), unknown28(0), unknown2c(0), unknown30(1.0f)
    {
        scale[0] = 1.0f;
        scale[1] = 1.0f;
        scale[2] = 1.0f;
    }

    virtual void slot0(); /* derived name; not traced */

    /* a rate and its inverse (the holder's constructor stores 0.4 and 2.5) */
    void setRate(float rate) /* derived name */
    {
        scale[1] = rate;
        scale[2] = 1.0f / rate;
    }

    float scale[3];     /* +0x8 */
    float unknown14[4]; /* +0x14: zero */
    float unknown24;    /* +0x24: -1.0 from the constructor */
    int unknown28;      /* +0x28 */
    int unknown2c;      /* +0x2c */
    float unknown30;    /* +0x30: 1.0 from the constructor */
};

/* derived names: the class whose vtable is at 0x16d60d0 (one slot; stored by
 * FUN_0114db30 at +0x980, in Whole016d5fb0): Object016d5f98's scale, four
 * pointers, an int, a zero vector and -1.0. The slot is not traced. */
class Object016d60d0 /* derived name */
{
  public:
    Object016d60d0()
        : unknown20(0.0f, 0.0f, 0.0f, 0.0f), unknown30(), unknown40(0), unknown50(_mm_setzero_ps()),
          unknown60(-1.0f)
    {
        scale[0] = 1.0f;
        scale[1] = 1.0f;
        scale[2] = 1.0f;
    }

    virtual void slot0(); /* derived name; not traced */

    /* a rate and its inverse (Object016d5f98::setRate) */
    void setRate(float rate) /* derived name */
    {
        scale[1] = rate;
        scale[2] = 1.0f / rate;
    }

    float scale[3]; /* +0x8 */
    u8 unknown14[0xc];
    Float4A unknown20;  /* +0x20: the position FUN_01164b90 places */
    void *unknown30[2]; /* +0x30 */
    int unknown40;      /* +0x40 */
    Vec4 unknown50;     /* +0x50 */
    float unknown60;    /* +0x60: -1.0 from the constructor */
};

/* derived names: the class whose vtable is at 0x16d60e8 (one slot; stored by
 * FUN_0114db30 at +0x9f0 and +0xab0, in Whole016d5fb0): Object016d5f98's
 * scale, two vectors copied lane by lane from the unit's VECTOR_W, a period
 * (1/60 after the reset), a vector from VECTOR_X, an int and -1.0. The slot
 * is not traced. */
class Object016d60e8 /* derived name */
{
  public:
    Object016d60e8()
        : unknown20(Float4Data(reinterpret_cast<const Float4Data &>(VECTOR_W))),
          unknown30(Float4Data(reinterpret_cast<const Float4Data &>(VECTOR_W))), period(0.0f),
          unknown44(0), unknown50(Float4Data(reinterpret_cast<const Float4Data &>(VECTOR_X))),
          unknown60(0), unknown64(-1.0f)
    {
        scale[0] = 1.0f;
        scale[1] = 1.0f;
        scale[2] = 1.0f;
        reset();
    }

    virtual void slot0(); /* derived name; not traced */

    /* the vectors back to VECTOR_W and VECTOR_X, the period 1/60 */
    void reset() /* derived name */
    {
        unknown30 = Float4A(VECTOR_W);
        unknown20.xyzw = unknown30;
        unknown50 = Float4A(VECTOR_X);
        unknown60 = 0;
        unknown44 = 0;
        period = 1.0f / 60.0f;
    }

    /* a rate and its inverse (Object016d5f98::setRate) */
    void setRate(float rate) /* derived name */
    {
        scale[1] = rate;
        scale[2] = 1.0f / rate;
    }

    float scale[3]; /* +0x8 */
    u8 unknown14[0xc];
    Quaternion unknown20; /* +0x20 */
    Float4A unknown30;    /* +0x30 */
    float period;         /* +0x40 */
    int unknown44;        /* +0x44 */
    Float4A unknown50;    /* +0x50 */
    int unknown60;        /* +0x60 */
    float unknown64;      /* +0x64: -1.0 from the constructor */
};

/* derived names: what Whole016d5fb0 points to at +0x198, as FUN_01164b90
 * reads it: a rotation, a point, and by way of its owner a turn in degrees
 * and how much of it is taken */
struct Lean01164b90 { /* derived name */
    u8 unknown0[0x6ac];
    float unknown6ac; /* +0x6ac */
    float unknown6b0; /* +0x6b0 */
};

struct Owner01164b90 { /* derived name */
    u8 unknown0[0x230];
    Lean01164b90 *lean; /* +0x230 */
};

struct Context01164b90 { /* derived name */
    u8 unknown0[0x8];
    Owner01164b90 *owner; /* +0x8 */
    u8 unknown10[0x20];
    Quaternion rotation30; /* +0x30 */
    u8 unknown40[0xc0];
    Float4A point100; /* +0x100 */
};

/* derived names: the member at +0x690 of Object016c1740: a class over
 * Part016d5fb0 that adds no slot either (FUN_0114db30 and FUN_0114f080 store
 * 0x16d5fc0 at +0x690 three times: this class's vtable, Part016d5fb0's and
 * the part's, one merged constant). Built in line by FUN_0114db30 from
 * 0x114e80a: three pointers, nine frames (the last seven set again from
 * VECTOR_W with their seven ints), the three classes above, a frame set
 * (FUN_013e72e0) and a frame; three springs. Its destructor is held
 * inlined: the block at +0x498, then Part016d5fb0's. */
class Whole016d5fb0 : public Part016d5fb0 /* derived name */
{
  public:
    Whole016d5fb0()
        : context(0), point1a0(0.0f, 0.0f, 0.0f, 0.0f), unknown410(_mm_setzero_ps()), unknown4d0(0)
    {
        current = 3;
        springs.resize(3);
        unknownc4 = 0;
        for (int i = 0; i < 7; ++i) {
            const Float4Data w(reinterpret_cast<const Float4Data &>(VECTOR_W));
            frames1f0[i].unknown0 = w;
            frames1f0[i].unknown10.xyzw = w;
            values2d0[i] = 0;
        }
        unknown118[2] = 0.965f;
        member2f0.unknown60 = 4.0f;
        member360.unknown64 = 180.0f;
        member3d0.unknown24 = 0.075f;
        member420.unknown64 = 180.0f;
        member2f0.setRate(0.65f);
        member360.setRate(0.6f);
        member3d0.setRate(0.4f);
        member420.setRate(0.6f);
    }

    /* FUN_01164b90 (func_01165170.cpp; FUN_01152ef0 calls it twice): the
     * first frame at the context's point, looking from the one given, the
     * second placed on it from the members' values */
    void FUN_01164b90(const Float4A &point); /* derived name */

  private:
    Context01164b90 *context;   /* +0x198 */
    Float4A point1a0;           /* +0x1a0: the point last given (FUN_01164b90) */
    Frame016c1128 frames1b0[2]; /* +0x1b0 */
    Frame016c1128 frames1f0[7]; /* +0x1f0: VECTOR_W in both from the constructor */
    int values2d0[7];           /* +0x2d0: cleared */
    Object016d60d0 member2f0;   /* +0x2f0 */
    Object016d60e8 member360;   /* +0x360 */
    Object016d5f98 member3d0;   /* +0x3d0 */
    Vec4 unknown410;            /* +0x410: zero */
    Object016d60e8 member420;   /* +0x420 */
    u8 unknown490[0x8];
    FrameSet00fda5c0 set498; /* +0x498: FUN_013e72e0 */
    Frame016c1128 frame4b0;  /* +0x4b0 */
    int unknown4d0;          /* +0x4d0: 0 from the constructor */
};

/* derived names: the class whose vtable is at 0x16d6270 (the row of
 * config/vtables.derived.base.txt names it; stored by FUN_01175460), the part of
 * Object016d62e8 and Object016d6298 that their destructors destroy after storing this vtable,
 * laid out as Object016d5e90. The slots are not traced. */
class Object016d6270 /* derived name */
{
  public:
    /* FUN_01452f10: each array made one element for each key, then every key
     * cleared (the file's own VECTOR_W) */
    explicit Object016d6270(unsigned count);

    /* slot 0: the frame at +0x60 set from the argument (0x13e7660, the
     * body 65 vtables hold); the key function, defined in func_011908c0.cpp
     * with the constructor */
    virtual void FUN_013e7660(const Frame016c1128 &frame);
    /* slot 1, FUN_0144d0a0 (leaf_0144d0a0.cpp): Object016d4d28's toLocal, the
     * same bytes */
    virtual void toLocal(int index); /* derived name */
    virtual void FUN_001af750();     /* slot 2, not written */

  protected:
    /* derived name: Object016d56e8's layKey, in line four times in
     * FUN_0144ec40 */
    void layKey(int index)
    {
        const Frame016c1128 &previous = frames40.at(index - 1);
        Frame016c1128 &key = frames40.at(index);
        Float4A axis;
        FUN_01353470(&axis, previous.unknown10.xyzw);
        const float length = values80[index];
        key.unknown0 =
            Float4A(previous.unknown0.x + axis.x * length, previous.unknown0.y + axis.y * length,
                    previous.unknown0.z + axis.z * length, previous.unknown0.w);
    }

    FadeModel013d4610 *model;               /* +0x8: null from the constructor */
    Array01343a80<u32> values10;            /* +0x10: one for each key, cleared */
    Array01343a80<FrameSet00fda5c0> sets28; /* +0x28: one for each key (FUN_013e71b0) */
    Array01343a80<Frame016c1128> frames40;  /* +0x40: one for each key */
    u8 unknown58[0x8];
    Frame016c1128 frame60; /* +0x60 */
    /* +0x80: one for each key, cleared: the lengths between the keys, read
     * as floats (`vmovss xmm0, [rcx+8]` and `[rax+4]`: FUN_0144ec40) */
    Array01343a80<float> values80;
    unsigned count; /* +0x98: the number of keys */
};

/* derived names: 0x70 bytes, 16-byte aligned: a limb's three joints (three
 * frames, each its position zero and its rotation the unit's VECTOR_W) and
 * the two lengths between them (cleared: one qword store), by the default
 * constructor (Element0140d5c0's form); the elements of
 * Object016d6298's array at +0xc8, their resize FUN_01449630 instantiated
 * in func_011908c0.cpp (whose VECTOR_W it reads). */
struct Element01449630 { /* derived name */

    Element01449630() : lengths() {}

    Frame016c1128 frame0;  /* +0x0 */
    Frame016c1128 frame20; /* +0x20 */
    Frame016c1128 frame40; /* +0x40 */
    /* +0x60, +0x64: the lengths from the first joint's position to the
     * second's and from the second's to the third's (FUN_0144b890: `vmovss`
     * at +0x2aa and +0x307, the twins of 0x13fd4fa and 0x13fd557) */
    float lengths[2];
};

/* derived name: func_011908c0.cpp's frame entry (tlg_game_frames013fb310.h):
 * one element type per file, as the base holds one resize of them per file
 * (FUN_01449940, instantiated there) */
struct FrameEntry011908c0 : FrameEntry013fb310 { /* derived name */
};

/* derived name: func_011908c0.cpp's frame set (tlg_game_frames013fb310.h);
 * its constructor FUN_01449170 is defined there */
struct FrameSet011908c0 : FrameSet013fa8d0 { /* derived name */
    FrameSet011908c0();
};

/* derived name: every frame set of a poser made `count` frames long,
 * defined in func_011908c0.cpp (FUN_013e5560's body with that file's
 * VECTOR_W); the track classes over Object016d6298 and Object016d62e8 call
 * it from their constructors (tlg_game_object016c18c8.h) */
void FUN_01449480(FramePoser013fccf0 *self, int count); /* derived name */

/* derived names: the class whose vtable is at 0x16d62e8 (the row of
 * config/vtables.derived.base.txt names it), over Object016d6270, its data
 * ending at +0x11c: Object016d6060's fields with func_011908c0.cpp's frame
 * entry. Its constructor is FUN_01449710 (func_011908c0.cpp, FUN_0143dc50's
 * bytes but for the callees), which ends in slot 10; its destructor
 * FUN_01449a40 is not virtual: the blocks of the arrays at +0xf0 and +0xc8,
 * then its part's. The slots are not traced. */
class Object016d62e8 : public Object016d6270 /* derived name */
{
  public:
    Object016d62e8();
    ~Object016d62e8();

    /* the current record set from the rest pose of the side
     * (func_011908c0.cpp): FUN_01459de0's body */
    void FUN_0144a810(int side);

    /* FUN_0144ec40 (func_011908c0.cpp; FUN_01184060 calls it twice): FUN_01400700's form */
    void FUN_0144ec40();

    virtual void slot3(); /* derived name; not traced */
    virtual void slot4(); /* derived name; not traced */
    virtual void slot5(); /* derived name; not traced */
    /* slot 6: the current entry's second frame turned toward the target,
     * then its third and fourth frames the two given (FUN_014622f0's body,
     * func_011af640.cpp); Object016d6200 keeps it */
    virtual void FUN_01456bb0(const Frame016c1128 &target, const Frame016c1128 &next);
    /* slot 7, FUN_01455350: FUN_013ff4e0's body
     * (Object016d5760's slot 7, func_0108cf60.cpp) */
    virtual void slot7(const Frame016c1128 &target); /* derived name */
    virtual void slot8();                            /* derived name; not traced */
    /* slot 9, FUN_01457f70: the frame between two about a pivot,
     * FUN_01401a00's body with unknown114 and unknown118 as its two factors
     * (written beside slot 5 in its file since round 1942C) */
    virtual Frame016c1128 slot9(float t, const Frame016c1128 &from, const Frame016c1128 &to,
                                const Float4A &pivot); /* derived name */
    virtual void slot10(); /* derived name; the constructor's last call */
    virtual void slot11(); /* derived name; not traced */

  protected:
    Frame016c1128 framea0;                     /* +0xa0 */
    int unknownc0;                             /* +0xc0: 0 from the constructor */
    int unknownc4;                             /* +0xc4: 0 from the constructor */
    Array01343a80<FrameEntry011908c0> entries; /* +0xc8: two (FUN_01449940) */
    int unknowne0;                 /* +0xe0: 2 from the constructor (one qword store with +0xe4) */
    int unknowne4;                 /* +0xe4: 0 from the constructor; the current record */
    int unknowne8;                 /* +0xe8: 1 from the constructor */
    Array01343a80<float> valuesf0; /* +0xf0: five, cleared */
    float unknown108;              /* +0x108: 0 from the constructor */
    float
        unknown10c[2]; /* +0x10c: zeros from the constructor; a distance and a sum of the lengths */
    float unknown114;  /* +0x114: 0.25 from the constructor */
    float unknown118;  /* +0x118: 0.35 from the constructor */
};

/* derived names: the class whose vtable is at 0x16d6298 (the row of
 * config/vtables.derived.base.txt names it), over Object016d6270, 0x120
 * bytes: Object016d6010's fields with func_011908c0.cpp's element. Its
 * constructor is FUN_01449250 (func_011908c0.cpp, FUN_0143d790's bytes but
 * for the callees), which ends in slot 6; its destructor FUN_01449c70 is
 * not virtual: the blocks of the arrays at +0xf0 and +0xc8, then its part's.
 * The slots are not traced. */
class Object016d6298 : public Object016d6270 /* derived name */
{
  public:
    Object016d6298();
    ~Object016d6298();

    /* the current record set from the rest pose of the side
     * (func_011908c0.cpp): FUN_01459630's body */
    void FUN_0144a060(int side);

    virtual void slot3(); /* derived name; not traced */
    virtual void slot4(); /* derived name; not traced */
    /* slot 5, FUN_01454df0 (func_011908c0.cpp): the frame between two about a pivot,
     * FUN_01401a00's body with unknown110[2] and unknown110[3] as its two factors */
    virtual Frame016c1128 slot5(float t, const Frame016c1128 &from, const Frame016c1128 &to,
                                const Float4A &pivot); /* derived name */
    virtual void slot6(); /* derived name; the constructor's last call */
    virtual void slot7(); /* derived name; not traced */

    /* FUN_0144b890 (leaf_0144b890.cpp): the current record's limb set from the
     * frames, FUN_013fd250's twin */
    void FUN_0144b890(); /* derived name */

    /* FUN_0144ccb0 (func_011908c0.cpp; FUN_01184060 calls it twice): the keys set from the
     * current record, FUN_01410130's twin */
    void FUN_0144ccb0(); /* derived name */

  protected:
    int unknown9c;                            /* +0x9c: in the base's tail padding; 0 */
    Frame016c1128 framea0;                    /* +0xa0 */
    int unknownc0;                            /* +0xc0: 0 from the constructor */
    int unknownc4;                            /* +0xc4: 0 from the constructor */
    Array01343a80<Element01449630> recordsc8; /* +0xc8: two (FUN_01449630) */
    int unknowne0;                 /* +0xe0: 2 from the constructor (one qword store with +0xe4) */
    int unknowne4;                 /* +0xe4: 0 from the constructor; the current record */
    int unknowne8;                 /* +0xe8: 1 from the constructor */
    Array01343a80<float> valuesf0; /* +0xf0: five, cleared */
    float unknown108[2];           /* +0x108: zeros from the constructor; two sums of the lengths */
    float unknown110[4];           /* +0x110: 0.98, 0.992, 0.25, 0.35 */
};

/* derived names: the class whose vtable is at 0x16d6358 (five slots; stored
 * by FUN_01175460 and FUN_01177b40), over Object016d6270: the member at
 * +0x5b0 of Object016c18c8, its destructor held inlined (the vtable stored,
 * the blocks at +0xd0 and +0xa8 released, then the part's). Slot 1 is its
 * own (0x1454570); slots 3 and 4 0x1432050 and 0x1454920. */
class Object016d6358 : public Object016d6270 /* derived name */
{
  public:
    /* built in line by FUN_01175460 from 0x1175cb7: the part's constructor
     * FUN_01452f10 for seven keys; the rest of the body is not written */
    Object016d6358() : Object016d6270(7) {}

    /* slot 1, FUN_01454570 (leaf_01454570.cpp): key 1's rotation made frame60's
     * turned by the rotation of its frame `unknown9c`, then the keys taken
     * relative, keys 6 to 2 each to the one before, key 0 to key 1 and key 1 to
     * frame60, each stored as frame `index` of its set */
    virtual void toLocal(int index); /* derived name */
    /* slot 3, FUN_01432050 (leaf_01432050.cpp; one body for seven vtables):
     * frame `index` of the keys' sets posed under a frame */
    virtual void FUN_01432050(const Frame016c1128 &under, int index);
    virtual void FUN_01454920(); /* slot 4, not written */

  private:
    int unknown9c; /* +0x9c: in the base's tail padding, a frame of key 1's set (0x14545ab) */
    u8 unknowna0[0x8];
    OwnedBlock05943280 blocka8; /* +0xa8 */
    u8 unknownb0[0x20];
    OwnedBlock05943280 blockd0; /* +0xd0 */
};

/* derived names: a class over Object016d6270 that adds no slot, its vtable
 * the part's constant, merged by the link stage (as Part016d5fb0): the
 * blocks at +0xa8, +0xc8, +0xe8 and +0x100, released last first, then the
 * part's. */
class Part016d6270 : public Object016d6270 /* derived name */
{
  public:
    /* built in line by FUN_01175460 from 0x1176e4c (the member at +0x1b30):
     * the part's constructor FUN_01452f10 for seven keys; the rest of the
     * body is not written */
    Part016d6270() : Object016d6270(7) {}

  private:
    u8 unknowna0[0x8];
    OwnedBlock05943280 blocka8; /* +0xa8 */
    u8 unknownb0[0x18];
    OwnedBlock05943280 blockc8; /* +0xc8 */
    u8 unknownd0[0x18];
    OwnedBlock05943280 blocke8; /* +0xe8 */
    u8 unknownf0[0x10];
    OwnedBlock05943280 block100; /* +0x100 */
};

/* derived names: the member at +0x1b30 of Object016c18c8: a class over
 * Part016d6270 that adds no slot either (FUN_01177b40 stores 0x16d6280 at
 * +0x1b30 three times: this class's vtable, Part016d6270's and the part's,
 * one merged constant). Its destructor is held inlined: the frame sets at
 * +0x1a0 (`lea rax, [rax+rax*2]` over the count at +0x1a8, then the block),
 * then Part016d6270's. */
class Whole016d6270 : public Part016d6270 /* derived name */
{
  private:
    u8 unknown108[0x98];
    Array01343a80<FrameSet00fda5c0> sets1a0; /* +0x1a0 */
};

/* derived names: the class whose vtable is at 0x16d6408 (the row of
 * config/vtables.derived.base.txt names it; stored by FUN_01197560), the part of
 * Object016d6468 and Object016d64d8 that their destructors destroy after storing this vtable,
 * laid out as Object016d5e90. The slots are not traced. */
class Object016d6408 /* derived name */
{
  public:
    /* FUN_0145f630: each array made one element for each key, then every key
     * cleared (the file's own VECTOR_W) */
    explicit Object016d6408(unsigned count);

    /* slot 0: the body 65 vtables hold (FUN_013e7660, leaf_013e7660.cpp) */
    virtual void FUN_013e7660(const Frame016c1128 &frame);
    /* slot 1, FUN_0145f950 (leaf_0145f950.cpp): Object016d4d28's toLocal, the
     * same bytes */
    virtual void toLocal(int index); /* derived name */
    virtual void FUN_001af750();     /* slot 2, not written */

    /* FUN_011afaa0 (leaf_011afaa0.cpp): every key's frame made from its local
     * one; called by FUN_0119aa00, FUN_0145acb0 and FUN_0145cd60 */
    void placeKeys(const Frame016c1128 &frame); /* derived name */

  protected:
    FadeModel013d4610 *model;               /* +0x8: null from the constructor */
    Array01343a80<u32> values10;            /* +0x10: one for each key, cleared */
    Array01343a80<FrameSet00fda5c0> sets28; /* +0x28: one for each key (FUN_013e71b0) */

  public:
    /* +0x40: one for each key; the fifth is what the owner takes from its four
     * limbs once they are solved (FUN_011af3f0) */
    Array01343a80<Frame016c1128> frames40;

  protected:
    u8 unknown58[0x8];
    Frame016c1128 frame60; /* +0x60 */
    /* +0x80: one for each key, cleared; floats: slot 7 of Object016d6468
     * multiplies by the fifth (`vmovss xmm0, [rax+0x10]` at 0x1462894) */
    Array01343a80<float> values80;
    unsigned count; /* +0x98: the number of keys */
};

/* derived names: the class whose vtable is at 0x16d6430 (five slots; stored
 * by FUN_011965f0 and FUN_01197560), over Object016d6408: the member at
 * +0x13e0 of Object016c1948. Slot 1 is its own (0x145ff50); slots 3 and 4
 * 0x1432050 and 0x1460300. Built in line by FUN_011965f0 from 0x1196e93:
 * Object016d5fd8's constructor over this file's part, the same constants
 * (0x1551840, 0x3f7eb852). */
class Object016d6430 : public Object016d6408 /* derived name */
{
  public:
    Object016d6430()
        : Object016d6408(7), unknown9c(0), unknowna0(0), scale(0.0f), unknowncc(1.0f), unknowne8(0)
    {
        valuesd0.resize(7);
        for (int i = 0; i < 7; ++i)
            valuesd0[i] = 0;
        current = 0;
        unknownc0 = 1;
        links.resize(1);
        unknown110 = 3;
        shortest = 0.999f;
        longest = 0.9f;
        softness = 0.05f;
        unknown120 = 0.935f;
        unknown124 = 0.995f;
    }

    /* slot 1, FUN_0145ff50 (leaf_0145ff50.cpp): key 1's rotation made frame60's
     * turned by the rotation of its frame `unknown9c`, then the keys taken
     * relative, keys 6 to 2 each to the one before, key 0 to key 1 and key 1 to
     * frame60, each stored as frame `index` of its set */
    virtual void toLocal(int index); /* derived name */
    /* slot 3, FUN_01432050 (leaf_01432050.cpp; one body for seven vtables):
     * frame `index` of the keys' sets posed under a frame */
    virtual void FUN_01432050(const Frame016c1128 &under, int index);
    virtual void FUN_01460300(); /* slot 4, not written */

    /* FUN_0145a9f0 (leaf_0145a9f0.cpp): the current link made from the keys'
     * frames; called by FUN_0119aa00 and FUN_011afd20 on the member at
     * +0x13e0 after its keys are placed */
    void FUN_0145a9f0(); /* derived name */

  protected:
    int unknown9c;                     /* +0x9c: in the base's tail padding */
    int unknowna0;                     /* +0xa0 */
    Array01343a80<Link01078df0> links; /* +0xa8: one */
    int unknownc0;                     /* +0xc0: 1 from the constructor */
    int current;                       /* +0xc4: the current link */
    float scale;                       /* +0xc8 */
    float unknowncc;                   /* +0xcc: 1.0 from the constructor */
    Array01343a80<int> valuesd0;       /* +0xd0: seven, cleared */
    int unknowne8;                     /* +0xe8: 0 from the constructor */
    Frame016c1128 framef0;             /* +0xf0 */
    int unknown110;                    /* +0x110: 3 from the constructor */
    float shortest;                    /* +0x114 */
    float longest;                     /* +0x118 */
    float softness;                    /* +0x11c */
    float unknown120;                  /* +0x120 */
    float unknown124;                  /* +0x124 */
};

/* derived name: func_011af640.cpp's frame entry (tlg_game_frames013fb310.h):
 * one element type per file, as the base holds one resize of them per file
 * (FUN_014613c0, instantiated there) */
struct FrameEntry011af640 : FrameEntry013fb310 { /* derived name */
};

/* derived names: the class whose vtable is at 0x16d6468 (the row of
 * config/vtables.derived.base.txt names it), over Object016d6408, its data
 * ending at +0x11c: Object016d6668's fields with func_011af640.cpp's frame
 * entry. Its constructor is held inlined by FUN_01458df0 (Track016d6468's,
 * func_011af640.cpp), which it ends in slot 10; its destructor FUN_014591d0
 * is not virtual: the blocks of the arrays at +0xf0 and +0xc8, then its
 * part's. The slots are not traced. */
class Object016d6468 : public Object016d6408 /* derived name */
{
  public:
    /* five keys, the frame at +0x60 made anew, the five values cleared (the
     * block reallocated through the owner its header names: `cmp ecx, 0xa`
     * at 0x1458f52), two records, then slot 10 (FUN_01467a30's form) */
    Object016d6468() : Object016d6408(5), unknownc0(0), unknownc4(0), unknown108(0.0f), unknown10c()
    {
        reinterpret_cast<FrameValue013fac20 &>(frame60) = FrameValue013fac20();
        valuesf0.resize(5);
        for (int i = 0; i < 5; ++i)
            valuesf0[i] = 0.0f;
        unknowne8 = 1;
        unknowne0 = 2;
        unknowne4 = 0;
        recordsc8.resize(2);
        unknown114 = 0.25f;
        unknown118 = 0.35f;
        FUN_014354b0();
    }

    ~Object016d6468();

    /* slot 3: the model kept at +0x8 and the int at +0x9c (FUN_014328e0,
     * leaf_014328e0.cpp, holds the body); the key function, defined in
     * func_011af640.cpp with the constructor */
    virtual void FUN_014328e0(FadeModel013d4610 *model, int value);
    virtual void FUN_014614c0(); /* slot 4, not written */
    virtual void FUN_01461cb0(); /* slot 5, not written */
    /* slot 6: the current record's second frame turned toward the target,
     * then its third and fourth frames the two given (func_011af640.cpp) */
    virtual void FUN_014622f0(const Frame016c1128 &target, const Frame016c1128 &next);
    /* slot 7, FUN_014624e0: FUN_013ff4e0's body
     * (Object016d5760's slot 7, func_0108cf60.cpp) */
    virtual void FUN_014624e0(const Frame016c1128 &target);
    /* slot 8: the empty FUN_001af750 again (folded by the linker); a second
     * virtual of its own, not traced */
    virtual void FUN_001af750(int);
    /* slot 9, FUN_01462f10: the frame between two about a pivot,
     * FUN_01401a00's body with unknown114 and unknown118 as its two factors
     * (written beside slot 5 in its file since round 1942C) */
    virtual Frame016c1128 FUN_01462f10(float t, const Frame016c1128 &from, const Frame016c1128 &to,
                                       const Float4A &pivot); /* derived name */
    /* slot 10 (FUN_014354b0's body), the constructor's last call */
    virtual void FUN_014354b0();
    virtual void FUN_01463470(); /* slot 11, not written */

    /* the side's frames taken from the skeleton's rest poses, the five
     * lengths, the chain placed and the current record set from it
     * (func_011af640.cpp; called by FUN_01198010 and FUN_01458a70) */
    void FUN_01459de0(int side);

  protected:
    int unknown9c;         /* +0x9c: in the part's tail padding; set by slot 3 */
    Frame016c1128 framea0; /* +0xa0 */
    int unknownc0;         /* +0xc0: 0 from the constructor */
    int unknownc4;         /* +0xc4: 0 from the constructor */
    Array01343a80<FrameEntry011af640> recordsc8; /* +0xc8: two (FUN_014613c0) */
    int unknowne0; /* +0xe0: 2 from the constructor (one qword store with +0xe4) */
    int unknowne4; /* +0xe4: 0 from the constructor; a record's index (`movsxd rax,
                    * dword [r8+0xe4]` then +0xc8's data at 0x145a236, FUN_01459de0) */
    int unknowne8; /* +0xe8: 1 from the constructor */
    /* +0xf0: five, cleared; floats (lengths stored by `vmovss [rcx+0x10]` at
     * 0x145a09d and summed by vaddss at 0x145a0ae, FUN_01459de0) */
    Array01343a80<float> valuesf0;
    float unknown108; /* +0x108: 0 from the constructor; a sum of two of the values */
    /* +0x10c: zeros from the constructor (one qword store at 0x1458ed2, the
     * float at +0x108 stored apart); written by vmovss: [0] by FUN_01459630
     * (0x1459916) and FUN_01459de0 (0x145a42d), [1] by FUN_01459de0 (0x145a0c1) */
    float unknown10c[2];
    float unknown114; /* +0x114: 0.25 from the constructor */
    float unknown118; /* +0x118: 0.35 from the constructor */
};

/* derived names: the two members FUN_011965f0 builds with FUN_01458df0
 * (0x1197467, 0x1197473): a class over Object016d6468 that adds no slot
 * (its vtable 0x16d6468's constant, merged, stored again after the part's
 * slot 10): the fields after its part, every frame set three frames long,
 * three records (Track016d6668's form, tlg_game_object016c1a48.h) */
class Track016d6468 : public Object016d6468 /* derived name */
{
  public:
    Track016d6468();

    /* called in turn by FUN_011af3f0: the frame it hangs from, its own as it is
     * and the one it goes to (0x145cd88 to 0x145cdb0 keep the first two at
     * +0x60 and +0xa0), then solved; not traced further */
    void FUN_0145cd60(const Frame016c1128 &root, const Frame016c1128 &current,
                      const Frame016c1128 &target); /* derived name */
    void FUN_0145d280();                            /* derived name */

  private:
    u8 unknown11c[0xc];
    void *unknown128[2]; /* +0x128 */
    u8 unknown138[0x8];
    Float4A unknown140; /* +0x140: VECTOR_W, lane by lane */
    Float4A unknown150; /* +0x150: VECTOR_W, lane by lane */
    Vec4 unknown160;    /* +0x160: VECTOR_W */
};

/* derived names: an entry of Object016d64d8's array at +0xc8, 0x70 bytes:
 * three frames and two floats cleared after them (one qword store); the
 * array's resize is FUN_011b06a0 (func_011af640.cpp), its count 2 from both
 * calls (FUN_01458a70's); the floats are the distances between the frames'
 * positions (FUN_01459630: 0x1459d45, 0x1459da2) */
struct FrameTriple011b06a0 { /* derived name */

    FrameTriple011b06a0() : distances() {}

    Frame016c1128 frames[3]; /* +0x0 */
    float distances[2];      /* +0x60 */
};

/* derived names: the class whose vtable is at 0x16d64d8 (the row of
 * config/vtables.derived.base.txt names it), over Object016d6408, laid out as
 * Object016d5eb8; its destructor FUN_01459400 is not virtual */
class Object016d64d8 : public Object016d6408 /* derived name */
{
  public:
    /* held in line by FUN_01458a70 (Track016d64d8's): five keys, the fields
     * cleared, the frame at +0x60 made anew, the five values cleared, the
     * two entries (FUN_011b06a0), the four floats, then slot 6 (Object016d6468's
     * constructor's form) */
    Object016d64d8()
        : Object016d6408(5), unknown9c(0), unknowna0(0), unknowna4(0), unknowna8(0), unknownac(0),
          unknownb0(VECTOR_W.v), unknownc0(0), unknownc4(0), unknown108()
    {
        reinterpret_cast<FrameValue013fac20 &>(frame60) = FrameValue013fac20();
        arrayf0.resize(5);
        for (int i = 0; i < 5; ++i)
            arrayf0[i] = 0.0f;
        unknowne8 = 1;
        unknowne0 = 2;
        unknowne4 = 0;
        entriesc8.resize(2);
        unknown110 = 0.98f;
        unknown114 = 0.992f;
        unknown118 = 0.25f;
        unknown11c = 0.35f;
        slot6();
    }

    ~Object016d64d8();

    /* slot 3: the model kept at +0x8 and the int at +0x9c (FUN_014328e0,
     * leaf_014328e0.cpp, holds the body); the key function, defined in
     * func_011af640.cpp with the constructor */
    virtual void FUN_014328e0(FadeModel013d4610 *model, int value);
    virtual void slot4(); /* derived name; not traced */
    /* slot 5, FUN_014607d0 (func_011af640.cpp): the frame between two about a pivot,
     * FUN_01401a00's body with unknown118 and unknown11c as its two factors */
    virtual Frame016c1128 slot5(float t, const Frame016c1128 &from, const Frame016c1128 &to,
                                const Float4A &pivot); /* derived name */
    virtual void slot6();                              /* derived name; not traced */
    virtual void slot7();                              /* derived name; not traced */

    /* the side's frames taken from the skeleton's rest poses, the five
     * lengths, the chain placed and the current entry set from it
     * (func_011af640.cpp; called twice by FUN_01198010) */
    void FUN_01459630(int side);

  protected:
    int unknown9c;                                /* +0x9c: in the part's tail padding */
    int unknowna0;                                /* +0xa0 */
    int unknowna4;                                /* +0xa4 */
    int unknowna8;                                /* +0xa8 */
    int unknownac;                                /* +0xac */
    Vec4 unknownb0;                               /* +0xb0: VECTOR_W from the constructor */
    int unknownc0;                                /* +0xc0 */
    int unknownc4;                                /* +0xc4 */
    Array01343a80<FrameTriple011b06a0> entriesc8; /* +0xc8: two (FUN_011b06a0) */
    int unknowne0; /* +0xe0: 2 from the constructor (one qword store with +0xe4) */
    int unknowne4; /* +0xe4: 0 from the constructor; the current entry's index
                    * (`movsxd rax, dword [r8+0xe4]` at 0x1459a96, FUN_01459630) */
    int unknowne8; /* +0xe8: 1 from the constructor */
    /* +0xf0: five, cleared; floats (the five lengths, FUN_01459630) */
    Array01343a80<float> arrayf0;
    /* +0x108: zeros from the constructor (one qword store, 0x1458b52); two
     * sums of the lengths (FUN_01459630: 0x1459903, 0x1459916) */
    float unknown108[2];
    float unknown110; /* +0x110: 0.98 from the constructor */
    float unknown114; /* +0x114: 0.992 from the constructor */
    float unknown118; /* +0x118: 0.25 from the constructor */
    float unknown11c; /* +0x11c: 0.35 from the constructor */
};

static_assert(sizeof(Object016d64d8) == 0x120, "Object016d64d8");

/* derived names: the two members FUN_011965f0 builds with FUN_01458a70
 * (0x119744f, 0x119745b): a class over Object016d64d8 that adds no slot
 * (its vtable 0x16d64d8's constant stored again after the part's slot 6),
 * Track016d6468's form: every frame set three frames long, the two entries
 * again */
class Track016d64d8 : public Object016d64d8 /* derived name */
{
  public:
    Track016d64d8();

    /* called in turn by FUN_011af3f0: the frame it hangs from, its own as it is
     * and a vector, its y dropped and the rest scaled into +0x140 (0x145acdb to
     * 0x145ad35), then solved; not traced further */
    void FUN_0145acb0(const Frame016c1128 &root, const Frame016c1128 &current,
                      const Float4A &movement); /* derived name */
    void FUN_0145b2f0();                        /* derived name */

  private:
    u8 unknown120[0x10];
    void *unknown130; /* +0x130: null from the constructor */
    u8 unknown138[0x8];
    Vec4 unknown140; /* +0x140: zero from the constructor */
};

/* derived names: the class whose vtable is at 0x16d65f0 (the row of
 * config/vtables.derived.base.txt names it; stored by FUN_011bd1d0), the part of
 * Object016d6668 and Object016d6618 that their destructors destroy after storing this vtable,
 * laid out as Object016d5e90. The slots are not traced. */
class Object016d65f0 /* derived name */
{
  public:
    /* FUN_0146dae0: each array made one element for each key, then every key
     * cleared (the file's own VECTOR_W) */
    explicit Object016d65f0(unsigned count);

    /* slot 0: the frame at +0x60 set from the argument (0x13e7660, the
     * body 65 vtables hold); the key function, defined in func_011c9570.cpp
     * with the constructor */
    virtual void FUN_013e7660(const Frame016c1128 &frame);
    /* slot 1, FUN_014695e0 (leaf_014695e0.cpp): Object016d4d28's toLocal, the
     * same bytes */
    virtual void toLocal(int index); /* derived name */
    virtual void FUN_001af750();     /* slot 2, not written */

    /* FUN_011c9c20 (leaf_011c9c20.cpp): every key's frame made from its local
     * one; called by FUN_011c30b0, FUN_01469880 and FUN_0146b990 */
    void placeKeys(const Frame016c1128 &frame); /* derived name */

  protected:
    FadeModel013d4610 *model;               /* +0x8: null from the constructor */
    Array01343a80<u32> values10;            /* +0x10: one for each key, cleared */
    Array01343a80<FrameSet00fda5c0> sets28; /* +0x28: one for each key (FUN_013e71b0) */
    Array01343a80<Frame016c1128> frames40;  /* +0x40: one for each key */
    u8 unknown58[0x8];
    Frame016c1128 frame60; /* +0x60 */
    /* +0x80: one for each key, cleared; floats: slot 7 of Object016d6668
     * multiplies by the fifth (`vmovss xmm0, [rax+0x10]` at 0x146fdc4) */
    Array01343a80<float> values80;
    unsigned count; /* +0x98: the number of keys */
};

/* derived names: 0x70 bytes, 16-byte aligned: three pairs of a vector set to
 * zero and one set to the unit's VECTOR_W, then a pointer cleared, by the
 * default constructor (Element01415ee0 of tlg_game_object0140dc00.h); the
 * elements of Object016d6618's array at +0xc8, their resize FUN_01467950 in
 * func_011c9570.cpp; not traced further. */
struct Element01467950 { /* derived name */

    Element01467950() : lengths() {}

    Frame016c1128 frame0;  /* +0x0 */
    Frame016c1128 frame20; /* +0x20 */
    Frame016c1128 frame40; /* +0x40 */
    float
        lengths[2]; /* +0x60: between the frames' positions, first to second and second to third */
};

/* derived name: func_011c9570.cpp's frame entry (tlg_game_frames013fb310.h):
 * one element type per file, as the base holds one resize of them per file
 * (FUN_01467c60, instantiated there) */
struct FrameEntry011c9570 : FrameEntry013fb310 { /* derived name */
};

/* derived name: func_011c9570.cpp's spring (tlg_game_frames013fb310.h): one
 * element type per file, as FrameEntry011c9570: the array's resize is in
 * line in the constructor and reads that file's own VECTOR_W (0x11bd9f7, the
 * constant at 0x5ad6980). No spring type is registered. */
struct Spring011c9570 : Spring01078df0 { /* derived name */
};

/* derived name: every frame set of a poser made `count` frames long,
 * defined in func_011c9570.cpp; the track classes over Object016d6618 and
 * Object016d6668 call it from their constructors (tlg_game_object016c1a48.h) */
void FUN_014677a0(FramePoser013fccf0 *self, int count); /* derived name */

/* derived names: the class whose vtable is at 0x16d6668 (the row of
 * config/vtables.derived.base.txt names it), over Object016d65f0, its data
 * ending at +0x11c: Object016d5c40's fields (tlg_game_object0140dc00.h)
 * with func_011c9570.cpp's frame entry. Its constructor is FUN_01467a30
 * (func_011c9570.cpp), which ends in slot 10; its destructor FUN_01467f40
 * is not virtual: the blocks of the arrays at +0xf0 and +0xc8, then its
 * part's. Slots 4, 5, 8, 10 and 11 are not traced. */
class Object016d6668 : public Object016d65f0 /* derived name */
{
  public:
    Object016d6668();
    ~Object016d6668();

    /* the current record set from the rest pose of the side
     * (func_011c9570.cpp): FUN_01459de0's body */
    void FUN_01468b50(int side);

    /* slot 3: the model kept at +0x8 and the int at +0x9c (FUN_014328e0,
     * leaf_014328e0.cpp, holds the body); the key function, defined in
     * func_011c9570.cpp with the constructor */
    virtual void FUN_014328e0(FadeModel013d4610 *model, int value);
    virtual void slot4(); /* derived name; not traced */
    virtual void slot5(); /* derived name; not traced */
    /* slot 6: the current entry's second frame turned toward the target,
     * then its third and fourth frames the two given (FUN_014622f0's body,
     * func_011af640.cpp) */
    virtual void FUN_0146f820(const Frame016c1128 &target, const Frame016c1128 &next);
    /* slot 7, FUN_0146fa10: FUN_013ff4e0's body
     * (Object016d5760's slot 7, func_0108cf60.cpp) */
    virtual void slot7(const Frame016c1128 &target); /* derived name */
    virtual void slot8();                            /* derived name; not traced */
    /* slot 9, FUN_01470440: the frame between two about a pivot,
     * FUN_01401a00's body with unknown114 and unknown118 as its two factors
     * (written beside slot 5 in its file since round 1942C) */
    virtual Frame016c1128 slot9(float t, const Frame016c1128 &from, const Frame016c1128 &to,
                                const Float4A &pivot); /* derived name */
    virtual void slot10(); /* derived name; the constructor's last call */
    virtual void slot11(); /* derived name; not traced */

  protected:
    int unknown9c;         /* +0x9c: in the part's tail padding; set by slot 3 */
    Frame016c1128 framea0; /* +0xa0 */
    int unknownc0;         /* +0xc0: 0 from the constructor */
    int unknownc4;         /* +0xc4: 0 from the constructor */
    Array01343a80<FrameEntry011c9570> entries; /* +0xc8: two (FUN_01467c60) */
    int unknowne0;                 /* +0xe0: 2 from the constructor (one qword store with +0xe4) */
    int unknowne4;                 /* +0xe4: 0 from the constructor; the current record */
    int unknowne8;                 /* +0xe8: 1 from the constructor */
    Array01343a80<float> valuesf0; /* +0xf0: five, cleared */
    float unknown108;              /* +0x108: 0 from the constructor */
    float
        unknown10c[2]; /* +0x10c: zeros from the constructor; a distance and a sum of the lengths */
    float unknown114;  /* +0x114: 0.25 from the constructor */
    float unknown118;  /* +0x118: 0.35 from the constructor */
};

/* derived names: the class whose vtable is at 0x16d6618 (the row of
 * config/vtables.derived.base.txt names it), over Object016d65f0, 0x120
 * bytes: Object016d5bf0's fields (tlg_game_object0140dc00.h) with
 * func_011c9570.cpp's element. Its constructor is FUN_01467570
 * (func_011c9570.cpp), which ends in slot 6; its destructor FUN_01468170
 * is not virtual: the blocks of the arrays at +0xf0 and +0xc8, then its
 * part's. Slots 6 and 7 are not traced. */
class Object016d6618 : public Object016d65f0 /* derived name */
{
  public:
    Object016d6618();
    ~Object016d6618();

    /* slot 3: the model kept at +0x8 and the int at +0x9c (FUN_014328e0,
     * leaf_014328e0.cpp, holds the body); the key function, defined in
     * func_011c9570.cpp with the constructor */
    virtual void FUN_014328e0(FadeModel013d4610 *model, int value);
    /* slot 4 (the vtable 0x16d6618 holds it at +0x30): the current record set
     * from the rest pose of the side (func_011c9570.cpp): FUN_01459630's body */
    virtual void FUN_014683a0(int side);
    /* slot 5, FUN_0146de00 (func_011c9570.cpp): the frame between two about a pivot,
     * FUN_01401a00's body with unknown110[2] and unknown110[3] as its two factors */
    virtual Frame016c1128 slot5(float t, const Frame016c1128 &from, const Frame016c1128 &to,
                                const Float4A &pivot); /* derived name */
    virtual void slot6(); /* derived name; the constructor's last call */
    virtual void slot7(); /* derived name; not traced */

  protected:
    int unknown9c;                            /* +0x9c: in the base's tail padding; 0 */
    Frame016c1128 framea0;                    /* +0xa0 */
    int unknownc0;                            /* +0xc0: 0 from the constructor */
    int unknownc4;                            /* +0xc4: 0 from the constructor */
    Array01343a80<Element01467950> recordsc8; /* +0xc8: two (FUN_01467950) */
    int unknowne0;                 /* +0xe0: 2 from the constructor (one qword store with +0xe4) */
    int unknowne4;                 /* +0xe4: 0 from the constructor; the current record */
    int unknowne8;                 /* +0xe8: 1 from the constructor */
    Array01343a80<float> valuesf0; /* +0xf0: five, cleared */
    float unknown108[2];           /* +0x108: zeros from the constructor; two sums of the lengths */
    float unknown110[4];           /* +0x110: 0.98, 0.992, 0.25, 0.35 */
};

/* derived names: the class whose vtable is at 0x16d65a8 (seven slots: slot 3
 * is FUN_01471260 and slot 4 FUN_01471440; stored by FUN_01467d60, its
 * constructor in func_011c9570.cpp, and FUN_011be310), over Object016d65f0:
 * that file's Object016d5668 (func_0108cf60.cpp); the members at +0xc40 and
 * +0xe50 of Object016c1a48, its destructor held inlined there (the vtable
 * stored, the block of the zero vectors at +0xb8 and the vector sets at
 * +0xa0 released, then the part's). The slots are not traced. */
class Object016d65a8 : public Object016d65f0 /* derived name */
{
  public:
    Object016d65a8();

    /* slot 3, FUN_01471260 (func_011c9570.cpp): the class's key function, so
     * that file emits the vtable */
    virtual void slot3(FadeModel013d4610 *model, int value, unsigned frames); /* derived name */
    /* slot 1, FUN_01470e00 (leaf_01470e00.cpp): Object016d5668's toLocal
     * (leaf_01404020.cpp), the same bytes, declared after the key function */
    virtual void toLocal(int index); /* derived name */
    /* slot 4, FUN_01471440 (func_011c9570.cpp): Object016d5668's slot 4 */
    virtual void slot4(int frame); /* derived name */
    virtual void slot5();          /* derived name; not traced */
    /* slot 6, FUN_014716f0 (func_011c9570.cpp): Object016d5668's slot 6 */
    virtual void slot6(int frame, int from, int to, float fraction); /* derived name */

  private:
    int unknown9c;                               /* +0x9c: in the base's tail padding */
    Array01343a80<VectorSet01404660> vectorSets; /* +0xa0: five */
    Array01343a80<ZeroVector013ef6b0> vectorsb8; /* +0xb8: five */
    Vec4 unknownd0;                              /* +0xd0: ones */
    Frame016c1128 framese0[4];                   /* +0xe0 */
};

/* derived names: a class over Object016d65f0 that adds no slot, its vtable
 * the part's constant, merged by the link stage (as Part016d5fb0): the
 * blocks at +0xa8, +0xc8, +0xe8 and +0x100, released last first, then the
 * part's. Built in line by FUN_011bd1d0 from 0x11bd683: Part016d5bc8's
 * constructor (tlg_game_object0140dc00.h) over this file's part, the same
 * constants. */
class Part016d65f0 : public Object016d65f0 /* derived name */
{
  public:
    Part016d65f0() : Object016d65f0(7), unknown9c(0), unknowna0(1.0f), unknowne0(0)
    {
        valuesc8.resize(7);
        valuese8.resize(7);
        values100.resize(7);
        current = 1;
        unknownc4 = 0;
        springs.resize(1);
        unknown118[0] = 0.45f;
        unknown118[1] = 0.55f;
        unknown118[2] = 0.94f;
        unknown118[3] = 0.55f;
        unknown128 = 0.45f;
        unknown12c = 1.05f;
        unknown130 = 3;
        unknown134 = 0.65f;
        unknown138 = 0.2f;
        unknown13c = 0.925f;
        setAngle(0, 60.0f);
        setAngle(1, 65.0f);
        setAngle(2, 65.0f);
        setAngle(3, 65.0f);
        setAngle(4, 65.0f);
        setAngle(5, 75.0f);
        setAngle(6, 85.0f);
        unknown178[0] = 135.0f;
        unknown178[1] = 125.0f;
        unknown178[2] = 125.0f;
        unknown178[3] = 125.0f;
        unknown178[4] = 125.0f;
        unknown178[5] = 135.0f;
        unknown178[6] = 150.0f;
        for (int i = 0; i < 7; ++i) {
            valuesc8[i] = 0;
            valuese8[i] = 0;
        }
    }

  protected:
    /* an angle in degrees and its cosine (Part016d5bc8::setAngle) */
    void setAngle(int i, float degrees) /* derived name */
    {
        angles[i] = degrees;
        cosines[i] = cosf(degrees * (3.14159265f / 180.0f));
    }

    int unknown9c;                         /* +0x9c: in the base's tail padding; 0 */
    float unknowna0;                       /* +0xa0: 1.0 from the constructor */
    Array01343a80<Spring011c9570> springs; /* +0xa8: one */
    int current;                           /* +0xc0: 1 from the constructor */
    int unknownc4;                         /* +0xc4: 0 from the constructor */
    Array01343a80<int> valuesc8;           /* +0xc8: seven, cleared */
    int unknowne0;                         /* +0xe0: 0 from the constructor */
    Array01343a80<int> valuese8;           /* +0xe8: seven, cleared */
    Array01343a80<float> values100;        /* +0x100: seven */
    float unknown118[4];                   /* +0x118: 0.45, 0.55, 0.94, 0.55 */
    float unknown128;                      /* +0x128: 0.45 */
    float unknown12c;                      /* +0x12c: 1.05 */
    int unknown130;                        /* +0x130: 3 */
    float unknown134;                      /* +0x134: 0.65 */
    float unknown138;                      /* +0x138: 0.2 */
    float unknown13c;                      /* +0x13c: 0.925 */
    float angles[7];                       /* +0x140: degrees */
    float cosines[7];                      /* +0x15c: their cosines */
    float unknown178[7];                   /* +0x178 */
};

/* derived names: the member at +0x430 of Object016c1a48: a class over
 * Part016d65f0 that adds no slot either (FUN_011be310 stores 0x16d6600 at
 * +0x430 three times: this class's vtable, Part016d65f0's and the part's,
 * one merged constant): a pointer and an int cleared and four arrays, the
 * elements not traced. Its destructor is held inlined: the blocks at
 * +0x1f0, +0x1d8, +0x1c0 and +0x1a8, then Part016d65f0's. */
class Whole016d65f0 : public Part016d65f0 /* derived name */
{
  public:
    Whole016d65f0() : unknown198(0), unknown1a0(0) {}

  private:
    void *unknown198;               /* +0x198: null from the constructor */
    int unknown1a0;                 /* +0x1a0: 0 from the constructor */
    Array01343a80<u8> arrays1a8[4]; /* +0x1a8 */
};

#endif
