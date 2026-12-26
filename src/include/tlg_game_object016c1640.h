/* src/include/tlg_game_object016c1640.h: the class whose vtable is at
 * 0x016c1640 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016C1640_H
#define TLG_GAME_OBJECT016C1640_H

#include <algorithm>
#include "tlg_game_array.h"
#include "tlg_game_block.h"
#include "tlg_game_fade013e7030.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object00c1b7f0.h"
#include "tlg_game_object0140dc00.h"
#include "tlg_game_axisturn00fdae80.h"
#include "tlg_game_frame.h"
#include "tlg_game_object016a8430.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_object016d4d28.h"
#include "tlg_game_object016cde08.h"
#include "tlg_game_vector00fdab40.h"
#include "tlg_math.h"

/* derived names: the base of the member at +0x470 of Object016c1640, whose
 * vtable is at 0x16d5e30 (config/vtables.derived.base.txt): Object016d59b0's
 * fields (tlg_game_object016c1520.h), the owner and the control, a vector
 * cleared, one from the unit's VECTOR_W, two more cleared, then the fade's
 * value, time, length (0.75) and restart (FUN_0110cc00's stores from +0x470
 * to +0x4dc). The slots are not traced. */
class Object016d5e30 /* derived name */
{
  public:
    Object016d5e30()
        : owner(0), control(0), unknown18(0), unknown20(_mm_setzero_ps()), unknown30(VECTOR_W.v),
          unknown40(), unknown50(), value(0.0f), time(0.0f), duration(0.75f), restarted(0)
    {
    }

    virtual void slot0(); /* derived name; not traced */
    virtual void slot1(); /* derived name; not traced */
    virtual void slot2(); /* derived name; not traced */
    virtual void slot3(); /* derived name; not traced */

    /* public: FUN_01114f30 reads the control's state (0x1114f5d) and the two vectors (0x1115795) */
    class Object016c1640
        *owner; /* +0x8: the instance: its +0x460, +0x1c0, +0x30c (0x1118b72 to 0x1118ceb) */
    FadeControl013e7030 *control; /* +0x10 */
    int unknown18;                /* +0x18 */
    Vec4 unknown20;               /* +0x20: cleared */
    Vec4 unknown30;               /* +0x30: VECTOR_W */
    Vector4 unknown40;            /* +0x40: cleared; a way (0x1117189) */
    Vector4 unknown50;            /* +0x50: cleared; the up of it (0x111701b) */
    float value;                  /* +0x60 */
    float time;                   /* +0x64 */
    float duration;               /* +0x68: 0.75 */
    int restarted;                /* +0x6c */
};

/* derived names: the class over it whose vtable is at 0x16d5d08 (four
 * slots: slots 0 and 1 those of Object016c0280, slots 2 and 3 FUN_0141ebc0
 * and FUN_0141e7f0; stored by FUN_0110cc00), the member at +0x470 of
 * Object016c1640: FUN_0110f120 stores its vtable, releases its blocks from
 * +0x1a8 down to +0x140, then its names at +0xc0 and +0x78 (0x110f8b7). Its
 * constructor clears the fields, sets eight factors to one, makes the first
 * array two long and the other four seven long and clears them (FUN_0110cc00
 * from 0x110d0d0). The slots and the rest are not traced. */
class Object016d5d08 : public Object016d5e30 /* derived name */
{
  public:
    Object016d5d08()
        : unknown70(0), unknown80(), unknowna0(0), unknownb0(), unknownc4(0), unknownc8(0.0f),
          unknowncc(), unknownfc(0.0f), unknown100(0.0f), unknown104(),
          factors120{1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f}, unknown158(0),
          unknown1c0(0.0f), unknown1c4(0), frame1c8(0), unknown1d0(0.0f), unknown1d4(0.0f),
          unknown1d8(0.0f)
    {
        values140.resize(2);
        values160.resize(7);
        values178.resize(7);
        values190.resize(7);
        values1a8.resize(7);
        for (int i = 0; i < 2; ++i)
            values140[i] = 0;
        for (int i = 0; i < 7; ++i) {
            values160[i] = 0;
            values178[i] = 0;
            values190[i] = 0;
            values1a8[i] = 0;
        }
    }

    virtual void slot2(); /* derived name; FUN_0141ebc0, not traced */
    virtual void slot3(); /* derived name; FUN_0141e7f0, not traced */

  private:
    void *unknown70; /* +0x70 */
    Name name78;     /* +0x78 */
    u8 unknown7c[0x4];
    Vec4 unknown80[2]; /* +0x80: cleared */
    int unknowna0;     /* +0xa0 */
    u8 unknowna4[0xc];
    int unknownb0[4]; /* +0xb0: cleared */
    Name namec0;      /* +0xc0 */

  public:
    int unknownc4; /* +0xc4: cleared; read by FUN_01114f30 (0x1117889), held against 1 (0x11248c5) */
    float unknownc8;   /* +0xc8: cleared; its square is left for the object at +0x460 (0x11248d3) */
    int unknowncc[12]; /* +0xcc: cleared */
    float unknownfc;   /* +0xfc: cleared; scales what the neck's bend leaves (0x1122871) */
    float
        unknown100; /* +0x100: cleared; a share of how far the neck's end is drawn back (0x111f8bd) */

  private:
    int unknown104[7];            /* +0x104: cleared */
    float factors120[8];          /* +0x120: one each */
    Array01343a80<int> values140; /* +0x140: two, cleared */
    void *unknown158;             /* +0x158 */
    Array01343a80<int> values160; /* +0x160: seven, cleared */
    Array01343a80<int> values178; /* +0x178: seven, cleared */
    Array01343a80<int> values190; /* +0x190: seven, cleared */
    Array01343a80<int> values1a8; /* +0x1a8: seven, cleared */
    float unknown1c0;             /* +0x1c0: a float (0x141ec22, 0x141ec55) */
    int unknown1c4;               /* +0x1c4: an int (0x141ec7b) */

  public:
    const Frame016c1128 *frame1c8; /* +0x1c8: null; read by FUN_01114f30 (0x1116d5b, 0x11178b9) */

    /* two shares, each drawn to its target step by step by FUN_01114f30 (0x1119362, 0x1119393) */
    float unknown1d0; /* +0x1d0: cleared */
    float unknown1d4; /* +0x1d4: cleared */

  private:
    float unknown1d8; /* +0x1d8: a float (0x141e9ac, 0x141e9e4) */
};

/* derived names: 0x100 bytes, five of them from +0x880 of Object016c1640: a
 * turn about the unit's VECTOR_Z, the half angle of a fan (60 degrees) and
 * its sine, then seven directions across the fan (from -60 to 60 degrees in
 * steps of 20, each turned, the middle one VECTOR_Z itself) with their sines
 * and cosines. Built cleared, the turn the unit's VECTOR_W. */
struct Fan016c1640 { /* derived name */

    Fan016c1640()
        : turn(VECTOR_W), angle(0.0f), sine(0.0f), unknown18(), sines(), cosines(), unknownc8(),
          unknownf0(_mm_setzero_ps())
    {
        for (int i = 0; i < 7; ++i)
            directions[i] = Float4A(0.0f, 0.0f, 0.0f, 0.0f);
    }

    /* the half angle in degrees and its sine */
    void setAngle(float degrees) /* derived name */
    {
        angle = degrees;
        sine = sinf(degrees * (3.14159265f / 180.0f));
    }

    /* defined in func_0113d440.cpp, the unit of the VECTOR_Z it reads */
    void setDirections(Vector4 &turn); /* derived name */

    Vector4 turn;          /* +0x0 */
    float angle;           /* +0x10: degrees */
    float sine;            /* +0x14 */
    int unknown18[2];      /* +0x18 */
    Float4A directions[7]; /* +0x20 */
    float sines[7];        /* +0x90 */
    float cosines[7];      /* +0xac */
    int unknownc8[7];      /* +0xc8 */
    u8 unknowne4[0xc];
    Vec4 unknownf0; /* +0xf0 */
};

/* derived names: the first part of the member at +0x650 of Object016c1640. FUN_01110010 sets one address, the holder's
 * member at +0x470, into four pointers of the member: +0x0, +0xb0, +0x140 and +0x220 (0x1110299 to 0x11102ae). The first
 * two are this part's: its clear of +0x90 goes behind the stores from +0xb0 to +0xdf (0x110d7ff to 0x110d824), so one
 * constructor makes both. What the fields are for is not traced. The constructor is defined in func_0113d440.cpp. */
struct Look016c1640 { /* derived name */
    Look016c1640();

    Object016d5d08 *source0; /* +0x0: derived name (0x1110299) */
    u8 unknown8[0x8];
    Vector4 unknown10; /* +0x10: cleared; written lane by lane (0x1117920) */
    Float4A unknown20; /* +0x20: VECTOR_X */
    Float4A unknown30; /* +0x30: VECTOR_X */
    float unknown40;   /* +0x40: read as a float (0x141f621, 0x141f971) */
    u8 unknown44[0xc];
    Vec4 unknown50;  /* +0x50: cleared */
    int unknown60;   /* +0x60 */
    int unknown64;   /* +0x64: 1 */
    int unknown68;   /* +0x68: 1 */
    int unknown6c;   /* +0x6c: 1 */
    Vec4 unknown70;  /* +0x70: cleared */
    float unknown80; /* +0x80: 0.75, set by Gaze016c1640 */
    u8 unknown84[0xc];
    Vec4 unknown90; /* +0x90: cleared */
    int unknowna0;  /* +0xa0 */
    u8 unknowna4[0xc];
    Object016d5d08 *sourceb0; /* +0xb0: derived name (0x11102a0) */
    int unknownb8;            /* +0xb8 */
    u8 unknownbc[0x4];
    Vec4 unknownc0[2]; /* +0xc0: cleared */
    Vec4 unknowne0;    /* +0xe0: VECTOR_W */
    int unknownf0;     /* +0xf0 */
    int unknownf4;     /* +0xf4 */
    int unknownf8;     /* +0xf8 */
    Float4 unknownfc;  /* +0xfc: 1, 1, 10, 2.4 */
    u8 unknown10c[0x4];
    int unknown110
        [12]; /* +0x110: cleared, with the next part's pointer (0x110d884, 0x110d88c); INFERRED as ints */
};

/* derived names: the four axes and the value at +0x1e0 of Object016d5cb0: each axis copied whole, then
 * reset(), as Element016d5cb0 is built (0x110e7a1 to 0x110e881, ahead of the clear of the holder's next field at
 * 0x110e88b); FUN_0141ea00 begins with the same five */
struct Axes016d5cb0 { /* derived name */

    Axes016d5cb0()
    {
        _mm_store_ps(&unknown0.x, VECTOR_W.v);
        _mm_store_ps(&unknown10.x, VECTOR_W.v);
        _mm_store_ps(&unknown20.x, _mm_setzero_ps());
        _mm_store_ps(&unknown30.x, _mm_setzero_ps());
        reset();
    }

    /* defined in func_0113d440.cpp, over that unit's VECTOR_X and VECTOR_W */
    void reset(); /* derived name */

    Float4A unknown0;  /* +0x0 */
    Float4A unknown10; /* +0x10 */
    Float4A unknown20; /* +0x20 */
    Float4A unknown30; /* +0x30 */
    float unknown40;   /* +0x40: a share eased over the neck's bend (0x1122879) */
};

/* derived names: the position and the rotation (32 bytes) an element of
 * Object016d5cb0's array points at; FUN_01435930 (func_0113d440.cpp) places
 * it again, its position, then its rotation */
struct Frame01435930 { /* derived name */

    /* a copy is the two vectors one after the other (two 16-byte moves at
     * 0x1435972 and at 0x1435a25, the other frame's address read once) */
    Frame01435930(const Frame01435930 &other)
    {
        position = other.position;
        rotation = other.rotation;
    }

    Frame01435930 &operator=(const Frame01435930 &other)
    {
        position = other.position;
        rotation = other.rotation;
        return *this;
    }

    Float4A position; /* +0x0 */
    Float4A rotation; /* +0x10 */
};

/* derived name: what every element's frame stands at the head of, the neck's root and the axes behind it (+0x1c0 and
 * +0x1e0 of Object016d5cb0: 0x111221c, 0x1112279) */
struct Root01435930 : Frame01435930 {
    Axes016d5cb0 axes; /* +0x20: its +0x40 the share the bends leave (0x1122a9e, 0x1122bed) */
};

/* derived names: 0x74 bytes, seven of them behind +0xf08 of Object016c1640, one for each of the neck's elements, whose
 * +0x20 points at it (0x1112260 to 0x111245e); the values from +0x1c on set by FUN_01110010, not written (0x1112508 to
 * 0x1112e88) */
struct Share01112260 { /* derived name */
    float unknown0
        [3]; /* +0x0: FUN_01124b60's, each from an array of its own (0x11277b4 to 0x11277dd) */
    float
        share; /* +0xc: derived name: 0 to 1: how much of the turn asked for the element makes (0x1117e27) */
    u8 unknown10[0x4];
    float
        bent; /* +0x14: derived name: 0 to 1: how much of what its limits let it the element is bent by (0x112273e) */
    u8 unknown18[0x4];
    float unknown1c[16]; /* +0x1c */
    u8 unknown5c[0x4];
    float unknown60[5]; /* +0x60: the first is read by FUN_01124b60 (0x11277f6) */
};

static_assert(sizeof(Share01112260) == 0x74, "Share01112260");

/* derived names: an element of Object016d5cb0's array at +0x1a8: 0x180
 * bytes, 16-byte aligned (FUN_0113e450, the array made 7 long, builds each
 * one and then sets it as reset() does). The members' widths and first values
 * are the constructor's stores (0x113e4ef to 0x113e5ea); the pointers' types
 * are not traced. */
struct Element016d5cb0 { /* derived name */

    /* the members in their order, each VECTOR_W one aligned store (as
     * Slot013cd320's, tlg_game_object00c1b7f0.h), then reset(), whose stores
     * follow (0x113e5f3 to 0x113e6bd); +0xc0, +0x134 and +0x170 are left as
     * they are */
    Element016d5cb0() : unknown0(0), unknown8(0), frame(0), unknown18(0), unknown20(0)
    {
        _mm_store_ps(&unknown70.x, VECTOR_W.v);
        unknown80 = Float4(120.0f, 120.0f, 120.0f, 120.0f);
        unknown90 = 0.0f;
        reach94 = 0.0f;
        _mm_store_ps(&unknowna0.x, VECTOR_W.v);
        _mm_store_ps(&unknownb0.x, VECTOR_W.v);
        _mm_store_ps(&unknownd0.x, VECTOR_W.v);
        _mm_store_ps(&unknowne0.x, VECTOR_W.v);
        _mm_store_ps(&unknownf0.x, VECTOR_W.v);
        _mm_store_ps(&unknown100.x, VECTOR_W.v);
        _mm_store_ps(&unknown110.x, VECTOR_W.v);
        _mm_store_ps(&unknown120.x, VECTOR_W.v);
        unknown130 = 0;
        _mm_store_ps(&unknown140.x, _mm_setzero_ps());
        unknown150 = _mm_setzero_ps();
        _mm_store_ps(&unknown160.x, _mm_setzero_ps());
        reset();
    }

    /* inlined in FUN_0113e450 and FUN_0141ea00 (func_0113d440.cpp, over
     * that unit's VECTOR_X and VECTOR_W) */
    void reset(); /* derived name */

    const Object016d5d08 *unknown0; /* +0x0: the neck's source198 (0x111220e, 0x1112244) */
    void *unknown8;                 /* +0x8 (0x111224e) */
    Root01435930 *frame; /* +0x10: placed again by FUN_01435930; the neck's +0x1c0 (0x1112279) */
    int unknown18;       /* +0x18: the element's place in the array (0x1112259, 0x11122a0) */
    Share01112260 *unknown20; /* +0x20: the instance's of the same place (0x111226e) */
    Frame016c1128 unknown30;  /* +0x30 (0x1428e57, 0x1428e63) */
    Frame016c1128 unknown50;  /* +0x50 (0x1428e71, 0x1428e7f) */
    Float4A unknown70;        /* +0x70: the turn FUN_01435930 takes without its flag */
    Float4 unknown80;         /* +0x80: 120 four times from the constructor (0x14296b5) */
    float unknown90;          /* +0x90: 0 from the constructor, one store with the next */
    float reach94;            /* +0x94: how far FUN_01435930 moves the frame along its x axis */
    Float4A unknowna0;        /* +0xa0 */
    Float4A unknownb0;        /* +0xb0 */
    float unknownc0;          /* +0xc0: one 32-bit move from the parameters (0x1115447) */
    u8 unknownc4[0xc];
    Float4A unknownd0;  /* +0xd0 */
    Float4A unknowne0;  /* +0xe0 (0x11228b1) */
    Float4A unknownf0;  /* +0xf0 (0x1112481) */
    Float4A unknown100; /* +0x100 */
    Float4A unknown110; /* +0x110 */
    Float4A unknown120; /* +0x120 */
    int unknown130;     /* +0x130 (0x11154c3) */
    u8 unknown134[0xc];
    Float4A unknown140; /* +0x140 */
    Vec4 unknown150;    /* +0x150 */
    Float4A unknown160; /* +0x160 */
    u8 unknown170[0x10];
};

static_assert(offsetof(Element016d5cb0, frame) == 0x10 &&
                  offsetof(Element016d5cb0, unknown70) == 0x70 &&
                  offsetof(Element016d5cb0, reach94) == 0x94 &&
                  offsetof(Element016d5cb0, unknownd0) == 0xd0 &&
                  offsetof(Element016d5cb0, unknown110) == 0x110 &&
                  offsetof(Element016d5cb0, unknown140) == 0x140 &&
                  sizeof(Element016d5cb0) == 0x180,
              "Element016d5cb0");

/* derived names: the class whose vtable is at 0x16d5cb0 (four slots, slot 3 0x1431a70 its own), over
 * Part016d5ce0: the member at +0xf40 of Object016c1640, its one user. One class to the end: FUN_0110cc00 stores its
 * vtable once, at 0x110e73f, ahead of the first field behind the part's (a class between would leave the later store,
 * behind 0x110e881). The fields cleared or set, the array made 7 long (FUN_0113e450), then nine fields set. Its
 * destructor is held inlined: the array's block at +0x1a8, then Part016d5ce0's. */
class Object016d5cb0 : public Part016d5ce0 /* derived name */
{
  public:
    Object016d5cb0()
        : source198(0), look1a0(0), unknown230(_mm_setzero_ps()), unknown300(),
          unknown350(VECTOR_W), unknown360(VECTOR_W.v), unknown370(VECTOR_W.v),
          unknown380(1.0f, 1.0f, 1.0f, 0.0f), unknown394(0), unknown398(0), unknown39c(0),
          unknown3f0(0), unknown400(), unknown420(_mm_setzero_ps())
    {
        elements.resize(7);
        unknown340 = Float4(2.0f, 45.0f, 0.1f, 1.5f);
        unknown350 = Vector4(-0.00072606053f, -0.002784724f, -0.29869977f, 0.9543428f);
        unknown3a8 = 0.2f;
        unknown3a0 = 0.0f;
        unknown3a4 = 0.0f;
        unknown400 = Vector4(0.815f, -0.045f, 0.0f, 1.0f);
        unknown410[0] = 0.0f;
        unknown410[1] = 0.0f;
        unknown410[2] = 0.0f;
        unknown420 = _mm_setzero_ps();
    }

    /* slot 3: each of the seven frame sets' frame set between two of its
     * frames, at seven steps from start to end (func_0113d440.cpp) */
    virtual void FUN_01431a70(int frame, int from, int to, float start, float end);

    /* FUN_0141ea00: the four axes set again and the value at +0x220
     * cleared, then each of the 7 elements reset */
    void FUN_0141ea00();

    /* derived names (leaf_010efa90.cpp): pose `pose` of the seven keys set from segments, the frames, the lengths and the
     * stretches with them: from a list handed over (FUN_0112bcd0 makes seven so, 0x11306c8, 0x11308f5), and from the neck's
     * own */
    void FUN_01431450(int pose, const Array05943280<Element016d5cb0> &segments);
    void FUN_014362f0(int pose);

  protected:
  public:
    /* null from the constructor, both read by FUN_01114f30: the first an object with the int at +0xc4
     * (0x11194a0), the second one with a source (0x1116d19) */
    const Object016d5d08 *source198; /* +0x198 */
    const Look016c1640 *look1a0;     /* +0x1a0 */

    /* +0x1a8: 7 long (FUN_0113e450); its lock 0x110e778; filled by FUN_01114f30 (0x11153d0) */
    Array01343a80<Element016d5cb0> elements;

    /* derived names: not written; called one after another by FUN_01114f30 (0x11194b3, 0x11194bb, 0x11194c3) */
    void FUN_014270b0();
    void FUN_01428de0();
    void FUN_0142c5b0();

    /* derived name (func_0113d440.cpp): the neck's own step, in line in FUN_01114f30 behind the command's (0x111d6c2 on) */
    void stepReach();
    void
    stepDrawnBack(); /* derived name (func_0113d440.cpp): the end of that step (0x111f99e on) */
    void
    bendToHeld(); /* derived name (func_0113d440.cpp): in line in FUN_01114f30 (0x1120fda on) */
    void drawToPose5(); /* derived name (func_0113d440.cpp): the same (0x1121e3f on) */
    void measureBend(); /* derived name (func_0113d440.cpp): the same (0x112228a on) */

    /* derived name: not written; the frames laid along the spring at `index`, INFERRED from its place (0x1121e2d) */
    void FUN_014369d0(int index);

    /* derived name (func_0113d440.cpp): how far a point is from the root of the last step (+0x230) */
    float fromRoot(const Float4A &point) const;

    /* derived names (func_0113d440.cpp): its frames 3, or frames handed over, added up from a root */
    void placeFrom(const Frame016c1128 &root);
    void placeAlong(const Array01343a80<Frame016c1128> &steps, const Frame016c1128 &root);

    /* public, as +0x230 is: FUN_01114f30 sets them (0x11193d5, 0x11193e7, 0x111947e) */
    /* +0x1c0: the root's, taken again ahead of the segments' placing (0x111abbc, 0x111abd8, 0x111ad8d) */
    Frame016c1128 frame1c0;
    Axes016d5cb0 axes1e0; /* +0x1e0 */
    Vec4 unknown230;      /* +0x230: zero from the constructor */

  public:
    Frame016c1128 frames240[6]; /* +0x240: the second read by FUN_0112bcd0 (0x112ddc6) */

  protected:
    Vec4 unknown300[4]; /* +0x300: zero from the constructor */
    Float4 unknown340;  /* +0x340: 2, 45, 0.1, 1.5 */
    Vector4 unknown350; /* +0x350: a turn */
    Vec4 unknown360;    /* +0x360: VECTOR_W from the constructor */
    Vec4 unknown370;    /* +0x370: VECTOR_W from the constructor */
    Float4 unknown380;  /* +0x380: 1, 1, 1, 0 */
    u8 unknown390[0x4];

  public:
    /* public, as +0x230 is: FUN_01114f30 leaves the first two and the third float at +0x410 for the holder */
    int unknown394;   /* +0x394: 0; read alone (0x112495e) */
    int unknown398;   /* +0x398: 0; read alone (0x112494a) */
    int unknown39c;   /* +0x39c: 0; a state (0x111e1e1, 0x1120fda) */
    float unknown3a0; /* +0x3a0: read as a float (0x111da97, 0x111e48e) */
    float
        unknown3a4; /* +0x3a4: the value before the last step, FUN_0113f4e0's `previous` (0x111e479) */
    float unknown3a8;           /* +0x3a8: 0.2 */
    Frame016c1128 frames3b0[2]; /* +0x3b0 */
    int unknown3f0;             /* +0x3f0 */
    Vector4 unknown400;         /* +0x400: cleared whole (0x110e9c7), then 0.815, -0.045, 0, 1 */
    float unknown410
        [3]; /* +0x410: how far the end is drawn back, and what is kept with it (0x111f7e4 to 0x111f831) */
    Vec4 unknown420; /* +0x420: zero */
};

/* derived name: the first four values of Reach016c1640. INFERRED from two stores: FUN_0110cc00 writes these four and the
 * four behind them as two 16-byte stores (0x110d8ea, 0x110d8fa). Eight floats set alike are one store of 32 bytes where
 * the vectoriser has them in one block and are cut inside the first four here (29 stores stand ahead of them); a Float4
 * copied from a constant is four integers there, a chain of its own, as FLOAT4_ONE in Object016cbbf8's constructor
 * (tlg_game_base016cbbf8.h). Which of the two groups is the copy is not shown. */
static const Float4Data REACH_RANGE = {6.0f, 40.0f, 30.0f, 10.0f};

/* derived names: the part at +0x140 of the member: its fields cleared or one, then its tuning values and its last two
 * fields set in the constructor's body (0x110d8ea to 0x110d920, behind the clear at 0x110d8e2). */
struct Reach016c1640 { /* derived name */

    Reach016c1640()
        : source(0), unknown10(), unknown48(1), unknown4c(1.0f), unknown78(0), unknown7c(0),
          unknown80(0), unknown84(1.0f), unknown88(1.0f), unknown90(_mm_setzero_ps()), unknownb0()
    {
        unknown50 = REACH_RANGE;
        unknown60 = Float4(6.0f, 6.0f, 12.0f, 20.0f);
        unknown70 = 10.0f;
        unknown74 = 0.5f;
        unknownd0 = 0;
        unknownd4 = 0;
    }

    Object016d5d08 *source; /* +0x0: derived name (0x11102a7) */
    u8 unknown8[0x8];       /* +0x8: not written */
    int unknown10[14];      /* +0x10: cleared, 56 bytes (0x110d874, 0x110d87c) */
    int unknown48;          /* +0x48: 1 */
    float unknown4c;        /* +0x4c: 1 */
    Float4 unknown50;       /* +0x50: 6, 40, 30, 10 */
    Float4 unknown60;       /* +0x60: 6, 6, 12, 20 */
    float unknown70;        /* +0x70: 10 */
    float unknown74;        /* +0x74: 0.5 */
    int unknown78;          /* +0x78 */
    int unknown7c;          /* +0x7c */
    int unknown80;          /* +0x80 */
    float unknown84;        /* +0x84: 1 */
    float unknown88;        /* +0x88: 1 */
    u8 unknown8c[0x4];
    Vec4 unknown90; /* +0x90: cleared */
    u8 unknowna0[0x10];
    Vec4 unknownb0[2]; /* +0xb0: cleared */
    int unknownd0;     /* +0xd0 */
    int unknownd4;     /* +0xd4 */
    u8 unknownd8[0x8];
};

/* derived names: the two parts and the fields from +0x220 behind them: five fans turned 0, 45, 90, 135 and 180 degrees about the
 * unit's VECTOR_Z (FUN_0110cc00 from 0x110d92a to the loop at 0x110db20). The constructor is defined in
 * func_0113d440.cpp. */
struct Sight016c1640 { /* derived name */
    Sight016c1640();

    Look016c1640 look;         /* +0x0: derived name */
    Reach016c1640 reach;       /* +0x140: derived name */
    Object016d5d08 *source220; /* +0x220: derived name (0x11102ae) */
    u8 unknown228[0x8];
    Fan016c1640 fans[5]; /* +0x230 */
    Vec4 unknown730;     /* +0x730: cleared */
    Vector4 unknown740;  /* +0x740: VECTOR_W; a turn (0x1118067) */
    Vec4 unknown750;     /* +0x750: VECTOR_W */
    void *unknown760;    /* +0x760 */
    u8 unknown768[0x8];
    int unknown770[8]; /* +0x770: cleared */
    Float4A
        unknown790;    /* +0x790: cleared; turned by +0x740 at each step (0x1118089 to 0x11180a4) */
    int unknown7a0[2]; /* +0x7a0: cleared */
    u8 unknown7a8[0x8];
    float unknown7b0; /* +0x7b0: 60 */
    float unknown7b4; /* +0x7b4: 18 */
    u8 unknown7b8[0x8];
};

/* derived names: the member at +0x650 of Object016c1640: more fields cleared,
 * then the tuning values set, the first at +0x80 of the part (FUN_0110cc00
 * from 0x110dfff) */
struct Gaze016c1640 : Sight016c1640 { /* derived name */

    Gaze016c1640()
        : points7c0(), unknown820(), unknown840(0), unknown850(), unknown870(0), unknown87c(),
          unknown888(0), unknown88c()
    {
        look.unknown80 = 0.75f;
        unknown7f0 = 2.5f;
        unknown7f4[0] = 8.0f;
        unknown7f4[1] = 2.65f;
        unknown7f4[2] = 4.72f;
        unknown7f4[3] = 1.4f;
        unknown7f4[4] = 4.0f;
        unknown7f4[5] = 2.68f;
        unknown7f4[6] = 5.16f;
        unknown7f4[7] = 2.0f;
        unknown814 = 6.0f;
        unknown874 = 5.0f;
        unknown844 = 1.6f;
        unknown878 = 1.5f;
    }

    Float4Data points7c0[3]; /* +0x7c0: cleared; points ahead (0x1117b70 to 0x1117b84) */
    float unknown7f0;        /* +0x7f0: 2.5 */
    float unknown7f4[8];     /* +0x7f4 */
    float unknown814;        /* +0x814: 6 */
    u8 unknown818[0x8];
    int unknown820[8]; /* +0x820: cleared */
    int unknown840;    /* +0x840 */
    float unknown844;  /* +0x844: 1.6 */
    u8 unknown848[0x8];
    int unknown850[8]; /* +0x850: cleared */
    int unknown870;    /* +0x870 */
    float unknown874;  /* +0x874: 5 */
    float unknown878;  /* +0x878: 1.5 */
    int unknown87c[3]; /* +0x87c: cleared */
    int unknown888;    /* +0x888: cleared; an int read alone (0x1124972) */
    int unknown88c[2]; /* +0x88c: cleared; INFERRED as ints */
};

/* derived names: the member at +0x1370 of Object016c1640: a class over
 * Object016d5d38 that adds no slot (its vtable the same constant, merged:
 * FUN_0110cc00 stores 0x16d5d48 twice, 0x110ea70 and 0x110ed4a): five
 * pointers cleared, a vector and a frame, two points from the unit's
 * VECTOR_W, two factors and eight ints cleared, then the points set again
 * and the two ints made 0 and 2 (Track016d5b90's form,
 * tlg_game_object016c15c0.h) */
struct Rig0113d440;

class Track016d5d38 : public Object016d5d38 /* derived name */
{
  public:
    Track016d5d38()
        : source128(0), look130(0), neck138(0), unknown180(VECTOR_W), unknown190(VECTOR_W),
          spread1a8(), shares1b8(0), rig(0)
    {
        unknown1a0 = 6.0f;
        unknown1a4 = 30.0f;
        unknown190.floats() = Float4A(VECTOR_W);
        unknown180 = unknown190;
        unknown9c = 0;
        unknowna0 = 2;
    }

    /* derived names (func_0113d440.cpp): the track's own steps, in line in FUN_01114f30 (0x11158c5, 0x1115bd6, 0x11181cd on) */
    void placeLink();
    void placeWay();
    void turnHead();

    /* public: FUN_01114f30 writes them (0x11157b9, 0x111607f to 0x11160db) */
    const Object016d5d08 *
        source128; /* +0x128: null from the constructor, as the next two; its control's step (0x11189ba) */
    const Look016c1640 *look130;   /* +0x130: derived name (0x11181e6) */
    const Object016d5cb0 *neck138; /* +0x138: derived name (0x1118229, 0x11182f8) */
    Frame016c1128 frame140;        /* +0x140: on the way from key 2 to key 6 */
    Frame016c1128 frame160;        /* +0x160 */
    Vector4 unknown180;            /* +0x180: whole from the constructor (0x110ed9a) */
    Vector4 unknown190;            /* +0x190: whole, then lane by lane (0x110edaa, 0x110edd6) */
    float unknown1a0;              /* +0x1a0: 6 */
    float unknown1a4;              /* +0x1a4: 30 */
    /* +0x1a8: cleared; derived name: how far keys 3 to 5 lie off the way from key 2 to key 6, along the
     * y axis of frame140 (up, down) and along its z axis (down, up) (0x11162cb to 0x1116304) */
    float spread1a8[4];
    /* +0x1b8: cleared; the first element's two floats behind its first (0x1118980, 0x11189c1): INFERRED as the shares */
    const Array01343a80<Share01112260> *shares1b8;
    Rig0113d440 *rig; /* +0x1c0: the owner's at +0x1a00 (0x11157b9) */
};

/* derived names: the object at +0x458 of Object016c1640, whose counted
 * reference at +0x1e0 the command's destructor empties (FUN_0112a9b0) */
struct Holder0112a9b0 { /* derived name */
    u8 unknown0[0x1e0];
    AtomicRef0045c470<Object016b9108> ref1e0; /* +0x1e0 */
    u8 unknown1e8[0x2c0];
    /* set by FUN_01114f30 (0x1124951, 0x1124965, 0x1124979, 0x1124994) */
    int unknown4a8; /* +0x4a8 */
    int unknown4ac; /* +0x4ac */
    int unknown4b0; /* +0x4b0 */
    u8 unknown4b4[0x50];
    int unknown504; /* +0x504: 0 or 1 */
};

class Object016c1640;

/* derived name: the object at +0x10 of the next, its class not traced */
struct Object0112d76c {
    u8 unknown0[0x8];
    int unknown8; /* +0x8: set, the command's +0x1974 is cleared (0x1130952) */
    u8 unknownc[0x8];
    float step14; /* +0x14: the step of FUN_0113e290's walk (0x112d777) */
};

/* derived names: an object whose int at +0xcc sets a bit of the head's command (0x112bd5a), with the point the head
 * stands at (0x112ce61: one unaligned load of 16 bytes) */
struct Object0112bd56 { /* derived name */
    u8 unknown0[0x8];
    const Object016c1640
        *owner; /* +0x8: the instance: its +0x194, +0x1cc, +0x1d5 (0x111c8b2 to 0x111ca64) */
    Object0112d76c *unknown10; /* +0x10 (0x112d76c) */
    u8 unknown18[0x8];
    Float4Data position20; /* +0x20 */
    Float4A rotation30;    /* +0x30: its y axis is held against the neck's way (0x112e769) */
    u8 unknown40[0x2c];
    int unknown6c; /* +0x6c: what is followed is taken at once (0x112d582, 0x112d752) */
    u8 unknown70[0x10];
    Float4Data
        position80; /* +0x80: the parent's distance is taken from it (0x112d7aa to 0x112d7ca) */
    u8 unknown90[0x38];
    float unknownc8; /* +0xc8: its square scales the ratios of the neck and the head (0x112cbaa) */
    int unknowncc;   /* +0xcc */
    u8 unknownd0[0x2c];
    float
        unknownfc; /* +0xfc: how far the keys' pose 1 goes over to their pose 7 (0x111d151, 0x111d1a8) */
    u8 unknown100[0xc];
    float
        parentRatio; /* +0x10c: derived name: held against the registered parentValidRatio (0x112d84d) */
};

/* derived names: what the object below holds for each of the bird's seven neck elements, 0xb0 bytes
 * each (FUN_01114f30's walk of seven, 0x11153d0 to 0x1115555, and the seven after it) */
struct Element011153d0 {
    float reach; /* +0x0: the element's +0x94 (0x11153e6) */
    u8 unknown4[0xc];
    Float4A unknown10; /* +0x10: the element's +0xa0 (0x1115401) */
    Float4A unknown20; /* +0x20: its +0xb0 (0x1115420) */
    float unknown30;   /* +0x30: its +0xc0 (0x111543f) */
    u8 unknown34[0xc];
    Float4A unknown40; /* +0x40: turned by +0x10 for a frame of its own (0x111557b) */
    Float4A unknown50; /* +0x50: the element's +0xd0 (0x111545a) */
    Float4A unknown60; /* +0x60: its +0xe0 (0x11154d6) */
    u8 unknown70[0x10];
    Float4Data unknown80; /* +0x80: its +0x80 (0x1115479 to 0x11154a8) */
    float unknown90;      /* +0x90: its +0x90 (0x11154bb) */
    u8 unknown94[0x1c];
};

/* derived names: a ray's end about the bird's root, 0x30 bytes, thirteen rows of ten (0x111eaee to 0x111eb0e, 0x111f42e,
 * 0x111f44e) */
struct Probe0111eaee {
    int hit; /* +0x0 */
    u8 unknown4[0xc];
    Float4A way; /* +0x10 */
    u8 unknown20[0x4];
    float length; /* +0x24 */
    u8 unknown28[0x8];
};

/* derived name: the object an instance holds at +0x460, its class not traced */
struct Object0112cbb2 {
    u8 unknown0[0x4];
    int unknown4; /* +0x4: a state: 21 and 18 are told apart (0x1132d53, 0x1132d58) */
    u8 unknown8[0x24];
    int unknown2c; /* +0x2c (0x112cbf4) */
    u8 unknown30[0x1d60];
    float unknown1d90; /* +0x1d90: scales the neck's ratio (0x112cbcb) */
    u8 unknown1d94[0x34];
    float unknown1dc8; /* +0x1dc8: scales the head's (0x112cbd3) */
    u8 unknown1dcc[0x29c];
    float unknown2068; /* +0x2068: scales the share of the followed pose (0x1132d69) */
    u8 unknown206c[0x34];
    Frame016c1128 frame20a0; /* +0x20a0: where the head is asked to be (0x1119632, 0x1119643) */
    u8 unknown20c0[0x20];
    float unknown20e0; /* +0x20e0: the turn of the head's place in degrees (0x112f062, 0x112f0c9) */
    float unknown20e4; /* +0x20e4: the command's +0x1a60 (0x112ebb6) */
    float unknown20e8; /* +0x20e8: the pivot set's neckBoneLenMin (0x112f130) */
    float unknown20ec; /* +0x20ec: its neckBoneLenMax (0x112f13f) */
    u8 unknown20f0[0x20];
    /* the four set by FUN_01114f30 (0x11248e7, 0x11248ff, 0x112491f, 0x112493d) */
    Float4A unknown2110; /* +0x2110: the gaze's way */
    u8 unknown2120[0x4];
    float unknown2124; /* +0x2124 */
    u8 unknown2128[0x4];
    float unknown212c; /* +0x212c: not over 1 */
    float unknown2130; /* +0x2130 */
    u8 unknown2134[0xc];
    Float4Data
        unknown2140; /* +0x2140: a way: read lane by lane (0x111d761 to 0x111d7d1) and whole (0x111e72d) */
    u8 unknown2150[0xe4];
    float
        unknown2234; /* +0x2234: a height the neck's point is held against (0x111d751, 0x111da3d) */
    u8 unknown2238[0x4];
    float unknown223c; /* +0x223c: that height's share is whole up to here (0x111d784) */
    float unknown2240; /* +0x2240: and nothing from here on (0x111d79e) */
    u8 unknown2244[0xc];
    Probe0111eaee probes2250[13][10]; /* +0x2250 (0x111e87f, 0x111f42e to 0x111f459) */
    Frame016c1128
        frame3ab0; /* +0x3ab0: what the neck's point is aimed from (0x111daee, 0x111daff) */
    u8 unknown3ad0[0x10];
    Float4A unknown3ae0; /* +0x3ae0: a place under the neck's frame (0x111d7f7) */
    Float4A unknown3af0; /* +0x3af0: its rotation, in degrees (0x111d7ff) */
    u8 unknown3b00[0x5c];
    /* +0x3b5c: the half axes of an ellipsoid: x ahead and behind, z, y up and down (0x111d9c1 to 0x111d9f0) */
    float unknown3b5c;
    float unknown3b60;
    float unknown3b64;
    float unknown3b68;
    float unknown3b6c;
    u8 unknown3b70[0x24];
    float
        unknown3b94; /* +0x3b94: with +0x3bac, how much of the neck's own step is made (0x111d726, 0x111e4fe) */
    u8 unknown3b98[0x8];
    int unknown3ba0;   /* +0x3ba0: 1 where the probes are asked (0x111e0e0) */
    float unknown3ba4; /* +0x3ba4 (0x112da56) */
    u8 unknown3ba8[0x4];
    float unknown3bac; /* +0x3bac (0x111d72e, 0x111e506) */
    u8 unknown3bb0[0x30];
    float unknown3be0; /* +0x3be0 (0x112da5e) */
    u8 unknown3be4[0x680c];
    Element011153d0 elementsa3f0[7]; /* +0xa3f0 */
    u8 unknowna8c0[0x8];
    float unknowna8c8; /* +0xa8c8: how far the neck's turns are held back (0x1122a82, 0x1122bc5) */
};

/* derived names: a value that follows a target step by step: the way it made in the last step and the way left to the
 * target, scaled by the registered blendBaseRatioAmp and blendBaseRatioFric, no faster than a speed where one is given.
 * Two of them in a row (0x112db81 to 0x112dc3c, 0x112dc54 to 0x112dd12) */
struct Follow0112db81 {
    float value;  /* +0x0 */
    float target; /* +0x4 */
    float last;   /* +0x8: the value ahead of the last step */
    float amp;    /* +0xc */
    float fric;   /* +0x10 */
    float maxVel; /* +0x14: under 0 for no limit */

    /* nothing handed back: the base holds this body in line alone (0x112dba8 to 0x112dc3c, 0x112dc4c to 0x112dd12)
     * and no byte of it shows a return value; the caller reads `value` behind it */
    void step(float time)
    {
        if (time < 1e-10f)
            return;
        const float moved = value - last;
        float move = ((target - value - moved) / time * (time * time * amp) + moved) * fric;
        last = value;
        if (maxVel >= 0.0f)
            move = copySign00fdae80(std::min(fabsf(move), maxVel * time), move);
        value += move;
    }

    /* at rest at 0 (0x112dd2d to 0x112dd4e: both in this order) */
    void reset()
    {
        last = 0.0f;
        value = 0.0f;
    }
};

/* derived names: a value drawn to a target by a spring that does not swing over: the step's end solved for ahead of it,
 * the divisor the square of 1 and the gain by the time, no faster than a speed where one is given (0x1132f58 to
 * 0x1132fe1) */
struct Spring0112196c {
    float value;    /* +0x0 */
    float target;   /* +0x4 */
    float velocity; /* +0x8 */
    float gain;     /* +0xc */
    float maxVel;   /* +0x10: under 0 for no limit */

    void step(float time)
    {
        const float scaled = gain * time;
        velocity =
            (velocity + scaled * (gain * (target - value))) / ((1.0f + scaled) * (1.0f + scaled));
        if (maxVel >= 0.0f)
            velocity = copySign00fdae80(std::min(fabsf(velocity), maxVel), velocity);
        value += velocity * time;
    }
};

/* derived names: the member at +0x1ac0 of Object016c1640 (its last field read is the float at +0x1a80),
 * whose destructor FUN_0112a9b0 passes the name "BirdHead_Command" to
 * FUN_00c89a10, empties the owner's reference and then releases its
 * members: five arrays and a counted reference. Their elements and the rest
 * are not traced. */
class Command016c1640 /* derived name */
{
  public:
    Command016c1640(); /* FUN_01129d60, called by FUN_0110cc00 at +0x1ac0; not written */
    ~Command016c1640();

    void FUN_011331c0(); /* derived name: not written; called by FUN_0112bcd0 (0x112cb9e) */
    void FUN_0113d0f0(
        Frame016c1128 *frames); /* derived name: not written; called by FUN_0112bcd0 (0x1132a12) */
    void FUN_0112bcd0(
        float timeStep); /* derived name (func_0113d440.cpp): called by FUN_01114f30 (0x1119602) */
    void
    followTarget(); /* derived name: the last part but one of FUN_0112bcd0, in line there (0x1130933 to 0x1133162) */
    void
    drawToAsked(); /* derived name: in line in FUN_01114f30 behind FUN_0112bcd0 (0x1119607 on) */
    void drawRotationToAsked(const Float4A &asked); /* derived name: a part of it */
    void
    poseToAsked(); /* derived name: in line in FUN_01114f30 behind the neck's root (0x111d0d9 on) */
    void layNeckToAsked(Object016d5cb0 &neck,
                        const Frame016c1128 &asked); /* derived name: a part of it */
    /* derived names: parts of FUN_0112bcd0, in line there, INFERRED (0x112cba3 to 0x112e734, 0x112e735 to 0x1130656) */
    void placeHead();
    void layNeck();
    void
    neckToChain(); /* derived name: a part of FUN_0112bcd0, in line there (0x113065c to 0x113092e) */
    /* derived name (leaf_0112ac60.cpp): its script function */
    static int FUN_0112ac60(lua_State *state);

  private:
    /* derived names (leaf_0112ac60.cpp): the commands the script function runs on the first instance */
    int addPivot(lua_State *state);
    int deletePivot(lua_State *state);
    int checkPivotSet(lua_State *state);

    Object016c1640
        *owner; /* +0x0: the instance that holds it (its registered Status at 0x112bd3d) */
  public:
    Object013cd320 *unknown8; /* +0x8: the owner's second base, at +0x40 (0x11195ec) */

  private:
    Object016d5cb0
        *unknown10; /* +0x10: the neck's chain (0x112de61): handed to FUN_01431450 (0x11308f1) */
    Object0112bd56 *unknown18; /* +0x18 */
    u8 unknown20[0x8];
    Object016cde08 *pivotSet; /* +0x28: the set in use (0x112bd86, 0x112be28) */
    u8 unknown30[0x470];
    Float4A point4a0; /* +0x4a0: the neck support looks at it with 4 in its aiStatus (0x112c779) */
    u8 unknown4b0[0x210];
    Float4A point6c0; /* +0x6c0: less the next, the way moved (0x112cd92 to 0x112cde6) */
    u8 unknown6d0[0x790];
    Float4A pointe60; /* +0xe60: the head's place is drawn to it by the neck's ratio (0x112dfd6) */
    Float4A rotatione70; /* +0xe70: handed to FUN_013439c0 behind the place's, undone (0x112e049) */
    u8 unknowne80[0x558];
    /* +0x13d8 (0x112cbb9): INFERRED the condor: a counted reference at its +0x5d8 (0x112cc01) to an object with a
     * direction at +0x2c0 (0x112cced), the condor's registered "DetailPath" and that class's BaseDir */
    Object016a8430 *condor13d8;
    float timeStep; /* +0x13e0 (0x112bd13) */
    float rate;     /* +0x13e4: 1 / timeStep (0x112bd1f) */
    u8 unknown13e8[0x8];

  public:
    float unknown13f0; /* +0x13f0: held against 0.6 (0x1118ba4) */

  private:
    u8 unknown13f4[0xc];
    Float4A point1400;    /* +0x1400: the head's place, drawn to +0xe60 (0x112e012) */
    Float4A rotation1410; /* +0x1410: the head's rotation, turned by its ratio (0x112e711) */
    u8 unknown1420[0x20];
    Vector4Loop
        point1440; /* +0x1440: drawn to the place the parameters ask for (0x11197cb, 0x1119826) */
    Vector4Loop rotation1450; /* +0x1450: and to its rotation (0x11197d6) */
    Frame016c1128 frame1460;  /* +0x1460 (0x112d7da, 0x112d7eb) */
    u8 unknown1480[0x10];
    Float4A rotation1490; /* +0x1490: half the turn of the last step (0x112e722) */
    Float4A
        rotation14a0;  /* +0x14a0: the rotation of the head's place at the last step (0x112e72c) */
    int unknown14b0;   /* +0x14b0: the last frame of +0x14e8's (0x112f25e, 0x112f3b7) */
    float unknown14b4; /* +0x14b4: the step from one frame to the next on the curve (0x112f3ae) */
    Array05943280<int> array14b8; /* +0x14b8: elements not traced */
    Array05943280<int> array14d0; /* +0x14d0: elements not traced */
    /* +0x14e8: the neck's frames, an array another object holds: its data read again behind each call (0x112e7c2,
     * 0x112f38d, 0x112f9e3) in steps of 0x20 bytes (0x112f3aa), its count at +8 (0x112ff24); indexed by an int, the
     * array's at(): the counters are sign-extended (0x112f3b7, 0x112f944, 0x112fac4, 0x112fbbf, 0x1130641). Who fills
     * it is not read */
    Array05943280<Frame016c1128> *frames14e8;
    u8 unknown14f0[0x10];
    /* +0x1500: a frame for each bone of the skeleton, 0x20 bytes each (0x11308bf to 0x11308d2) */
    Array05943280<Frame016c1128> array1500;
    u8 unknown1518[0x28];
    Float4A point1540;    /* +0x1540 (0x112cdb8, 0x112cdca, 0x112cde6) */
    Float4A rotation1550; /* +0x1550: turns VECTOR_Z for the neck support (0x112c716) */
    u8 unknown1560[0x2f4];
    float
        parentTime; /* +0x1854: derived name: the time the parent stays valid, from parentValidTime (0x112d87b) */
    u8 unknown1858[0x18];
    Follow0112db81 neckRatio; /* +0x1870: derived name */
    Follow0112db81 headRatio; /* +0x1888: derived name */
    Follow0112db81
        askedShare; /* +0x18a0: derived name: how far the keys' pose 1 goes over to their pose 0 (0x111d338 to 0x111d439) */
    u8 unknown18b8[0x28];
    int unknown18e0; /* +0x18e0: cleared, its value kept in the next (0x112bd27 to 0x112bd33) */
    int unknown18e4; /* +0x18e4: +0x18e0 as the last call left it */
    Ref00503fb0<Object016b9108> ref18e8; /* +0x18e8 */
    /* the chain's segments as they are left and as they are to be, 0x180 bytes each (0x1131199, 0x11311d2, 0x1131214) */
    Array05943280<Element016d5cb0> segments18f0; /* +0x18f0: derived name */
    Array05943280<Element016d5cb0> segments1908; /* +0x1908: derived name */
    Frame016c1128 frame1920;                     /* +0x1920: a copy of the next (0x1131235) */
    Frame016c1128 frame1940; /* +0x1940: a copy of the chain's root (0x1131224) */
    float
        clipValue; /* +0x1960: derived name: the owner's animation's +0x4a28's float, as last read (0x1130a1f) */
    float
        unknown1964; /* +0x1964: 0 when that has gone down (0x1130a14), 1 when the segments are held (0x1131202) */
    float unknown1968; /* +0x1968: held against 1e-5 (0x1131154) */
    Spring0112196c
        followedShare; /* +0x196c: derived name: follows how far pose 6 goes over to pose 8 (0x1132f40) */
    Frame016c1128 frames1980
        [7]; /* +0x1980: derived name: pose 3's offsets from what is held, as last made (0x113248d to 0x1132579) */
    float
        straight1a60; /* +0x1a60: derived name: follows how far the neck lies from the line at which it is
                           bent, 0 to 0.3 (0x112eb4c) */
    u8 unknown1a64[0xc];
    Vector4Loop
        parentRadius; /* +0x1a70: follows the registered parentRadiusNeck and parentRadiusHead (0x112d738) */
    float
        easedSide; /* +0x1a80: follows the condor's place across its path (0x112d56f to 0x112d5d9) */
};

/* derived names: the members at +0x1540 and +0x1670 of Object016c1640: a
 * class over Object016d5d70 that adds no slot (its vtable 0x16d5d70's
 * constant, merged): every frame set three frames long (FUN_0141ce50),
 * three records, a pointer cleared (Track016d5a70's form,
 * tlg_game_object016c1520.h, with this family's callees) */
class Track016d5d70 : public Object016d5d70 /* derived name */
{
  public:
    Track016d5d70() : unknown128(0)
    {
        unknownc0 = 0;
        unknownc4 = 2;
        FUN_0141ce50(reinterpret_cast<FramePoser013fccf0 *>(this), 3);
        unknowne8 = 2;
        unknowne0 = 3;
        unknowne4 = 0; /* one qword store with the count (0x110ee63, 0x110eebe) */
        recordsc8.resize(3);
    }

  private:
    u8 unknown120[0x8];
    void *unknown128; /* +0x128 */
};

/* derived names: the members at +0x17a0 and +0x18d0 of Object016c1640: the
 * same over Object016d5dc0 (its vtable 0x16d5dc0's constant, merged), three
 * frame entries */
class Track016d5dc0 : public Object016d5dc0 /* derived name */
{
  public:
    Track016d5dc0() : unknown128(0)
    {
        unknownc0 = 0;
        unknownc4 = 2;
        FUN_0141ce50(reinterpret_cast<FramePoser013fccf0 *>(this), 3);
        unknowne8 = 2;
        unknowne0 = 3;
        unknowne4 = 0; /* one qword store with the count (0x110ef20, 0x110ef7b) */
        entries.resize(3);
    }

  private:
    u8 unknown11c[0xc];
    void *unknown128; /* +0x128 */
};

/* derived names: a frame set of func_0113d440.cpp made four frames long
 * (FUN_0141d410) and two frames after it, at +0x1a00 and +0x1a60 of
 * Object016c1640 (Rig010ef520's form, tlg_game_object016c1520.h) */
struct Rig0113d440 {           /* derived name */
    FrameSet0113d440 set;      /* +0x0 */
    Frame016c1128 frames20[2]; /* +0x20 */
};

/* derived names: the class whose vtable is at 0x016c1640
 * (config/vtables.derived.base.txt, stored by FUN_0110cc00), over
 * Object00c1b7f0 and Object013cd320: its destructor FUN_0110f120 calls
 * 0x13cd320 and ends in a jump to 0xc1b7f0. Its creator FUN_01100360 takes the
 * first type of the pair at 0x5ad2ae8. The fields are traced where
 * FUN_01128060 reads them and where the destructor releases them: the shape
 * of FUN_00fbe380 (leaf_00fbe380.cpp) with this class's offsets, seven
 * counted references from +0x2c0 and the track members of
 * tlg_game_object0140dc00.h from +0xf40. */
class Object016c1640 : public Object00c1b7f0, public Object013cd320 /* derived name */
{
  public:
    /* FUN_0110cc00 (func_0113d440.cpp): the two bases, the tuning values,
     * the members built in member order, then the flags, the Name from a
     * string and the pointers after it */
    Object016c1640(const Name &name);
    /* derived name: the instance's step; called by FUN_01124b60 alone (0x11252e6) */
    void FUN_01114f30();

    /* derived names (func_0113d440.cpp): two of its steps, in line in it */
    void restNeck();
    void aimGaze(Frame016c1128 &gaze, const Frame016c1128 &upright);
    virtual ~Object016c1640();

  public:
    int unknown194; /* +0x194: in the tail padding of Object013cd320; held against 1 (0x11195c5, 0x111a459) */

  private:
    u8 unknown198[0x20];

  public:
    AtomicRef0045c470<Object016b9108> owner; /* +0x1b8: the owner, a counted reference */

    int unknown1c0[7]; /* +0x1c0: cleared; the first is registered "DisableFlag" */

  private:
    u8 unknown1dc[0x4];

  public:
    float tuning1e0
        [40]; /* +0x1e0: tuning values; the last twenty: the half axes of four bodies, five each (0x111e109 to 0x111e190) */

  private:
    int unknown280; /* +0x280 */
    u8 unknown284[0xc];
    Float4 unknown290; /* +0x290: 0, 1, 0, 0 */
    float unknown2a0;  /* +0x2a0: 60 */
    int unknown2a4;    /* +0x2a4: 3 */
    float unknown2a8;  /* +0x2a8: 0.6 */
    float unknown2ac;  /* +0x2ac: 1 */
    float unknown2b0;  /* +0x2b0: 1 */
    int unknown2b4[3]; /* +0x2b4: cleared */

  public:
    AtomicRef0045c470<Object016b9108> ref2c0; /* +0x2c0: "BirdHeadBaseParam" */
    AtomicRef0045c470<Object016b9108> ref2c8; /* +0x2c8 */
    AtomicRef0045c470<Object016cde08> ref2d0; /* +0x2d0: "BirdHeadPivotSet" */
    AtomicRef0045c470<Object016cde08> ref2d8; /* +0x2d8: "BirdHeadPivotSet" */
    AtomicRef0045c470<Object016cde08> ref2e0; /* +0x2e0: "BirdHeadPivotSet" */
    AtomicRef0045c470<Object016cde08> ref2e8; /* +0x2e8: "BirdHeadPivotSet" */
    AtomicRef0045c470<Object016b9108> ref2f0; /* +0x2f0 */
    int dispFlag;                             /* +0x2f8: "DispFlag" */
    int status;                               /* +0x2fc: "Status" */
    int lastStatus;                           /* +0x300: "LastStatus" */

  private:
    float unknown304; /* +0x304: 7 */
    float unknown308; /* +0x308: -14.5 */
    float unknown30c; /* +0x30c: 1 */

  public:
    int unknown310[3]; /* +0x310: cleared; the first is registered "Dbg_Flag" */

  private:
    Name name31c; /* +0x31c */
    Name name320; /* +0x320 */

  public:
    /* +0x324: cleared; the first two the command's neckRatio and headRatio (0x111d680, 0x111d68e) */
    float unknown324[3];

  private:
    void *unknown330; /* +0x330 */
    float unknown338; /* +0x338: 1 */

  public:
    float parentRatio33c[4]; /* +0x33c: cleared; the first the ratio of the parent (0x112d890) */

  private:
    Float4A unknown350;   /* +0x350: VECTOR_W */
    Float4A unknown360;   /* +0x360: VECTOR_W */
    void *unknown370;     /* +0x370 */
    Float4A points380[7]; /* +0x380: VECTOR_W each */

  public:
    Float4 unknown3f0; /* +0x3f0: 0, 10, 1, 1; its x is registered "Dbg_OwOutputRatio" */
    float unknown400;  /* +0x400: the command's askedShare (0x111d4f2) */
    float unknown404;  /* +0x404: 0.5: the time in which what is held is left (0x113151c) */

  private:
    int unknown408; /* +0x408: 1 */

  public:
    float unknown40c; /* +0x40c: 0.2 */
    float unknown410; /* +0x410: 2.5 */

  private:
    Name name414; /* +0x414: released by the destructor; "condorA_gaze" from the constructor */
    bool done418; /* +0x418: false from the constructor */
    u8 unknown419[0x3];
    int unknown41c; /* +0x41c: -1 from the constructor */
    int unknown420; /* +0x420: -1 from the constructor */
    int active424;  /* +0x424: cleared by the destructor where it is set; 0 from the constructor */
    int unknown428; /* +0x428: 0 from the constructor */
    u8 unknown42c[0x4];
    Registry00f516f0 *registry; /* +0x430: the array this object is entered in, or null */
    void *unknown438;           /* +0x438: not traced */
    AtomicRef0045c470<Object016b9108> held; /* +0x440: a counted reference */

  public:
    /* +0x448: null from the constructor; its components are searched under its reader lock (0x1130984 to 0x11309db) */
    Object016b85e0 *unknown448;

  private:
    void *unknown450; /* +0x450: null from the constructor */

  public:
    Holder0112a9b0 *holder;     /* +0x458 (FUN_0112a9b0) */
    Object0112cbb2 *unknown460; /* +0x460 (0x112cbb2) */

  private:
    u8 unknown468[0x8];
    Object016d5d08 member470;               /* +0x470 */
    Gaze016c1640 gaze650;                   /* +0x650 */
    Array01343a80<int> valuesef0;           /* +0xef0 */
    Array01343a80<Share01112260> valuesf08; /* +0xf08: seven */
    Vec4 unknownf20;                        /* +0xf20: cleared */
    Vec4 unknownf30;                        /* +0xf30: VECTOR_W */

  public:
    Object016d5cb0 trackf40; /* +0xf40 */

  private:
    Track016d5d38 track1370; /* +0x1370 */
    Track016d5d70 track1540; /* +0x1540: destroyed by FUN_0141d720 */
    Track016d5d70 track1670; /* +0x1670: destroyed by FUN_0141d720 */
    Track016d5dc0 track17a0; /* +0x17a0: destroyed by FUN_0141d4f0 */
    Track016d5dc0 track18d0; /* +0x18d0: destroyed by FUN_0141d4f0 */

  public:
    Rig0113d440 rig1a00; /* +0x1a00 */

  private:
    Rig0113d440 rig1a60; /* +0x1a60 */

  public:
    /* +0x1ac0: destroyed by FUN_0112a9b0. Public as the references its commands read (+0x2d0, +0x2e0) are: its own
     * class's script function takes its address (0x112ace6); no byte tells that from a friend */
    Command016c1640 command1ac0;

  private:
    u8 unknown3550[0x150]; /* to the registered 0x36a0 bytes ("condorA_gaze_Instance") */
};

#endif
