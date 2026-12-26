/* src/include/tlg_game_object0140dc00.h: six track classes of the shape of
 * Object016d5eb8 (tlg_game_object01439e30.h), whose destructors 0x140d9d0,
 * 0x140dc00, 0x14163d0, 0x1416600, 0x141d4f0 and 0x141d720 are FUN_01439e30's bytes
 * under their own vtables (game region; docs/TARGETS.md). Every name here is
 * derived. */
#ifndef TLG_GAME_OBJECT0140DC00_H
#define TLG_GAME_OBJECT0140DC00_H

#include <stddef.h>

#include "tlg_types.h"
#include "tlg_game_array.h"
#include "tlg_game_axis01353470.h"
#include "tlg_game_block.h"
#include "tlg_game_frames013fb310.h"
#include "tlg_game_joint01403320.h"
#include "tlg_game_object016d7eb0.h"
#include "tlg_libc.h"

/* derived names: the class whose vtable is at 0x16d5a48 (three slots; the row
 * of config/vtables.derived.base.txt names it), the part its derived
 * classes destroy after storing this vtable: the fields of Object016d5e90
 * (tlg_game_object01439e30.h). No destructor of its own in the executable.
 * The slots are named by the functions the vtable holds (0x13e7660,
 * 0x1410520, 0x1af750); the bodies of the last two are not traced. */
class Object016d5a48 /* derived name */
{
  public:
    /* FUN_01411be0: each array made one element for each key, then every key
     * cleared (the file's own VECTOR_W) */
    explicit Object016d5a48(unsigned count);

    /* slot 0: the frame at +0x60 set from the argument (0x13e7660, the
     * body 65 vtables hold); the key function, defined in func_010ef520.cpp
     * with the constructor */
    virtual void FUN_013e7660(const Frame016c1128 &frame);
    /* slot 1, FUN_01410520 (leaf_01410520.cpp): Object016d4d28's toLocal, the
     * same bytes */
    virtual void toLocal(int index); /* derived name */
    virtual void FUN_001af750();     /* slot 2, not written */

  protected:
    /* derived name: Object016d56e8's layKey, in line four times in
     * FUN_01410130 (0x14103bb..0x14104fc) */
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
     * as floats (`vmovss xmm0, [rcx+4]` at 0x1410250, `[rax+4]` at
     * 0x14103d3: FUN_01410130) */
    Array01343a80<float> values80;
    unsigned count; /* +0x98: the number of keys */
};

/* derived names: 0x70 bytes, 16-byte aligned: a limb's three joints (three
 * frames, each its position zero and its rotation the unit's VECTOR_W) and
 * the two lengths between them (cleared: one qword store), by the default
 * constructor; the elements of Object016d5a70's array at +0xc8,
 * their resize FUN_0140d5c0 instantiated in func_010ef520.cpp (whose
 * VECTOR_W it reads). FUN_010f1150 hands the record's start to FUN_01411710
 * as its joints (0x10f1759), its frame at +0x20 to FUN_00f861d0 and the
 * frame's rotation to FUN_013533f0 (0x10f11aa); +0x40's position read as floats. */
struct Element0140d5c0 { /* derived name */

    Element0140d5c0() : lengths() {}

    Frame016c1128 frame0;  /* +0x0 */
    Frame016c1128 frame20; /* +0x20 */
    Frame016c1128 frame40; /* +0x40 */
    /* +0x60, +0x64: the lengths from the first joint's position to the
     * second's and from the second's to the third's (FUN_0140f370: `vmovss`
     * at +0x2aa and +0x307, the twins of 0x13fd4fa and 0x13fd557) */
    float lengths[2];
};

/* derived name: func_010ef520.cpp's frame entry (tlg_game_frames013fb310.h):
 * one element type per file, as the base holds one resize of them per file
 * (FUN_0140d8d0, instantiated there) */
struct FrameEntry010ef520 : FrameEntry013fb310 { /* derived name */
};

/* derived name: func_010ef520.cpp's spring (tlg_game_frames013fb310.h): one
 * element type per file, as FrameEntry010ef520: the array's resize is in
 * line in the constructor and reads that file's own VECTOR_W (0x10dac57, the
 * constant at 0x5ad2610). No spring type is registered. */
struct Spring010ef520 : Spring01078df0 { /* derived name */
};

/* derived name: func_010ef520.cpp's frame set (tlg_game_frames013fb310.h);
 * its constructor FUN_0140d2b0 is defined there */
struct FrameSet010ef520 : FrameSet013fa8d0 { /* derived name */
    FrameSet010ef520();
};

/* derived name: every frame set of a poser made three frames long, defined
 * in func_010ef520.cpp; the track classes over Object016d5a70 and
 * Object016d5ac0 call it from their constructors (tlg_game_object016c1520.h) */
void FUN_010ef6e0(FramePoser013fccf0 *self); /* derived name */

/* derived names: the class whose vtable is at 0x16d5a70 (eight slots;
 * stored by FUN_010d9730), over Object016d5a48, 0x120 bytes: Object016d5bf0's
 * fields with func_010ef520.cpp's element. Its constructor is FUN_0140d390
 * (func_010ef520.cpp), which ends in slot 6; its destructor FUN_0140dc00 is
 * not virtual (no slot holds it): the blocks of the arrays at +0xf0 and
 * +0xc8, then its part's. Two of them 0x130 apart in Object016c1520. The
 * slots are not traced. */
class Object016d5a70 : public Object016d5a48 /* derived name */
{
  public:
    Object016d5a70();
    ~Object016d5a70();

    /* the current record set from the rest pose of the side
     * (func_010ef520.cpp): FUN_01459630's body */
    void FUN_0140de30(int side);

    /* slot 3: the model kept at +0x8 and the int at +0x9c (FUN_014328e0,
     * leaf_014328e0.cpp, holds the body); the key function, defined in
     * func_010ef520.cpp with the constructor */
    virtual void FUN_014328e0(FadeModel013d4610 *model, int value);
    virtual void slot4(); /* derived name; not traced */
    /* slot 5, FUN_014123d0 (func_010ef520.cpp): the frame between two about a pivot,
     * FUN_01401a00's body with unknown110[2] and unknown110[3] as its two factors */
    virtual Frame016c1128 slot5(float t, const Frame016c1128 &from, const Frame016c1128 &to,
                                const Float4A &pivot); /* derived name */
    virtual void slot6(); /* derived name; the constructor's last call */
    virtual void slot7(); /* derived name; not traced */

    void FUN_010f1150(float weight); /* derived name */

    /* FUN_0140f370 (leaf_0140f370.cpp): the current record's limb set from the
     * frames, FUN_013fd250's twin */
    void FUN_0140f370(); /* derived name */

    /* FUN_01410130 (func_010ef520.cpp; FUN_010ddf10 calls it twice): the keys
     * set from the current record, FUN_01400700's form for two solves */
    void FUN_01410130(); /* derived name */

  protected:
    int unknown9c;                            /* +0x9c: in the base's tail padding; 0 */
    Frame016c1128 framea0;                    /* +0xa0 */
    int unknownc0;                            /* +0xc0: 0 from the constructor */
    int unknownc4;                            /* +0xc4: 0 from the constructor */
    Array01343a80<Element0140d5c0> recordsc8; /* +0xc8: two (FUN_0140d5c0) */
    int unknowne0;                 /* +0xe0: 2 from the constructor (one qword store with +0xe4) */
    int unknowne4;                 /* +0xe4: 0 from the constructor; the current record */
    int unknowne8;                 /* +0xe8: 1 from the constructor */
    Array01343a80<float> valuesf0; /* +0xf0: five, cleared */
    float unknown108[2];           /* +0x108: zeros from the constructor; two sums of the lengths */
    float unknown110[4];           /* +0x110: 0.98, 0.992, 0.25, 0.35 */
};

/* derived names: the class whose vtable is at 0x16d5ac0 (twelve slots;
 * stored by FUN_010d9730), over Object016d5a48, its data ending at +0x11c:
 * Object016d5c40's fields with func_010ef520.cpp's frame entry. Its
 * constructor is FUN_0140d6a0 (func_010ef520.cpp), which ends in slot 10;
 * its destructor FUN_0140d9d0 is not virtual (no slot holds it): the blocks
 * of the arrays at +0xf0 and +0xc8, then its part's. Two of them 0x130
 * apart in Object016c1520. The slots are not traced. */
class Object016d5ac0 : public Object016d5a48 /* derived name */
{
  public:
    Object016d5ac0();
    ~Object016d5ac0();

    /* the current record set from the rest pose of the side
     * (func_010ef520.cpp): FUN_01459de0's body */
    void FUN_0140e5e0(int side);

    /* FUN_014113d0 (func_010ef520.cpp; FUN_010ddf10 calls it twice): FUN_01400700's form */
    void FUN_014113d0();

    /* slot 3: the model kept at +0x8 and the int at +0x9c (FUN_014328e0,
     * leaf_014328e0.cpp, holds the body); the key function, defined in
     * func_010ef520.cpp with the constructor */
    virtual void FUN_014328e0(FadeModel013d4610 *model, int value);
    virtual void slot4(); /* derived name; not traced */
    virtual void slot5(); /* derived name; not traced */
    /* slot 6: the current entry's second frame turned toward the target,
     * then its third and fourth frames the two given (FUN_014622f0's body,
     * func_011af640.cpp) */
    virtual void FUN_01413df0(const Frame016c1128 &target, const Frame016c1128 &next);
    /* slot 7, FUN_01413fe0: FUN_013ff4e0's body
     * (Object016d5760's slot 7, func_0108cf60.cpp) */
    virtual void slot7(const Frame016c1128 &target); /* derived name */
    virtual void slot8();                            /* derived name; not traced */
    /* slot 9, FUN_01414a10: the frame between two about a pivot,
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
    Array01343a80<FrameEntry010ef520> entries; /* +0xc8: two (FUN_0140d8d0) */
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

/* derived names: the class whose vtable is at 0x16d5a10 (five slots; stored
 * by FUN_010d9730 and FUN_010db160), over Object016d5a48: the member at
 * +0x5730 of Object016c1520, its destructor held inlined (the vtable stored,
 * the blocks at +0xd0 and +0xa8 released, then the part's). Slot 1 is its
 * own (0x140fd80); slots 3 and 4 0x1432050 and 0x1411f00. 0x270 bytes to
 * the member after it. */
class Object016d5a10 : public Object016d5a48 /* derived name */
{
  public:
    /* built in line by FUN_010d9730 from 0x10da489: Object016d5b90's
     * constructor over this file's part (the same values) */
    Object016d5a10()
        : Object016d5a48(7), unknown9c(0), unknowna0(0), scale(0.0f), unknowncc(1.0f), unknowne8(0)
    {
        /* the test of the block's tag kept (ownerOfBlock(), tlg_game_block.h): 0x10da5e6, 0x10da6e2 */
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

    /* slot 1, FUN_0140fd80 (leaf_0140fd80.cpp): key 1's rotation made frame60's
     * turned by the rotation of its frame `unknown9c`, then the keys taken
     * relative, keys 6 to 2 each to the one before, key 0 to key 1 and key 1 to
     * frame60, each stored as frame `index` of its set */
    virtual void toLocal(int index); /* derived name */
    /* slot 3, FUN_01432050 (leaf_01432050.cpp; one body for seven vtables):
     * frame `index` of the keys' sets posed under a frame */
    virtual void FUN_01432050(const Frame016c1128 &under, int index);
    virtual void FUN_01411f00(); /* slot 4, not written */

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

/* derived names: the member at +0x59a0 of Object016c1520: a class over
 * Object016d5a48 that adds no slot, its vtable the part's constant, merged
 * by the link stage (FUN_010d9730 and FUN_010db160 store 0x16d5a58 at
 * +0x59a0 twice; Part016d5bc8 below). Its destructor is held inlined: the
 * blocks at +0x100, +0xe8, +0xc8 and +0xa8, then the part's. 0x1d0 bytes to
 * the member after it. */
class Part016d5a48 : public Object016d5a48 /* derived name */
{
  public:
    /* built in line by FUN_010d9730 from 0x10da79e: Part016d5bc8's
     * constructor over this file's part (the same values) */
    Part016d5a48() : Object016d5a48(7), unknown9c(0), unknowna0(1.0f), unknowne0(0)
    {
        /* the test of the block's tag kept (ownerOfBlock(), tlg_game_block.h): 0x10daa34, 0x10daac2, 0x10dab50, 0x10dabf2 */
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
    Array01343a80<Spring010ef520> springs; /* +0xa8: one */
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

/* derived names: the class whose vtable is at 0x16d5bc8 (three slots; the row
 * of config/vtables.derived.base.txt names it), the part its derived
 * classes destroy after storing this vtable: the fields of Object016d5e90
 * (tlg_game_object01439e30.h). No destructor of its own in the executable.
 * The slots are named by the functions the vtable holds (0x13e7660,
 * 0x1418460, 0x1af750); the bodies of the last two are not traced. */
class Object016d5bc8 /* derived name */
{
  public:
    /* FUN_014195f0: each array made one element for each key, then every key
     * cleared (the file's own VECTOR_W) */
    explicit Object016d5bc8(unsigned count);

    /* slot 0: the frame at +0x60 set from the argument (0x13e7660, the
     * body 65 vtables hold: two aligned 16-byte copies to +0x60 and +0x70);
     * the key function, defined in func_010fee00.cpp with the constructor */
    virtual void FUN_013e7660(const Frame016c1128 &frame);
    /* slot 1, FUN_01418460 (leaf_01418460.cpp): Object016d4d28's toLocal, the
     * same bytes */
    virtual void toLocal(int index); /* derived name */
    virtual void FUN_001af750();     /* slot 2, not written */

  protected:
    /* derived name: Object016d56e8's layKey, in line four times in
     * FUN_01419130 (0x1419175..) */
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
     * as floats (`vmovss xmm0, [rcx+8]` and `[rax+4]`: FUN_01419130 (0x1419175..)) */
    Array01343a80<float> values80;
    unsigned count; /* +0x98: the number of keys */
};

/* derived names: 0x70 bytes, 16-byte aligned: a limb's three joints (three
 * frames, each its position zero and its rotation the unit's VECTOR_W) and
 * the two lengths between them (cleared: one qword store), by the default
 * constructor (Element0140d5c0 of func_010ef520.cpp; Record013fb000
 * of tlg_game_object016d4d28.h); the elements of Object016d5bf0's array at
 * +0xc8, their resize FUN_01415ee0 in func_010fee00.cpp */
struct Element01415ee0 { /* derived name */

    Element01415ee0() : lengths() {}

    Frame016c1128 frame0;  /* +0x0 */
    Frame016c1128 frame20; /* +0x20 */
    Frame016c1128 frame40; /* +0x40 */
    /* +0x60, +0x64: the lengths from the first joint's position to the
     * second's and from the second's to the third's (FUN_01417b50: `vmovss`
     * at +0x2aa and +0x307, the twins of 0x13fd4fa and 0x13fd557) */
    float lengths[2];
};

/* derived name: func_010fee00.cpp's frame entry (tlg_game_frames013fb310.h):
 * one element type per file, as the base holds one resize of them per file
 * (FUN_014161f0, instantiated there) */
struct FrameEntry010fee00 : FrameEntry013fb310 { /* derived name */
};

/* derived name: func_010fee00.cpp's spring (tlg_game_frames013fb310.h): one
 * element type per file, as FrameEntry010fee00: the array's resize is in
 * line in the constructor and reads that file's own VECTOR_W (0x10f3717, the
 * constant at 0x5ad29a0). No spring type is registered. */
struct Spring010fee00 : Spring01078df0 { /* derived name */
};

/* derived name: func_010fee00.cpp's frame set (tlg_game_frames013fb310.h);
 * its constructor FUN_014162f0 is defined there */
struct FrameSet010fee00 : FrameSet013fa8d0 { /* derived name */
    FrameSet010fee00();
};

/* derived name: every frame set of a poser made four frames long, defined
 * in func_010fee00.cpp; the track classes over Object016d5bf0 and
 * Object016d5c40 call it from their constructors (tlg_game_object016c15c0.h) */
void FUN_010fefc0(FramePoser013fccf0 *self); /* derived name */

/* derived names: the class whose vtable is at 0x16d5c40 (twelve slots), over
 * Object016d5bc8, its data ending at +0x11c: Object016d5760's fields
 * (tlg_game_object016d4d28.h) with this file's frame entry. Its constructor
 * is FUN_01415fc0 (func_010fee00.cpp), which ends in slot 10; its
 * destructor FUN_014163d0 is not virtual (no slot holds it): the blocks of
 * the arrays at +0xf0 and +0xc8, then its part's. The slots are not
 * traced. */
class Object016d5c40 : public Object016d5bc8 /* derived name */
{
  public:
    Object016d5c40();
    ~Object016d5c40();

    /* the current record set from the rest pose of the side
     * (func_010fee00.cpp): FUN_01459de0's body */
    void FUN_01416fe0(int side);

    /* FUN_01419130 (func_010fee00.cpp; FUN_010f7430 calls it twice): FUN_01400700's form */
    void FUN_01419130();

    /* slot 3: the model kept at +0x8 and the int at +0x9c (FUN_014328e0,
     * leaf_014328e0.cpp, holds the body); the key function, defined in
     * func_010fee00.cpp with the constructor */
    virtual void FUN_014328e0(FadeModel013d4610 *model, int value);
    virtual void slot4(); /* derived name; not traced */
    virtual void slot5(); /* derived name; not traced */
    /* slot 6: the current entry's second frame turned toward the target,
     * then its third and fourth frames the two given (FUN_014622f0's body,
     * func_011af640.cpp) */
    virtual void FUN_0141bbb0(const Frame016c1128 &target, const Frame016c1128 &next);
    /* slot 7, FUN_01418700: FUN_013ff4e0's body
     * (Object016d5760's slot 7, func_0108cf60.cpp) */
    virtual void slot7(const Frame016c1128 &target); /* derived name */
    virtual void slot8();                            /* derived name; not traced */
    /* slot 9, FUN_0141bda0: the frame between two about a pivot,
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
    Array01343a80<FrameEntry010fee00> entries; /* +0xc8: two (FUN_014161f0) */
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

/* derived names: the class whose vtable is at 0x16d5bf0 (eight slots), over
 * Object016d5bc8, 0x120 bytes: Object016d5710's fields
 * (tlg_game_object016d4d28.h) with this file's element. Its constructor is
 * FUN_01415cb0 (func_010fee00.cpp), which ends in slot 6; its destructor
 * FUN_01416600 is not virtual (no slot holds it): the blocks of the arrays
 * at +0xf0 and +0xc8, then its part's. The slots are not traced. */
class Object016d5bf0 : public Object016d5bc8 /* derived name */
{
  public:
    Object016d5bf0();
    ~Object016d5bf0();

    /* the current record set from the rest pose of the side
     * (func_010fee00.cpp): FUN_01459630's body */
    void FUN_01416830(int side);

    /* slot 3: the model kept at +0x8 and the int at +0x9c (FUN_014328e0,
     * leaf_014328e0.cpp, holds the body); the key function, defined in
     * func_010fee00.cpp with the constructor */
    virtual void FUN_014328e0(FadeModel013d4610 *model, int value);
    virtual void slot4(); /* derived name; not traced */
    /* slot 5, FUN_0141a190 (func_010fee00.cpp): the frame between two about a pivot,
     * FUN_01401a00's body with unknown110[2] and unknown110[3] as its two factors */
    virtual Frame016c1128 slot5(float t, const Frame016c1128 &from, const Frame016c1128 &to,
                                const Float4A &pivot); /* derived name */
    virtual void slot6(); /* derived name; the constructor's last call */
    virtual void slot7(); /* derived name; not traced */

    /* FUN_01417b50 (leaf_01417b50.cpp): the current record's limb set from the
     * frames, FUN_013fd250's twin */
    void FUN_01417b50(); /* derived name */

    /* FUN_01418070 (func_010fee00.cpp; FUN_010f7430 calls it twice): the keys set from the
     * current record, FUN_01410130's twin */
    void FUN_01418070(); /* derived name */

  protected:
    int unknown9c;                            /* +0x9c: in the base's tail padding; 0 */
    Frame016c1128 framea0;                    /* +0xa0 */
    int unknownc0;                            /* +0xc0: 0 from the constructor */
    int unknownc4;                            /* +0xc4: 0 from the constructor */
    Array01343a80<Element01415ee0> recordsc8; /* +0xc8: two (FUN_01415ee0) */
    int unknowne0;                 /* +0xe0: 2 from the constructor (one qword store with +0xe4) */
    int unknowne4;                 /* +0xe4: 0 from the constructor; the current record */
    int unknowne8;                 /* +0xe8: 1 from the constructor */
    Array01343a80<float> valuesf0; /* +0xf0: five, cleared */
    float unknown108[2];           /* +0x108: zeros from the constructor; two sums of the lengths */
    float unknown110[4];           /* +0x110: 0.98, 0.992, 0.25, 0.35 */
};

/* derived names: the class whose vtable is at 0x16d5b90 (five slots; stored
 * by FUN_010f2e40 and FUN_010f3d10), over Object016d5bc8: the member at
 * +0x2a0 of Object016c15c0 (under Track016d5b90), whose destructor holds
 * this class's destructor inlined (the vtable stored, the blocks at +0xd0
 * and +0xa8 released, then the part's). Slot 1 is its own (0x1419910);
 * slots 3 and 4 0x1432050 and 0x1419cc0. Built in line by FUN_010f2e40 from
 * 0x10f308c: Object016d56b0's constructor (tlg_game_object016d4d28.h) over
 * this file's part. */
class Object016d5b90 : public Object016d5bc8 /* derived name */
{
  public:
    Object016d5b90()
        : Object016d5bc8(7), unknown9c(0), unknowna0(0), scale(0.0f), unknowncc(1.0f), unknowne8(0)
    {
        /* the test of the block's tag kept (ownerOfBlock(), tlg_game_block.h): 0x10f31a2, 0x10f329e */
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

    /* slot 1, FUN_01419910 (leaf_01419910.cpp): key 1's rotation made frame60's
     * turned by the rotation of its frame `unknown9c`, then the keys taken
     * relative, keys 6 to 2 each to the one before, key 0 to key 1 and key 1 to
     * frame60, each stored as frame `index` of its set */
    virtual void toLocal(int index); /* derived name */
    /* slot 3, FUN_01432050 (leaf_01432050.cpp; one body for seven vtables):
     * frame `index` of the keys' sets posed under a frame */
    virtual void FUN_01432050(const Frame016c1128 &under, int index);
    virtual void FUN_01419cc0(); /* slot 4, not written */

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

/* derived names: the base of Track016d5bc8, the member at +0x3e0 of
 * Object016c15c0: a class over Object016d5bc8 that adds no slot, so its
 * vtable is the same constant as the part's, which the link stage merged
 * (the constructor FUN_010f2e40 and the destructor FUN_010f3d10 store
 * 0x16d5bd8 at +0x3e0 more than once). Its destructor is held inlined: the
 * blocks at +0x100, +0xe8, +0xc8 and +0xa8 released, then the part's. Built
 * in line by FUN_010f2e40 from 0x10f339c: Part016d56e8's constructor
 * (tlg_game_object016d4d28.h) over this file's part. */
class Part016d5bc8 : public Object016d5bc8 /* derived name */
{
  public:
    Part016d5bc8() : Object016d5bc8(7), unknown9c(0), unknowna0(1.0f), total(0)
    {
        /* the test of the block's tag kept (ownerOfBlock(), tlg_game_block.h): 0x10f34fb, 0x10f358a, 0x10f3619, 0x10f36bc */
        lengths.resize(7);
        shares.resize(7);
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
            lengths[i] = 0;
            shares[i] = 0;
        }
    }

    /* derived names: FUN_010ff0d0 (called twice by FUN_010f45a0): the
     * length of each key's third frame (the first vector of
     * sets28[i].frames[2]), their sum, and each key's running sum as a share
     * of it (the first key's 0) */
    void measure(); /* derived name */

  protected:
    /* an angle in degrees and its cosine (Part016d56e8::setAngle) */
    void setAngle(int i, float degrees) /* derived name */
    {
        angles[i] = degrees;
        cosines[i] = cosf(degrees * (3.14159265f / 180.0f));
    }

    int unknown9c;                         /* +0x9c: in the base's tail padding; 0 */
    float unknowna0;                       /* +0xa0: 1.0 from the constructor */
    Array01343a80<Spring010fee00> springs; /* +0xa8: one */
    int current;                           /* +0xc0: 1 from the constructor */
    int unknownc4;                         /* +0xc4: 0 from the constructor */
    Array01343a80<float> lengths;          /* +0xc8: seven, cleared (measure) */
    float total;                           /* +0xe0: 0 from the constructor; their sum */
    Array01343a80<float> shares;           /* +0xe8: seven, cleared; the running sums' shares */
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

/* derived names: the class whose vtable is at 0x16d5ce0 (three slots; the row
 * of config/vtables.derived.base.txt names it), the part its derived
 * classes destroy after storing this vtable: the fields of Object016d5e90
 * (tlg_game_object01439e30.h). No destructor of its own in the executable.
 * The slots are not traced. */
class Object016d5ce0 /* derived name */
{
  public:
    /* FUN_01431750: each array made one element for each key, then every key
     * cleared (the file's own VECTOR_W) */
    explicit Object016d5ce0(unsigned count);

    /* slot 0, the class's key function: defined in func_0113d440.cpp with
     * the constructor (FUN_013e7660's body; not a row) */
    virtual void FUN_013e7660(const Frame016c1128 &frame);
    /* slot 1, FUN_0142eab0 (leaf_0142eab0.cpp): Object016d4d28's toLocal, the
     * same bytes */
    virtual void toLocal(int index); /* derived name */
    virtual void FUN_001af750();     /* slot 2, not written */

    /* derived names: frame `frame` of every key's set from the model's pose, and one frame of every
     * set from another; in line in FUN_01114f30 for the members at +0xf40 (0x1115058 to 0x111519e)
     * and +0x1370 (0x11151a0 to 0x11152de); defined in func_0113d440.cpp, the unit of the
     * VECTOR_ZERO the first reads */
    void takePoses(int frame);
    void copyFrames(int to, int from);

    /* derived name: Object016d4d28's member of the address (tlg_game_object016d4d28.h), called on this
     * class too (0x111645a, 0x1116627, 0x11167d1, 0x111698c, 0x1116b3f) */
    void FUN_013e7a70(const Frame016c1128 *root, int pose);

  protected:
    /* derived name: Object016d56e8's layKey, in line four times in
     * FUN_0142fc20 (0x142fc65..) */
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

    FadeModel013d4610 *model;    /* +0x8: null from the constructor */
    Array01343a80<u32> values10; /* +0x10: one for each key, cleared */

  public:
    /* +0x28: one for each key (FUN_013e71b0); written by FUN_01114f30 (0x111550a) */
    Array01343a80<FrameSet00fda5c0> sets28;
    Array01343a80<Frame016c1128> frames40; /* +0x40: one for each key */
    u8 unknown58[0x8];
    Frame016c1128 frame60; /* +0x60: set by FUN_01114f30 (0x111579e, 0x11157b0) */
    /* +0x80: one for each key, cleared: the lengths between the keys, read
     * as floats (`vmovss xmm0, [rcx+8]` and `[rax+4]`: FUN_0142fc20 (0x142fc65..)) */
    Array01343a80<float> values80;
    unsigned count; /* +0x98: the number of keys */
};

/* derived names: 0x70 bytes, 16-byte aligned: a limb's three joints (three
 * frames, each its position zero and its rotation the unit's VECTOR_W) and
 * the two lengths between them (cleared: one qword store), by the default
 * constructor (Element0140d5c0's form); the elements of
 * Object016d5d70's array at +0xc8, their resize FUN_0141d000 instantiated
 * in func_0113d440.cpp (whose VECTOR_W it reads). */
struct Element0141d000 { /* derived name */

    Element0141d000() : lengths() {}

    Frame016c1128 frame0;  /* +0x0 */
    Frame016c1128 frame20; /* +0x20 */
    Frame016c1128 frame40; /* +0x40 */
    /* +0x60, +0x64: the lengths from the first joint's position to the
     * second's and from the second's to the third's (FUN_0141ef70: `vmovss`
     * at +0x2aa and +0x307, the twins of 0x13fd4fa and 0x13fd557) */
    float lengths[2];
};

/* derived name: func_0113d440.cpp's frame entry (tlg_game_frames013fb310.h):
 * one element type per file, as the base holds one resize of them per file
 * (FUN_0141d310, instantiated there) */
struct FrameEntry0113d440 : FrameEntry013fb310 { /* derived name */
};

/* derived name: func_0113d440.cpp's spring (tlg_game_frames013fb310.h): one
 * element type per file, as FrameEntry0113d440: the array's resize is in
 * line in the constructor and reads that file's own VECTOR_W (0x110e4b7, the
 * constant at 0x5ad3520). No spring type is registered. */
struct Spring0113d440 : Spring01078df0 { /* derived name */
};

/* derived name: func_0113d440.cpp's frame set (tlg_game_frames013fb310.h);
 * its constructor FUN_0141d410 is defined there */
struct FrameSet0113d440 : FrameSet013fa8d0 { /* derived name */
    FrameSet0113d440();
};

/* derived name: every frame set of a poser made `count` frames long,
 * defined in func_0113d440.cpp (FUN_013e5560's body with that file's
 * VECTOR_W); the track classes over Object016d5d70 and Object016d5dc0 call
 * it from their constructors (tlg_game_object016c1640.h) */
void FUN_0141ce50(FramePoser013fccf0 *self, int count); /* derived name */

/* derived names: the class whose vtable is at 0x16d5d70 (eight slots;
 * stored by FUN_0110cc00), over Object016d5ce0, 0x120 bytes: Object016d5a70's
 * fields with func_0113d440.cpp's element. Its constructor is FUN_0141cc20
 * (func_0113d440.cpp, FUN_0140d390's bytes but for the callees), which ends
 * in slot 6; its destructor FUN_0141d720 is not virtual (no slot holds it):
 * the blocks of the arrays at +0xf0 and +0xc8, then its part's. Two of them
 * 0x130 apart in Object016c1640. Slots 6 and 7 are not traced. */
class Object016d5d70 : public Object016d5ce0 /* derived name */
{
  public:
    Object016d5d70();
    ~Object016d5d70();

    /* slot 3: the model kept at +0x8 and the int at +0x9c (FUN_014328e0,
     * leaf_014328e0.cpp, holds the body); the key function, defined in
     * func_0113d440.cpp with the constructor */
    virtual void FUN_014328e0(FadeModel013d4610 *model, int value);
    /* slot 4 (the vtable 0x16d5d70 holds it at +0x30): the current record set
     * from the rest pose of the side (func_0113d440.cpp): FUN_01459630's body */
    virtual void FUN_0141d950(int side);
    /* slot 5, FUN_014328f0 (func_0113d440.cpp): the frame between two about a pivot,
     * FUN_01401a00's body with unknown110[2] and unknown110[3] as its two factors */
    virtual Frame016c1128 slot5(float t, const Frame016c1128 &from, const Frame016c1128 &to,
                                const Float4A &pivot); /* derived name */
    virtual void slot6(); /* derived name; the constructor's last call */
    virtual void slot7(); /* derived name; not traced */

    /* FUN_0141ef70 (leaf_0141ef70.cpp): the current record's limb set from the
     * frames, FUN_013fd250's twin */
    void FUN_0141ef70(); /* derived name */

    /* FUN_0142e6c0 (func_0113d440.cpp; FUN_01114f30 calls it twice): the keys set from the
     * current record, FUN_01410130's twin */
    void FUN_0142e6c0(); /* derived name */

    /* derived name: the keys posed under a frame, the lengths between them taken and the current
     * record's limb set from them; in line twice in FUN_01114f30 (0x111633d to 0x1116528, 0x111652d to
     * 0x11166ed); defined in func_0113d440.cpp */
    void poseUnder(const Frame016c1128 &under);

  protected:
    int unknown9c;                            /* +0x9c: in the base's tail padding; 0 */
    Frame016c1128 framea0;                    /* +0xa0 */
    int unknownc0;                            /* +0xc0: 0 from the constructor */
    int unknownc4;                            /* +0xc4: 0 from the constructor */
    Array01343a80<Element0141d000> recordsc8; /* +0xc8: two (FUN_0141d000) */
    int unknowne0;                 /* +0xe0: 2 from the constructor (one qword store with +0xe4) */
    int unknowne4;                 /* +0xe4: 0 from the constructor; the current record */
    int unknowne8;                 /* +0xe8: 1 from the constructor */
    Array01343a80<float> valuesf0; /* +0xf0: five, cleared */
    float unknown108[2];           /* +0x108: zeros from the constructor; two sums of the lengths */
    float unknown110[4];           /* +0x110: 0.98, 0.992, 0.25, 0.35 */
};

/* derived names: the class whose vtable is at 0x16d5dc0 (twelve slots;
 * stored by FUN_0110cc00), over Object016d5ce0, its data ending at +0x11c:
 * Object016d5ac0's fields with func_0113d440.cpp's frame entry. Its
 * constructor is FUN_0141d0e0 (func_0113d440.cpp, FUN_0140d6a0's bytes but
 * for the callees), which ends in slot 10; its destructor FUN_0141d4f0 is
 * not virtual (no slot holds it): the blocks of the arrays at +0xf0 and
 * +0xc8, then its part's. Two of them 0x130 apart in Object016c1640. Slots
 * 4, 5, 10 and 11 are not traced. */
class Object016d5dc0 : public Object016d5ce0 /* derived name */
{
  public:
    Object016d5dc0();
    ~Object016d5dc0();

    /* the current record set from the rest pose of the side
     * (func_0113d440.cpp): FUN_01459de0's body */
    void FUN_0141e100(int side);

    /* FUN_0142fc20 (func_0113d440.cpp; FUN_01114f30 calls it twice): FUN_01400700's form */
    void FUN_0142fc20();

    /* derived name: Object016d5d70's poseUnder over this class's record; in line twice in
     * FUN_01114f30 (0x11166f2 to 0x1116897, 0x111689c to 0x1116a52); defined in func_0113d440.cpp */
    void poseUnder(const Frame016c1128 &under);

    /* slot 3: the model kept at +0x8 and the int at +0x9c (FUN_014328e0,
     * leaf_014328e0.cpp, holds the body); the key function, defined in
     * func_0113d440.cpp with the constructor */
    virtual void FUN_014328e0(FadeModel013d4610 *model, int value);
    virtual void slot4(); /* derived name; not traced */
    virtual void slot5(); /* derived name; not traced */
    /* slot 6: the current entry's second frame turned toward the target,
     * then its third and fourth frames the two given (FUN_014622f0's body,
     * func_011af640.cpp) */
    virtual void FUN_01434330(const Frame016c1128 &target, const Frame016c1128 &next);
    /* slot 7, FUN_01434520: FUN_013ff4e0's body
     * (Object016d5760's slot 7, func_0108cf60.cpp) */
    virtual void slot7(const Frame016c1128 &target); /* derived name */
    virtual void slot8();                            /* derived name; not traced */
    /* slot 9, FUN_01434f50: the frame between two about a pivot,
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
    Array01343a80<FrameEntry0113d440> entries; /* +0xc8: two (FUN_0141d310) */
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

/* derived names: the member at +0xf40 of Object016c1640, under
 * Object016d5cb0: a class over Object016d5ce0 that adds no slot, so its vtable
 * is the part's constant, merged by the link stage (as Part016d6270): the
 * blocks at +0xa8, +0xc8, +0xe8 and +0x100, released last first, then the
 * part's (FUN_0110f120 stores 0x16d5cf0 at +0xf40 twice). Built in line by
 * FUN_0110cc00 from 0x110e112: Part016d5bc8's constructor over this file's
 * part (the same stores from 0x110e13b to 0x110e738). */
class Part016d5ce0 : public Object016d5ce0 /* derived name */
{
  public:
    /* FUN_01436470 (leaf_01436470.cpp): the spring at `index` fitted to the
     * seven frames as a cubic curve */
    void FUN_01436470(int index);

    Part016d5ce0() : Object016d5ce0(7), unknown9c(0), unknowna0(1.0f), unknowne0(0)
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
    /* an angle in degrees and its cosine (Part016d56e8::setAngle) */
    void setAngle(int i, float degrees) /* derived name */
    {
        angles[i] = degrees;
        cosines[i] = cosf(degrees * (3.14159265f / 180.0f));
    }

    int unknown9c;                         /* +0x9c: in the base's tail padding; 0 */
    float unknowna0;                       /* +0xa0: 1.0 from the constructor */
    Array01343a80<Spring0113d440> springs; /* +0xa8: one */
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

struct Element016d5cb0;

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

    void *unknown0;          /* +0x0 (0x1112244) */
    void *unknown8;          /* +0x8 (0x111224e) */
    Frame01435930 *frame;    /* +0x10: placed again by FUN_01435930 */
    int unknown18;           /* +0x18: the element's place in the array (0x1112259, 0x11122a0) */
    void *unknown20;         /* +0x20 (0x111226e) */
    Frame016c1128 unknown30; /* +0x30 (0x1428e57, 0x1428e63) */
    Frame016c1128 unknown50; /* +0x50 (0x1428e71, 0x1428e7f) */
    Float4A unknown70;       /* +0x70: the turn FUN_01435930 takes without its flag */
    Float4 unknown80;        /* +0x80: 120 four times from the constructor (0x14296b5) */
    float unknown90;         /* +0x90: 0 from the constructor, one store with the next */
    float reach94;           /* +0x94: how far FUN_01435930 moves the frame along its x axis */
    Float4A unknowna0;       /* +0xa0 */
    Float4A unknownb0;       /* +0xb0 */
    float unknownc0;         /* +0xc0: one 32-bit move from the parameters (0x1115447) */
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
    int unknown40;     /* +0x40 */
};

/* derived names: the class whose vtable is at 0x16d5cb0 (four slots, slot 3 0x1431a70 its own), over
 * Part016d5ce0: the member at +0xf40 of Object016c1640, its one user. One class to the end: FUN_0110cc00 stores its
 * vtable once, at 0x110e73f, ahead of the first field behind the part's (a class between would leave the later store,
 * behind 0x110e881). The fields cleared or set, the array made 7 long (FUN_0113e450), then nine fields set. Its
 * destructor is held inlined: the array's block at +0x1a8, then Part016d5ce0's. */
class Object016d5cb0 : public Part016d5ce0 /* derived name */
{
  public:
    Object016d5cb0()
        : looks198(), unknown1c0(_mm_setzero_ps()), unknown1d0(VECTOR_W.v),
          unknown230(_mm_setzero_ps()), unknown300(), unknown350(VECTOR_W), unknown360(VECTOR_W.v),
          unknown370(VECTOR_W.v), unknown380(1.0f, 1.0f, 1.0f, 0.0f), unknown394(0), unknown398(0),
          unknown39c(0), unknown3f0(0), unknown400(), unknown420(_mm_setzero_ps())
    {
        elements.resize(7);
        unknown340 = Float4(2.0f, 45.0f, 0.1f, 1.5f);
        unknown350 = Vector4(-0.00072606053f, -0.002784724f, -0.29869977f, 0.9543428f);
        unknown3a8 = 0.2f;
        unknown3a0 = 0.0f;
        unknown3a4 = 0;
        unknown400 = Vector4(0.815f, -0.045f, 0.0f, 1.0f);
        unknown410[0] = 0;
        unknown410[1] = 0;
        unknown410[2] = 0;
        unknown420 = _mm_setzero_ps();
    }

    /* slot 3: each of the seven frame sets' frame set between two of its
     * frames, at seven steps from start to end (func_0113d440.cpp) */
    virtual void FUN_01431a70(int frame, int from, int to, float start, float end);

    /* FUN_0141ea00: the four axes set again and the value at +0x220
     * cleared, then each of the 7 elements reset */
    void FUN_0141ea00();

  protected:
  public:
    /* +0x198: null from the constructor; the second read by FUN_01114f30 (0x1116d19), the first INFERRED as its kind */
    const struct Look016c1640 *looks198[2];

    /* +0x1a8: 7 long (FUN_0113e450); its lock 0x110e778; filled by FUN_01114f30 (0x11153d0) */
    Array01343a80<Element016d5cb0> elements;

  protected:
    Vec4 unknown1c0;      /* +0x1c0: zero from the constructor */
    Vec4 unknown1d0;      /* +0x1d0: VECTOR_W from the constructor */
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
    int unknown394;             /* +0x394: 0; read alone (0x112495e) */
    int unknown398;             /* +0x398: 0; read alone (0x112494a) */
    int unknown39c;             /* +0x39c: 0; a state (0x111e1e1, 0x1120fda) */
    float unknown3a0;           /* +0x3a0: read as a float (0x111da97, 0x111e48e) */
    int unknown3a4;             /* +0x3a4 */
    float unknown3a8;           /* +0x3a8: 0.2 */
    Frame016c1128 frames3b0[2]; /* +0x3b0 */
    int unknown3f0;             /* +0x3f0 */
    Vector4 unknown400;         /* +0x400: cleared whole (0x110e9c7), then 0.815, -0.045, 0, 1 */
    int unknown410[3];          /* +0x410 */
    Vec4 unknown420;            /* +0x420: zero */
};

/* derived names: the class whose vtable is at 0x16d5d38 (five slots: slot 1
 * 0x1431ca0, slots 3 and 4 its own; stored by FUN_0110cc00), over
 * Object016d5ce0. Its destructor is held inlined: the blocks at +0xd0 and
 * +0xa8, then the part's. Built in line by FUN_0110cc00 from 0x110e9e4:
 * Object016d5b90's constructor over this file's part (the same stores from
 * 0x110ea65 to 0x110ed40). The slots are not traced. */
class Object016d5d38 : public Object016d5ce0 /* derived name */
{
  public:
    Object016d5d38()
        : Object016d5ce0(7), unknown9c(0), unknowna0(0), scale(0.0f), unknowncc(1.0f),
          unknowne8(0.0f)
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

    /* slot 1, FUN_01431ca0 (leaf_01431ca0.cpp): key 1's rotation made frame60's
     * turned by the rotation of its frame `unknown9c`, then the keys taken
     * relative, keys 6 to 2 each to the one before, key 0 to key 1 and key 1 to
     * frame60, each stored as frame `index` of its set */
    virtual void toLocal(int index); /* derived name */
    /* slot 3, FUN_01432050 (leaf_01432050.cpp; one body for seven vtables):
     * frame `index` of the keys' sets posed under a frame */
    virtual void FUN_01432050(const Frame016c1128 &under, int index);
    virtual void slot4(); /* derived name; not traced */

    /* public: FUN_01114f30 writes them for the member at +0x1370 (0x1115896 to 0x1115a40) */
    int unknown9c;                     /* +0x9c: in the base's tail padding */
    int unknowna0;                     /* +0xa0 */
    Array01343a80<Link01078df0> links; /* +0xa8: one */
    int unknownc0;                     /* +0xc0: 1 from the constructor */
    int current;                       /* +0xc4: the current link */
    float scale;                       /* +0xc8: the sum of the last four lengths (0x1115896) */
    float unknowncc;                   /* +0xcc: scale over unknowne8 (0x11158bc) */
    Array01343a80<int> valuesd0;       /* +0xd0: seven, cleared */
    float unknowne8;                   /* +0xe8: read as a float (0x111589f) */
    Frame016c1128 framef0;             /* +0xf0 */
    int unknown110;                    /* +0x110: 3 from the constructor */
    float shortest;                    /* +0x114 */
    float longest;                     /* +0x118 */
    float softness;                    /* +0x11c */
    float unknown120;                  /* +0x120 */
    float unknown124;                  /* +0x124 */
};

#endif
