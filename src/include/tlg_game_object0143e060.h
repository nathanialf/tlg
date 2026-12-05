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

#include "tlg_game_object01439e30.h"
#include "tlg_game_frames013fb310.h"
#include "tlg_game_object016d7eb0.h"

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
    virtual void FUN_01440550(); /* slot 1, not written */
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

/* derived names: the class whose vtable is at 0x16d6060 (the row of
 * config/vtables.derived.base.txt names it), over Object016d5fb0, laid out as
 * Object016d5eb8; its destructor FUN_0143e060 is not virtual */
class Object016d6060 : public Object016d5fb0 /* derived name */
{
  public:
    ~Object016d6060();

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
    u8 unknown108[0x28];        /* 0x130 bytes: two of them 0x130 apart in Object016c1740 */
};

/* derived names: the class whose vtable is at 0x16d6010 (the row of
 * config/vtables.derived.base.txt names it), over Object016d5fb0, laid out as
 * Object016d5eb8; its destructor FUN_0143e290 is not virtual */
class Object016d6010 : public Object016d5fb0 /* derived name */
{
  public:
    ~Object016d6010();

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
    u8 unknown108[0x28];        /* 0x130 bytes: two of them 0x130 apart in Object016c1740 */
};

/* derived names: the class whose vtable is at 0x16d5fd8 (five slots; stored
 * by FUN_0114db30 and FUN_0114f080), over Object016d5fb0: the member at
 * +0x520 of Object016c1740, its destructor held inlined (the vtable stored,
 * the blocks at +0xd0 and +0xa8 released, then the part's). Slot 1 is its
 * own (0x143fdb0); slots 3 and 4 0x1432050 and 0x1442590. 0x170 bytes to
 * the member after it. */
class Object016d5fd8 : public Object016d5fb0 /* derived name */
{
  public:
    void FUN_01440550();         /* slot 1, not written */
    virtual void FUN_01432050(); /* slot 3, not written */
    virtual void FUN_01442590(); /* slot 4, not written */

  private:
    u8 unknowna0[0x8];
    OwnedBlock05943280 blocka8; /* +0xa8 */
    u8 unknownb0[0x20];
    OwnedBlock05943280 blockd0; /* +0xd0 */
    u8 unknownd8[0x98];
};

/* derived names: a class over Object016d5fb0 that adds no slot, its vtable
 * the part's constant, merged by the link stage (as Part016d5bc8,
 * tlg_game_object0140dc00.h): the blocks at +0xa8, +0xc8, +0xe8 and +0x100,
 * released last first, then the part's. */
class Part016d5fb0 : public Object016d5fb0 /* derived name */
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

/* derived names: the member at +0x690 of Object016c1740: a class over
 * Part016d5fb0 that adds no slot either (FUN_0114db30 and FUN_0114f080 store
 * 0x16d5fc0 at +0x690 three times: this class's vtable, Part016d5fb0's and
 * the part's, one merged constant). Its destructor is held inlined: the
 * block at +0x498, then Part016d5fb0's. */
class Whole016d5fb0 : public Part016d5fb0 /* derived name */
{
  private:
    u8 unknown108[0x390];
    OwnedBlock05943280 block498; /* +0x498 */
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
    virtual void FUN_0144d0a0(); /* slot 1, not written */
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

/* derived names: the class whose vtable is at 0x16d62e8 (the row of
 * config/vtables.derived.base.txt names it), over Object016d6270, laid out as
 * Object016d5eb8; its destructor FUN_01449a40 is not virtual */
class Object016d62e8 : public Object016d6270 /* derived name */
{
  public:
    ~Object016d62e8();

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
    u8 unknown108[0x48];
};

/* derived names: the class whose vtable is at 0x16d6298 (the row of
 * config/vtables.derived.base.txt names it), over Object016d6270, laid out as
 * Object016d5eb8; its destructor FUN_01449c70 is not virtual */
class Object016d6298 : public Object016d6270 /* derived name */
{
  public:
    ~Object016d6298();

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
    u8 unknown108[0x48];
};

/* derived names: the class whose vtable is at 0x16d6358 (five slots; stored
 * by FUN_01175460 and FUN_01177b40), over Object016d6270: the member at
 * +0x5b0 of Object016c18c8, its destructor held inlined (the vtable stored,
 * the blocks at +0xd0 and +0xa8 released, then the part's). Slot 1 is its
 * own (0x1454570); slots 3 and 4 0x1432050 and 0x1454920. */
class Object016d6358 : public Object016d6270 /* derived name */
{
  public:
    void FUN_0144d0a0();         /* slot 1, not written */
    virtual void FUN_01432050(); /* slot 3, not written */
    virtual void FUN_01454920(); /* slot 4, not written */

  private:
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

/* derived names: the class whose vtable is at 0x16d6468 (the row of
 * config/vtables.derived.base.txt names it), over Object016d6408, laid out as
 * Object016d5eb8; its destructor FUN_014591d0 is not virtual */
class Object016d6468 : public Object016d6408 /* derived name */
{
  public:
    ~Object016d6468();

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
    u8 unknown108[0x48];
};

/* derived names: the class whose vtable is at 0x16d64d8 (the row of
 * config/vtables.derived.base.txt names it), over Object016d6408, laid out as
 * Object016d5eb8; its destructor FUN_01459400 is not virtual */
class Object016d64d8 : public Object016d6408 /* derived name */
{
  public:
    ~Object016d64d8();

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
    u8 unknown108[0x48];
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
    virtual void FUN_014695e0(); /* slot 1, not written */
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

/* derived names: the class whose vtable is at 0x16d6668 (the row of
 * config/vtables.derived.base.txt names it), over Object016d65f0, laid out as
 * Object016d5eb8; its destructor FUN_01467f40 is not virtual */
class Object016d6668 : public Object016d65f0 /* derived name */
{
  public:
    ~Object016d6668();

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
    u8 unknown108[0x48];
};

/* derived names: the class whose vtable is at 0x16d6618 (the row of
 * config/vtables.derived.base.txt names it), over Object016d65f0, laid out as
 * Object016d5eb8; its destructor FUN_01468170 is not virtual */
class Object016d6618 : public Object016d65f0 /* derived name */
{
  public:
    ~Object016d6618();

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
    u8 unknown108[0x48];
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

/* derived names: a class over Object016d65f0 that adds no slot, its vtable
 * the part's constant, merged by the link stage (as Part016d5fb0): the
 * blocks at +0xa8, +0xc8, +0xe8 and +0x100, released last first, then the
 * part's. */
class Part016d65f0 : public Object016d65f0 /* derived name */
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

/* derived names: the member at +0x430 of Object016c1a48: a class over
 * Part016d65f0 that adds no slot either (FUN_011be310 stores 0x16d6600 at
 * +0x430 three times: this class's vtable, Part016d65f0's and the part's,
 * one merged constant). Its destructor is held inlined: the blocks at
 * +0x1f0, +0x1d8, +0x1c0 and +0x1a8, then Part016d65f0's. */
class Whole016d65f0 : public Part016d65f0 /* derived name */
{
  private:
    u8 unknown108[0xa0];
    OwnedBlock05943280 block1a8; /* +0x1a8 */
    u8 unknown1b0[0x10];
    OwnedBlock05943280 block1c0; /* +0x1c0 */
    u8 unknown1c8[0x10];
    OwnedBlock05943280 block1d8; /* +0x1d8 */
    u8 unknown1e0[0x10];
    OwnedBlock05943280 block1f0; /* +0x1f0 */
};

#endif
