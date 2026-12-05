/* src/include/tlg_game_object0140dc00.h: six track classes of the shape of
 * Object016d5eb8 (tlg_game_object01439e30.h), whose destructors 0x140d9d0,
 * 0x140dc00, 0x14163d0, 0x1416600, 0x141d4f0 and 0x141d720 are FUN_01439e30's bytes
 * under their own vtables (game region; docs/TARGETS.md). Every name here is
 * derived. */
#ifndef TLG_GAME_OBJECT0140DC00_H
#define TLG_GAME_OBJECT0140DC00_H

#include "tlg_types.h"
#include "tlg_game_array.h"
#include "tlg_game_block.h"
#include "tlg_game_frames013fb310.h"
#include "tlg_game_object016d7eb0.h"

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
    virtual void FUN_01410520(); /* slot 1, not written */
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

/* derived names: the class whose vtable is at 0x16d5a70 (stored by FUN_010d9730), over
 * Object016d5a48: the fields of Object016d5eb8. Its destructor FUN_0140dc00 is
 * not virtual (no slot holds it); it releases the block of the array of
 * ints at +0xf0 and the block at +0xc8, then its part's. */
class Object016d5a70 : public Object016d5a48 /* derived name */
{
  public:
    ~Object016d5a70();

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
    u8 unknown108[0x28];        /* 0x130 bytes: two of them 0x130 apart in Object016c1520 */
};

/* derived names: the class whose vtable is at 0x16d5ac0 (stored by FUN_010d9730), over
 * Object016d5a48: the fields of Object016d5eb8. Its destructor FUN_0140d9d0 is
 * not virtual (no slot holds it); it releases the block of the array of
 * ints at +0xf0 and the block at +0xc8, then its part's. */
class Object016d5ac0 : public Object016d5a48 /* derived name */
{
  public:
    ~Object016d5ac0();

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
    u8 unknown108[0x28];        /* 0x130 bytes: two of them 0x130 apart in Object016c1520 */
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
    void FUN_01410520();         /* slot 1, not written */
    virtual void FUN_01432050(); /* slot 3, not written */
    virtual void FUN_01411f00(); /* slot 4, not written */

  private:
    u8 unknowna0[0x8];
    OwnedBlock05943280 blocka8; /* +0xa8 */
    u8 unknownb0[0x20];
    OwnedBlock05943280 blockd0; /* +0xd0 */
    u8 unknownd8[0x198];
};

/* derived names: the member at +0x59a0 of Object016c1520: a class over
 * Object016d5a48 that adds no slot, its vtable the part's constant, merged
 * by the link stage (FUN_010d9730 and FUN_010db160 store 0x16d5a58 at
 * +0x59a0 twice; Part016d5bc8 below). Its destructor is held inlined: the
 * blocks at +0x100, +0xe8, +0xc8 and +0xa8, then the part's. 0x1d0 bytes to
 * the member after it. */
class Part016d5a48 : public Object016d5a48 /* derived name */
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
    u8 unknown108[0xc8];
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
    virtual void FUN_01418460(); /* slot 1, not written */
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

/* derived names: the class whose vtable is at 0x16d5c40 (stored by FUN_010f2e40), over
 * Object016d5bc8: the fields of Object016d5eb8. Its destructor FUN_014163d0 is
 * not virtual (no slot holds it); it releases the block of the array of
 * ints at +0xf0 and the block at +0xc8, then its part's. */
class Object016d5c40 : public Object016d5bc8 /* derived name */
{
  public:
    ~Object016d5c40();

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
    u8 unknown108[0x38];        /* 0x140 bytes: two of them 0x140 apart in Object016c15c0 */
};

/* derived names: the class whose vtable is at 0x16d5bf0 (stored by FUN_010f2e40), over
 * Object016d5bc8: the fields of Object016d5eb8. Its destructor FUN_01416600 is
 * not virtual (no slot holds it); it releases the block of the array of
 * ints at +0xf0 and the block at +0xc8, then its part's. */
class Object016d5bf0 : public Object016d5bc8 /* derived name */
{
  public:
    ~Object016d5bf0();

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
    u8 unknown108[0x38];        /* 0x140 bytes: two of them 0x140 apart in Object016c15c0 */
};

/* derived names: the class whose vtable is at 0x16d5b90 (five slots; stored
 * by FUN_010f2e40 and FUN_010f3d10), over Object016d5bc8: the member at
 * +0x2a0 of Object016c15c0, whose destructor holds this class's destructor
 * inlined (the vtable stored, the blocks at +0xd0 and +0xa8 released, then
 * the part's). Slot 1 is its own (0x1419910); slots 3 and 4 0x1432050 and
 * 0x1419cc0. 0x140 bytes to the member after it. */
class Object016d5b90 : public Object016d5bc8 /* derived name */
{
  public:
    void FUN_01418460();         /* slot 1, not written */
    virtual void FUN_01432050(); /* slot 3, not written */
    virtual void FUN_01419cc0(); /* slot 4, not written */

  private:
    u8 unknowna0[0x8];
    OwnedBlock05943280 blocka8; /* +0xa8 */
    u8 unknownb0[0x20];
    OwnedBlock05943280 blockd0; /* +0xd0 */
    u8 unknownd8[0x68];
};

/* derived names: the member at +0x3e0 of Object016c15c0: a class over
 * Object016d5bc8 that adds no slot, so its vtable is the same constant as
 * the part's, which the link stage merged (the constructor FUN_010f2e40 and
 * the destructor FUN_010f3d10 each store 0x16d5bd8 at +0x3e0 twice, the
 * class's and the part's). Its destructor is held inlined: the blocks at
 * +0x100, +0xe8, +0xc8 and +0xa8 released, then the part's. 0x1f0 bytes to
 * the member after it. */
class Part016d5bc8 : public Object016d5bc8 /* derived name */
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
    u8 unknown108[0xe8];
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
    virtual void FUN_0142eab0(); /* slot 1, not written */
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

/* derived names: the class whose vtable is at 0x16d5dc0 (stored by FUN_0110cc00), over
 * Object016d5ce0: the fields of Object016d5eb8. Its destructor FUN_0141d4f0 is
 * not virtual (no slot holds it); it releases the block of the array of
 * ints at +0xf0 and the block at +0xc8, then its part's. */
class Object016d5dc0 : public Object016d5ce0 /* derived name */
{
  public:
    ~Object016d5dc0();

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
    u8 unknown108[0x28];        /* 0x130 bytes: 0x130 apart at +0x1540 of Object016c1640 */
};

/* derived names: the class whose vtable is at 0x16d5d70 (stored by FUN_0110cc00), over
 * Object016d5ce0: the fields of Object016d5eb8. Its destructor FUN_0141d720 is
 * not virtual (no slot holds it); it releases the block of the array of
 * ints at +0xf0 and the block at +0xc8, then its part's. */
class Object016d5d70 : public Object016d5ce0 /* derived name */
{
  public:
    ~Object016d5d70();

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
    u8 unknown108[0x28];        /* 0x130 bytes: 0x130 apart at +0x1540 of Object016c1640 */
};

/* derived names: the member at +0xf40 of Object016c1640, under
 * Object016d5cb0: a class over Object016d5ce0 that adds no slot, so its vtable
 * is the part's constant, merged by the link stage (as Part016d6270): the
 * blocks at +0xa8, +0xc8, +0xe8 and +0x100, released last first, then the
 * part's (FUN_0110f120 stores 0x16d5cf0 at +0xf40 twice). */
class Part016d5ce0 : public Object016d5ce0 /* derived name */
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

/* derived names: the class whose vtable is at 0x16d5cb0 (four slots, slot 3
 * 0x1431a70 its own; stored by FUN_0110cc00), over Part016d5ce0: the member at
 * +0xf40 of Object016c1640. Its destructor is held inlined: the block at
 * +0x1a8, then Part016d5ce0's. The slots are not traced. */
class Object016d5cb0 : public Part016d5ce0 /* derived name */
{
  public:
    virtual void slot3(); /* derived name; not traced */

  private:
    u8 unknown108[0xa0];
    OwnedBlock05943280 block1a8; /* +0x1a8 */
};

/* derived names: the class whose vtable is at 0x16d5d38 (five slots: slot 1
 * 0x1431ca0, slots 3 and 4 its own; stored by FUN_0110cc00), over
 * Object016d5ce0: the member at +0x1370 of Object016c1640. Its destructor is
 * held inlined: the blocks at +0xd0 and +0xa8, then the part's. The slots are
 * not traced. */
class Object016d5d38 : public Object016d5ce0 /* derived name */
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

#endif
