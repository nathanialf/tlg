/* src/include/tlg_game_object016d4d28.h: three track classes of the shape
 * of Object016d52c8 (tlg_game_object016d7a28.h), each built by a
 * constructor in its own file's stretch of inline functions (game region;
 * docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016D4D28_H
#define TLG_GAME_OBJECT016D4D28_H

#include "tlg_types.h"
#include "tlg_game_block.h"
#include "tlg_game_frames013fb310.h"

/* derived names: the class whose vtable is at 0x16d4d28 (three slots; the
 * row of config/vtables.derived.base.txt names it), stored by its
 * constructor FUN_013e5230 and by FUN_00fcd3c0. The slots are not traced.
 * The constructor is FUN_013ef390's body with func_00fda5c0.cpp's VECTOR_W,
 * not written: defined there (equal alone in the whole module), that
 * file's copy of FUN_013e71b0, the first the link meets, inlines
 * FrameSet00fda5c0's constructor (cost 210, the unit's threshold 225),
 * which the base calls. The base's copy and both constructors lie in the
 * file's stretch of inline functions, so they were inline there; the
 * reading, not compiled: the inliner's check for an outer inline it would
 * spoil (Inliner.cpp:351-394 of 3.7.1, a linkonce_odr caller) kept the
 * call, with the constructor inline and its caller FUN_00fcc550 written. */
class Object016d4d28 /* derived name */
{
  public:
    /* FUN_013e5230 (not written, above): each array made one element for
     * each key, then every key cleared (the file's own VECTOR_W) */
    explicit Object016d4d28(unsigned count);

    virtual void slot0(); /* derived name; not traced */
    virtual void slot1(); /* derived name; not traced */
    virtual void slot2(); /* derived name; not traced */

  private:
    FadeModel013d4610 *model;               /* +0x8: null from the constructor */
    Array01343a80<u32> values10;            /* +0x10: one for each key, cleared */
    Array01343a80<FrameSet00fda5c0> sets28; /* +0x28: one for each key (FUN_013e71b0) */
    Array01343a80<Frame016c1128> frames40;  /* +0x40: one for each key */
    u8 unknown58[0x8];
    Frame016c1128 frame60;       /* +0x60 */
    Array01343a80<u32> values80; /* +0x80: one for each key, cleared */
    unsigned count;              /* +0x98: the number of keys */
};

/* derived names: the class whose vtable is at 0x16d4d50 (five slots: slot 1
 * 0x13e7680 and slot 4 0x13e6620 its own), over Object016d4d28, adding a
 * block at +0xa8: the member at +0x6d0 of Object016c0200, whose destructor
 * FUN_00fcd3c0 stores this vtable, releases the block, then stores the
 * part's (0xfcdcb5, 0xfcdd04). The slots are not traced. */
class Object016d4d50 : public Object016d4d28 /* derived name */
{
  public:
    virtual void slot3(); /* derived name; not traced */
    virtual void slot4(); /* derived name; not traced */

  private:
    u8 unknowna0[0x8];
    OwnedBlock05943280 blocka8; /* +0xa8 */
};

/* derived names: the class whose vtable is at 0x16d56e8 (three slots), the
 * part of Object016d5760 and Object016d5710 that FUN_013fb5f0 and FUN_013fb820 destroy after
 * storing this vtable, with the fields of Object016d52c8 (as the parts of
 * tlg_game_object0143e060.h: its destructor, implicit, is inlined into
 * both).
 * No destructor of its own in the executable. The slots are not traced. */
class Object016d56e8 /* derived name */
{
  public:
    /* FUN_01400e60: each array made one element for each key, then every key
     * cleared (the file's own VECTOR_W) */
    explicit Object016d56e8(unsigned count);

    /* slot 0, the class's key function: defined in func_0108cf60.cpp with
     * the constructor (FUN_013e7660's body; not a row) */
    virtual void FUN_013e7660(const Frame016c1128 &frame);
    virtual void FUN_01400a40(); /* slot 1, not written */
    virtual void FUN_001af750(); /* slot 2, not written */

  private:
    FadeModel013d4610 *model;               /* +0x8: null from the constructor */
    Array01343a80<u32> values10;            /* +0x10: one for each key, cleared */
    Array01343a80<FrameSet00fda5c0> sets28; /* +0x28: one for each key (FUN_013e71b0) */
    Array01343a80<Frame016c1128> frames40;  /* +0x40: one for each key */
    u8 unknown58[0x8];
    Frame016c1128 frame60;       /* +0x60 */
    Array01343a80<u32> values80; /* +0x80: one for each key, cleared */
    unsigned count;              /* +0x98: the number of keys */
};

/* derived names: the member at +0xa20 of Object016c1280: a class over
 * Object016d56e8 that adds no slot, so its vtable is the part's constant,
 * merged by the link stage (as Part016d6270): the blocks at +0xa8, +0xc8,
 * +0xe8 and +0x100, released last first, then the part's (FUN_0107a1c0
 * stores 0x16d56f8 at +0xa20 twice). */
class Part016d56e8 : public Object016d56e8 /* derived name */
{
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

/* derived names: the class whose vtable is at 0x16d56b0 (five slots: slot 1
 * 0x1401180, slots 3 and 4 its own; stored by FUN_01078df0), over
 * Object016d56e8: the member at +0x8e0 of Object016c1280. Its destructor is
 * held inlined: the blocks at +0xd0 and +0xa8, then the part's. The slots are
 * not traced. */
class Object016d56b0 : public Object016d56e8 /* derived name */
{
  public:
    virtual void slot3(); /* derived name; not traced */
    virtual void slot4(); /* derived name; not traced */

  private:
    u8 unknowna0[0x8];
    OwnedBlock05943280 blocka8; /* +0xa8 */
    u8 unknownb0[0x20];
    OwnedBlock05943280 blockd0; /* +0xd0 */
};

/* derived names: the class whose vtable is at 0x16d57d0 (four slots: slot 0
 * 0x1404b20 and slot 3 0x1404cc0 its own; stored by FUN_01078df0), over
 * Object016d56e8: the member at +0x1420 of Object016c1280. Its destructor is
 * held inlined: the blocks at +0x138 and +0x118, then the part's. The slots
 * are not traced. */
class Object016d57d0 : public Object016d56e8 /* derived name */
{
  public:
    virtual void slot3(); /* derived name; not traced */

  private:
    u8 unknowna0[0x78];
    OwnedBlock05943280 block118; /* +0x118 */
    u8 unknown120[0x18];
    OwnedBlock05943280 block138; /* +0x138 */
};

/* derived names: the class whose vtable is at 0x16d5760 (eight slots),
 * over Object016d56e8, laid out as Object016d5eb8 (tlg_game_object01439e30.h). Its
 * destructor FUN_013fb5f0 is not virtual (no slot holds it). The slots are not
 * traced. */
class Object016d5760 : public Object016d56e8 /* derived name */
{
  public:
    ~Object016d5760();

    virtual void slot3(); /* derived name; not traced */
    virtual void slot4(); /* derived name; not traced */
    virtual void slot5(); /* derived name; not traced */
    virtual void slot6(); /* derived name; not traced */
    virtual void slot7(); /* derived name; not traced */

  private:
    u8 unknowna0[0x28];
    OwnedBlock05943280 blockc8; /* +0xc8 */
    u8 unknownd0[0x20];
    Array05943280<int> arrayf0; /* +0xf0 */
    u8 unknown108[0x48];        /* 0x150 bytes; not traced */
};

/* derived names: the class whose vtable is at 0x16d5710 (eight slots),
 * over Object016d56e8, laid out as Object016d5eb8 (tlg_game_object01439e30.h). Its
 * destructor FUN_013fb820 is not virtual (no slot holds it). The slots are not
 * traced. */
class Object016d5710 : public Object016d56e8 /* derived name */
{
  public:
    ~Object016d5710();

    virtual void slot3(); /* derived name; not traced */
    virtual void slot4(); /* derived name; not traced */
    virtual void slot5(); /* derived name; not traced */
    virtual void slot6(); /* derived name; not traced */
    virtual void slot7(); /* derived name; not traced */

  private:
    u8 unknowna0[0x28];
    OwnedBlock05943280 blockc8; /* +0xc8 */
    u8 unknownd0[0x20];
    Array05943280<int> arrayf0; /* +0xf0 */
    u8 unknown108[0x48];        /* 0x150 bytes; not traced */
};

/* derived names: the class whose vtable is at 0x16d5668 (seven slots: slot 3
 * is FUN_01404480 and slot 4 FUN_01404660, VectorPoser01404660's view of it
 * in tlg_game_frames013fb310.h; its constructor FUN_013fb410 is in func_0108cf60.cpp), over Object016d56e8, ending with a vector
 * set per pose, five zero vectors, a vector of ones and four frames. The
 * slots are not traced. */
class Object016d5668 : public Object016d56e8 /* derived name */
{
  public:
    Object016d5668();

    virtual void slot3(); /* derived name; not traced */
    virtual void slot4(); /* derived name; not traced */
    virtual void slot5(); /* derived name; not traced */
    virtual void slot6(); /* derived name; not traced */

  private:
    int unknown9c;                               /* +0x9c: in the base's tail padding */
    Array01343a80<VectorSet01404660> vectorSets; /* +0xa0: five */
    Array01343a80<ZeroVector013ef6b0> vectorsb8; /* +0xb8: five */
    Vec4 unknownd0;                              /* +0xd0: ones */
    Frame016c1128 framese0[4];                   /* +0xe0 */
};

/* derived names: the class whose vtable is at 0x16d6178 (three slots; the
 * row of config/vtables.derived.base.txt names it), stored by its
 * constructor FUN_01446a80 (func_01174d00.cpp) and by FUN_01166b80 and
 * FUN_01167470. The slots are not traced. */
class Object016d6178 /* derived name */
{
  public:
    /* FUN_01446a80: each array made one element for each key, then every key
     * cleared (the file's own VECTOR_W) */
    explicit Object016d6178(unsigned count);

    virtual void slot0(); /* derived name; not traced */
    virtual void slot1(); /* derived name; not traced */
    virtual void slot2(); /* derived name; not traced */

  protected:
    FadeModel013d4610 *model;               /* +0x8: null from the constructor */
    Array01343a80<u32> values10;            /* +0x10: one for each key, cleared */
    Array01343a80<FrameSet00fda5c0> sets28; /* +0x28: one for each key (FUN_013e71b0) */
    Array01343a80<Frame016c1128> frames40;  /* +0x40: one for each key */
    u8 unknown58[0x8];
    Frame016c1128 frame60;       /* +0x60 */
    Array01343a80<u32> values80; /* +0x80: one for each key, cleared */
    unsigned count;              /* +0x98: the number of keys */
};

/* derived names: the class whose vtable is at 0x16d6130 (seven slots: slot 1
 * 0x14482e0, slot 3 0x1448740, slot 4 0x1447300, slot 6 0x1448aa0 its own),
 * Object016d5668's shape (func_0108cf60.cpp) over Object016d6178: an int in
 * the base's tail padding at +0x9c, a vector set per pose, five zero vectors,
 * a vector of ones and four frames. Slot 3, FUN_01448740, is defined out of
 * line in func_01174d00.cpp, the class's key function, so that unit emits the
 * vtable that Object01446550's merges with. The other slots are not traced. */
class Object016d6130 : public Object016d6178 /* derived name */
{
  public:
    Object016d6130();

    virtual void FUN_01448740(FadeModel013d4610 *model, int value, unsigned count);
    virtual void slot4(); /* derived name; not traced */
    virtual void slot5(); /* derived name; not traced */
    virtual void slot6(); /* derived name; not traced */

  private:
    int unknown9c;                               /* +0x9c: in the base's tail padding */
    Array01343a80<VectorSet01404660> vectorSets; /* +0xa0: five */
    Array01343a80<ZeroVector013ef6b0> vectorsb8; /* +0xb8: five */
    Vec4 unknownd0;                              /* +0xd0: ones */
    Frame016c1128 framese0[4];                   /* +0xe0 */
};

/* the vector sets' array made five long through its resize (FUN_0108d540),
 * the zero vectors' in line (FUN_013fb410's body over Object016d6178) */
inline Object016d6130::Object016d6130()
    : Object016d6178(5), unknown9c(0), unknownd0(_mm_set1_ps(1.0f))
{
    vectorSets.resize(5);
    vectorsb8.resize(5);
}

/* derived names: built by FUN_01446550 (called by FUN_01166b80, two of them
 * at +0x790 of Object016c17c0): over Object016d6130, four ints made -1 and
 * four frame sets, each made three frames long. No virtual of its own: its
 * vtable is the same constant as Object016d6130's, which the link stage
 * merges (FUN_01446550 stores 0x16d6140 twice, `mov [r12], r15` at 0x1446575
 * and 0x1446763; FUN_01167470 too, at 0x1167930 and 0x11679e8). */
class Object01446550 : public Object016d6130 /* derived name */
{
  public:
    Object01446550();

  private:
    int unknown160[4];                       /* +0x160: -1 */
    Array01343a80<FrameSet00fda5c0> sets170; /* +0x170: four (FUN_013e71b0) */
};

#endif
