/* src/include/tlg_game_object016d7a28.h: the polymorphic members of the
 * classes whose destructors are 0x1281820, 0x10351b0 and 0x1016ab0 (game region;
 * docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016D7A28_H
#define TLG_GAME_OBJECT016D7A28_H

#include "tlg_types.h"
#include "tlg_game_array.h"
#include "tlg_game_block.h"
#include "tlg_game_object0140ccc0.h"
#include "tlg_game_frames013fb310.h"
#include "tlg_game_object016d7eb0.h"

/* derived names: the member whose complete destructor is 0x13f4200 (its row
 * named for it, D15): at +0xe0 of the classes below. Not polymorphic; not
 * written, and its fields are not traced. */
class Object013f4200 /* derived name */
{
  public:
    ~Object013f4200();

  private:
    u8 unknown0[0x450];
};

/* derived names: the class whose vtable is at 0x16d7a28
 * (config/vtables.derived.base.txt): three slots (FUN_013e7660,
 * FUN_01486d60, FUN_001af750), no destructor among them, the fields of
 * Object016d7eb0 (tlg_game_object016d7eb0.h). Its destructor is inlined in
 * FUN_01281820 (the vtable kept in r12). The slots are not written; the rest
 * is not traced. */
class Object016d7a28 /* derived name */
{
  public:
    /* FUN_014854f0: each array made one element for each key, then every key
     * cleared (the file's own VECTOR_W) */
    explicit Object016d7a28(unsigned count);

    virtual void slot0(); /* derived name: slot 0, FUN_013e7660 here; not traced */
    /* slot 1, FUN_01486d60 (leaf_01486d60.cpp): Object016d4d28's toLocal, the
     * same bytes */
    virtual void toLocal(int index); /* derived name */
    virtual void FUN_001af750();     /* slot 2; not traced */

  protected:
    FadeModel013d4610 *model;               /* +0x8: null from the constructor, set by slot 3 */
    Array01343a80<u32> values10;            /* +0x10: one for each key, cleared */
    Array01343a80<FrameSet00fda5c0> sets28; /* +0x28: one for each key (FUN_013e71b0) */
    Array01343a80<Frame016c1128> frames40;  /* +0x40: one for each key */
    u8 unknown58[0x8];
    Frame016c1128 frame60;       /* +0x60 */
    Array01343a80<u32> values80; /* +0x80: one for each key, cleared */
    unsigned count;              /* +0x98: the number of keys */
    int unknown9c;               /* +0x9c: set by slot 3 */
};

/* derived names: the class over it whose vtable is at 0x16d7a50
 * (config/vtables.derived.base.txt): slot 1 its own (FUN_01487000), slot 3
 * too (FUN_014873b0). Its destructor, inlined in FUN_01281820 (the member at
 * +0xc40), stores that vtable and releases the block at +0xa8 before its
 * base's. The slots are not written; the rest is not traced. */
class Object016d7a50 : public Object016d7a28 /* derived name */
{
  public:
    virtual void toLocal(int index); /* derived name: slot 1, FUN_01487000 here; not traced */
    /* slot 3: the model and two values kept, then each key's frame set
     * made `frames` frames long (func_0128dc30.cpp, the unit of the VECTOR_W
     * its frames are built from) */
    virtual void FUN_014873b0(FadeModel013d4610 *model, unsigned frames, int value9c, int valuea0);

  private:
    int unknowna0; /* +0xa0: set by slot 3 */
    u8 unknowna4[0x4];
    OwnedBlock05943280 blocka8; /* +0xa8 */
};

/* derived names: the class whose vtable is at 0x16d7a88
 * (config/vtables.derived.base.txt; slots FUN_013e8390, FUN_013e84b0,
 * FUN_001af750, FUN_01486be0): its destructor, inlined in FUN_01281820 (the
 * member at +0x250), stores the vtable and destroys the parts at +0x530
 * (FUN_013e8670) and +0xe0 (FUN_013f4200). The slots are not written; the
 * rest is not traced. */
class Object016d7a88 /* derived name */
{
  public:
    virtual void FUN_013e8390(); /* slot 0; not traced */
    virtual void FUN_013e84b0(); /* slot 1; not traced */
    virtual void FUN_001af750(); /* slot 2; not traced */
    virtual void FUN_01486be0(); /* slot 3; not traced */

  private:
    u8 unknown8[0xd8];
    Object013f4200 parte0;  /* +0xe0 */
    Object013e8670 part530; /* +0x530 */
};

/* derived names: the class whose vtable is at 0x16d5498
 * (config/vtables.derived.base.txt): three slots (FUN_013e7660,
 * FUN_013f5820, FUN_001af750), no destructor among them, the fields of
 * Object016d7eb0 (tlg_game_object016d7eb0.h). Its destructor is inlined in
 * FUN_010351b0 (the vtable kept in r12). The slots are not written; the rest
 * is not traced. */
class Object016d5498 /* derived name */
{
  public:
    /* FUN_013f3ee0: each array made one element for each key, then every key
     * cleared (the file's own VECTOR_W) */
    explicit Object016d5498(unsigned count);

    virtual void slot0(); /* derived name: slot 0, FUN_013e7660 here; not traced */
    /* slot 1, FUN_013f5820 (leaf_013f5820.cpp): Object016d4d28's toLocal, the
     * same bytes */
    virtual void toLocal(int index); /* derived name */
    virtual void FUN_001af750();     /* slot 2; not traced */

  protected:
    FadeModel013d4610 *model;               /* +0x8: null from the constructor, set by slot 3 */
    Array01343a80<u32> values10;            /* +0x10: one for each key, cleared */
    Array01343a80<FrameSet00fda5c0> sets28; /* +0x28: one for each key (FUN_013e71b0) */
    Array01343a80<Frame016c1128> frames40;  /* +0x40: one for each key */
    u8 unknown58[0x8];
    Frame016c1128 frame60;       /* +0x60 */
    Array01343a80<u32> values80; /* +0x80: one for each key, cleared */
    unsigned count;              /* +0x98: the number of keys */
    int unknown9c;               /* +0x9c: set by slot 3 */
};

/* derived names: the class over it whose vtable is at 0x16d54c0
 * (config/vtables.derived.base.txt): slot 1 its own (FUN_013f5ac0), slot 3
 * too (FUN_013f5e70). Its destructor, inlined in FUN_010351b0 (the member at
 * +0xc60), stores that vtable and releases the block at +0xa8 before its
 * base's. The slots are not written; the rest is not traced. */
class Object016d54c0 : public Object016d5498 /* derived name */
{
  public:
    virtual void toLocal(int index); /* derived name: slot 1, FUN_013f5ac0 here; not traced */
    /* slot 3: the model and two values kept, then each key's frame set
     * made `frames` frames long (func_01046bb0.cpp, the unit of the VECTOR_W
     * its frames are built from) */
    virtual void FUN_013f5e70(FadeModel013d4610 *model, unsigned frames, int value9c, int valuea0);

  private:
    int unknowna0; /* +0xa0: set by slot 3 */
    u8 unknowna4[0x4];
    OwnedBlock05943280 blocka8; /* +0xa8 */
};

/* derived names: the class whose vtable is at 0x16d54f8
 * (config/vtables.derived.base.txt; slots FUN_013e8390, FUN_013e84b0,
 * FUN_001af750, FUN_013f56a0): its destructor, inlined in FUN_010351b0 (the
 * member at +0x270), stores the vtable and destroys the parts at +0x530
 * (FUN_013e8670) and +0xe0 (FUN_013f4200). The slots are not written; the
 * rest is not traced. */
class Object016d54f8 /* derived name */
{
  public:
    virtual void FUN_013e8390(); /* slot 0; not traced */
    virtual void FUN_013e84b0(); /* slot 1; not traced */
    virtual void FUN_001af750(); /* slot 2; not traced */
    virtual void FUN_013f56a0(); /* slot 3; not traced */

  private:
    u8 unknown8[0xd8];
    Object013f4200 parte0;  /* +0xe0 */
    Object013e8670 part530; /* +0x530 */
};

/* derived names: the class whose vtable is at 0x16d52c8
 * (config/vtables.derived.base.txt): three slots (FUN_013e7660,
 * FUN_013f0120, FUN_001af750), no destructor among them, the fields of
 * Object016d7eb0 (tlg_game_object016d7eb0.h). Its destructor is inlined in
 * FUN_01016ab0 (the vtable kept in r12). The slots are not written; the rest
 * is not traced. */
class Object016d52c8 /* derived name */
{
  public:
    /* FUN_013ef390: each array made one element for each key, then every key
     * cleared (the file's own VECTOR_W) */
    explicit Object016d52c8(unsigned count);

    virtual void slot0(); /* derived name: slot 0, FUN_013e7660 here; not traced */
    /* slot 1, FUN_013f0120 (leaf_013f0120.cpp): Object016d4d28's toLocal, the
     * same bytes */
    virtual void toLocal(int index); /* derived name */
    virtual void FUN_001af750();     /* slot 2; not traced */

  protected:
    FadeModel013d4610 *model;               /* +0x8: null from the constructor, set by slot 3 */
    Array01343a80<u32> values10;            /* +0x10: one for each key, cleared */
    Array01343a80<FrameSet00fda5c0> sets28; /* +0x28: one for each key (FUN_013e71b0) */
    Array01343a80<Frame016c1128> frames40;  /* +0x40: one for each key */
    u8 unknown58[0x8];
    Frame016c1128 frame60;       /* +0x60 */
    Array01343a80<u32> values80; /* +0x80: one for each key, cleared */
    unsigned count;              /* +0x98: the number of keys */
    int unknown9c;               /* +0x9c: set by slot 3 */
};

/* derived names: the class over it whose vtable is at 0x16d52f0
 * (config/vtables.derived.base.txt): slot 1 its own (FUN_013f03c0), slot 3
 * too (FUN_013f0770). Its destructor, inlined in FUN_01016ab0 (the member at
 * +0x2b0), stores that vtable and releases the block at +0xa8 before its
 * base's. The slots are not written; the rest is not traced. */
class Object016d52f0 : public Object016d52c8 /* derived name */
{
  public:
    virtual void toLocal(int index); /* derived name: slot 1, FUN_013f03c0 here; not traced */
    /* slot 3: the model and two values kept, then each key's frame set
     * made `frames` frames long (func_0101dcc0.cpp, the unit of the VECTOR_W
     * its frames are built from) */
    virtual void FUN_013f0770(FadeModel013d4610 *model, unsigned frames, int value9c, int valuea0);

  private:
    int unknowna0; /* +0xa0: set by slot 3 */
    u8 unknowna4[0x4];
    OwnedBlock05943280 blocka8; /* +0xa8 */
};

/* derived names: the class over Object016d52c8 whose vtable is at 0x16d5288
 * (config/vtables.derived.base.txt): slot 1 its base's, slot 3 its own
 * (FUN_013f0fa0). The rest is not traced. */
class Object016d5288 : public Object016d52c8 /* derived name */
{
  public:
    /* slot 3: the model and three values kept, then each key's frame set
     * made `frames` frames long (func_0101dcc0.cpp, the unit of the VECTOR_W its
     * frames are built from) */
    virtual void FUN_013f0fa0(FadeModel013d4610 *model, int value9c, unsigned frames, int valuea0,
                              int valuea4);

  private:
    int unknowna0; /* +0xa0: set by slot 3 */
    int unknowna4; /* +0xa4: set by slot 3 */
};

/* derived names: the class over Object016d5498 whose vtable is at 0x16d5458
 * (config/vtables.derived.base.txt): slot 1 its base's, slot 3 its own
 * (FUN_013f66a0). The rest is not traced. */
class Object016d5458 : public Object016d5498 /* derived name */
{
  public:
    /* slot 3: the model and three values kept, then each key's frame set
     * made `frames` frames long (func_01046bb0.cpp, the unit of the VECTOR_W its
     * frames are built from) */
    virtual void FUN_013f66a0(FadeModel013d4610 *model, int value9c, unsigned frames, int valuea0,
                              int valuea4);

  private:
    int unknowna0; /* +0xa0: set by slot 3 */
    int unknowna4; /* +0xa4: set by slot 3 */
};

/* derived names: the class over Object016d7a28 whose vtable is at 0x16d79e8
 * (config/vtables.derived.base.txt): slot 1 its base's, slot 3 its own
 * (FUN_01487be0). The rest is not traced. */
class Object016d79e8 : public Object016d7a28 /* derived name */
{
  public:
    /* slot 3: the model and three values kept, then each key's frame set
     * made `frames` frames long (func_0128dc30.cpp, the unit of the VECTOR_W its
     * frames are built from) */
    virtual void FUN_01487be0(FadeModel013d4610 *model, int value9c, unsigned frames, int valuea0,
                              int valuea4);

  private:
    int unknowna0; /* +0xa0: set by slot 3 */
    int unknowna4; /* +0xa4: set by slot 3 */
};

#endif
