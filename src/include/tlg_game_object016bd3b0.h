/* src/include/tlg_game_object016bd3b0.h: the class whose vtable is at
 * 0x16bd3b0 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016BD3B0_H
#define TLG_GAME_OBJECT016BD3B0_H

#include "tlg_game_jsdesc.h"
#include "tlg_game_object016b7840.h"
#include "tlg_game_shared.h"

/* derived names: a set of references at +0xd0 of the class below, five of
 * 0x88 bytes: one to a texture and sixteen to shared objects, plain
 * pointers dropped by FUN_00df1030 (the loop at 0xdf11a0) */
struct Set016bd3b0 /* derived name */
{
    Object016b7840 *counted; /* +0x0: made by the constructor's creator (FUN_00b981a0) */
    JsUnknown *shared8;      /* +0x8 */
    JsUnknown *shared10;     /* +0x10 */
    JsUnknown *shared18;     /* +0x18 */
    JsUnknown *shared20;     /* +0x20 */
    JsUnknown *shared28;     /* +0x28 */
    JsUnknown *shared30;     /* +0x30 */
    JsUnknown *shared38;     /* +0x38 */
    JsUnknown *shared40;     /* +0x40 */
    JsUnknown *shared48;     /* +0x48 */
    JsUnknown *shared50;     /* +0x50 */
    JsUnknown *shared58;     /* +0x58 */
    JsUnknown *shared60;     /* +0x60 */
    JsUnknown *shared68;     /* +0x68 */
    JsUnknown *shared70;     /* +0x70 */
    JsUnknown *shared78;     /* +0x78 */
    JsUnknown *shared80;     /* +0x80 */
};

/* derived names: an entry at +0x380 of the class below, sixteen of 0x28
 * bytes with references to shared objects at +0x8 to +0x18, plain pointers
 * dropped by FUN_00df1030 (the loop at 0xdf10e0); the other fields are not
 * traced */
struct Entry016bd3b0 /* derived name */
{
    u8 unknown0[0x8];
    JsUnknown *shared8;  /* +0x8 */
    JsUnknown *shared10; /* +0x10 */
    JsUnknown *shared18; /* +0x18 */
    u8 unknown20[0x8];
};

/* derived names: the class whose vtable is at 0x16bd3b0
 * (config/vtables.derived.base.txt, stored by its constructor FUN_00b981a0
 * and its complete destructor FUN_00df0f40; home ComputeInterface.cpp, as
 * leaf_00df2f80.cpp reads it): four shared objects held at +0x30, +0x60,
 * +0xc0 and +0x630, dropped by the destructor last first after it hands
 * the object to releaseResources (FUN_00df1030, also called by
 * FUN_00b8e610 at 0xb8e949), which drops those and the references the
 * object holds by plain pointers: the sets at +0xd0, the entries at +0x380,
 * four at +0x600 to +0x618, two of six at +0x660 and +0x690 and two at
 * +0x650 and +0x658. FUN_00df1930, slot 1, is the deleting destructor. The
 * other members are not traced. */
class Object016bd3b0 /* derived name */
{
  public:
    /* inlined in its creator FUN_00b981a0 (0x6c0 bytes from operator new):
     * every field cleared but +0x8, +0x38, +0x68, +0xc8, the three
     * references at +0x608 to +0x618 its creator makes and +0x638 to
     * +0x648 (+0xd0 to +0x608 by one memset) */
    Object016bd3b0()
        : unknown10(), unknown40(), unknown70(), sets(), unknown378(0), entries(), shared600(0),
          unknown620(), unknown648(0), shared650(0), shared658(0), sharedA(), sharedB()
    {
    }

    virtual ~Object016bd3b0();

    void releaseResources(); /* derived name */

    /* FUN_00b981a0 (ComputeInterface.cpp): the buffers, the sets' textures
     * and the view made after construction */
    void createResources(); /* derived name */

  private:
    u8 unknown8[0x8];
    u64 unknown10[4];
    SharedRef00901550<JsUnknown> shared30; /* +0x30: 0x20 bytes of constants */
    u8 unknown38[0x8];
    u64 unknown40[4];
    SharedRef00901550<JsUnknown> shared60; /* +0x60: 0x20 bytes of constants */
    u8 unknown68[0x8];
    u64 unknown70[10];
    SharedRef00901550<JsUnknown> sharedc0; /* +0xc0: 0x50 bytes of constants */
    u8 unknownc8[0x8];
    Set016bd3b0 sets[5]; /* +0xd0 */
    u64 unknown378;
    Entry016bd3b0 entries[16]; /* +0x380 */
    JsUnknown *shared600;      /* +0x600 */
    JsUnknown *shared608;      /* +0x608: a buffer of 0x80000 bytes for unordered access */
    JsUnknown *shared610;      /* +0x610: its staging copy, read and written by the CPU */
    View01324860 *shared618;   /* +0x618: the buffer's unordered access view */
    u64 unknown620[2];
    SharedRef00901550<JsUnknown> shared630; /* +0x630: 0x10 bytes of constants */
    u8 unknown638[0x10];
    u64 unknown648;
    JsUnknown *shared650;  /* +0x650 */
    JsUnknown *shared658;  /* +0x658 */
    JsUnknown *sharedA[6]; /* +0x660 */
    JsUnknown *sharedB[6]; /* +0x690 */
};

static_assert(sizeof(Object016bd3b0) == 0x6c0, "Object016bd3b0: FUN_00b981a0's operator new");

#endif
