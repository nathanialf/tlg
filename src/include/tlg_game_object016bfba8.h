/* src/include/tlg_game_object016bfba8.h: the class whose vtable is at
 * 0x016bfba8 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016BFBA8_H
#define TLG_GAME_OBJECT016BFBA8_H

#include "tlg_game_array.h"
#include "tlg_game_block.h"
#include "tlg_game_node.h"
#include "tlg_game_object00c1b7f0.h"
#include "tlg_game_object013d35e0.h"
#include "tlg_game_object013da160.h"
#include "tlg_game_slot013672d0.h"
#include "tlg_game_object016c7020.h"

/* derived names: an object of the array at +0x690 of the class below, each
 * deleted while it is active: an array at +0x8 of 24-byte elements, each
 * an array whose block is released (0xf71610: `mov eax, r12d; lea rax,
 * [rax+rax*2]` and the release of the block at [rcx+rax*8]). The rest is
 * not traced. The inner arrays hold entries of this holder's own kind
 * (an instantiation of its own: the base has its destructor inlined). */
struct Entry00f71430 { /* derived name: nothing of it is traced */
    int unknown0;
};

struct Holder00f71430 { /* derived name */
    u8 unknown0[0x8];
    Array05943280<Array05943280<Entry00f71430>> lists8; /* +0x8 */
};

extern Object016c7020 *D_5945e00; /* derived name: the slots' names (leaf_013668d0.cpp) */
extern const char D_15c90ef[11];  /* "ledge_hang" */

/* derived names: the member at +0x3c0 whose vtable is at 0x16d3bc0
 * (config/vtables.derived.base.txt, stored by FUN_00f70e20 alone): four
 * pairs of a zero vector and the including unit's VECTOR_W, then the bits
 * of the slot named by the string at 0x15c90ef (FUN_00d0c9f0 on the slots
 * at 0x5945e00). Its virtual functions are not traced. */
class Object016d3bc0 /* derived name */
{
  public:
    Object016d3bc0()
        : unknown10(_mm_setzero_ps()), unknown20(VECTOR_W.v), unknown30(_mm_setzero_ps()),
          unknown40(VECTOR_W.v), unknown50(_mm_setzero_ps()), unknown60(VECTOR_W.v),
          unknown70(_mm_setzero_ps()), unknown80(VECTOR_W.v), bits90(D_5945e00->bits(D_15c90ef))
    {
    }

    virtual void slot0(); /* not traced */

  private:
    Vec4 unknown10; /* +0x10 */
    Vec4 unknown20; /* +0x20 */
    Vec4 unknown30; /* +0x30 */
    Vec4 unknown40; /* +0x40 */
    Vec4 unknown50; /* +0x50 */
    Vec4 unknown60; /* +0x60 */
    Vec4 unknown70; /* +0x70 */
    Vec4 unknown80; /* +0x80 */
    u32 bits90;     /* +0x90 */
};

/* derived names: the class whose vtable is at 0x16bfba8
 * (config/vtables.derived.base.txt, stored by FUN_00f70e20 FUN_00f71430),
 * derived from Object00c1b7f0. Its fields are traced only where its
 * destructor FUN_00f71430 uses them: the shape of FUN_00f1a950
 * (leaf_00f1a950.cpp) with the members at this class's offsets;
 * while the int at +0x234 is set the objects at +0x2b8 and +0x2c0 are released, FUN_013d6920 is called on the parts at +0x4b0 and +0x590, the object at +0x680 is deleted and the objects of the array at +0x690 deleted and the array emptied; then the members go, last first. */
class Object016bfba8 : public Object00c1b7f0, public Object013cd320 /* derived name */
{
  public:
    /* FUN_00f70e20 (func_00f84b30.cpp, the unit whose VECTOR_W it reads) */
    Object016bfba8(const Name &name);
    virtual ~Object016bfba8();

  private:
    u8 unknown194
        [0x24]; /* +0x194: in the tail padding of Object013cd320; zero from the constructor; not traced */
  public:
    AtomicRef0045c470<Object016b9108> owner; /* +0x1b8: a counted reference */

  private:
    /* +0x1c0: an array whose block the destructor releases whole; its
     * element is not traced */
    Array01343a80<u32> array1c0;
    int unknown1d8;             /* +0x1d8: zero from the constructor; not traced */
    Float4 unknown1dc;          /* +0x1dc: ones from the constructor; not traced */
    float unknown1ec;           /* +0x1ec: 1.0f from the constructor; not traced */
    float unknown1f0;           /* +0x1f0: 1.0f from the constructor; not traced */
    int unknown1f4;             /* +0x1f4: zero from the constructor; not traced */
    int unknown1f8;             /* +0x1f8: 20 from the constructor; not traced */
    int unknown1fc;             /* +0x1fc: zero from the constructor; not traced */
    int unknown200;             /* +0x200: zero from the constructor; not traced */
    int unknown204;             /* +0x204: zero from the constructor; not traced */
    float unknown208;           /* +0x208: 45.0f from the constructor; not traced */
    float unknown20c;           /* +0x20c: 1.0f from the constructor; not traced */
    float unknown210;           /* +0x210: 0.02f from the constructor; not traced */
    int unknown214;             /* +0x214: zero from the constructor; not traced */
    int unknown218;             /* +0x218: zero from the constructor; not traced */
    int unknown21c;             /* +0x21c: zero from the constructor; not traced */
    int unknown220;             /* +0x220: 1 from the constructor; not traced */
    Name name224;               /* +0x224: set by the constructor, released by the destructor */
    bool unknown228;            /* +0x228: false from the constructor; not traced */
    int unknown22c;             /* +0x22c: -1 from the constructor; not traced */
    int unknown230;             /* +0x230: -1 from the constructor; not traced */
    int active234;              /* +0x234: cleared by the destructor where it is set */
    int unknown238;             /* +0x238: zero from the constructor; not traced */
    Registry00f516f0 *registry; /* +0x240: the array this object is entered in, or null */
    void *unknown248;           /* +0x248: not traced */
    AtomicRef0045c470<Object016b9108> held; /* +0x250: a counted reference */
    void *unknown258;                       /* +0x258: null from the constructor; not traced */
    void *unknown260;                       /* +0x260: null from the constructor; not traced */
    u8 unknown268[0x10];
    Array01343a80<Element0101ece0> array278; /* +0x278: an array of named elements */
    u8 unknown290[0x10];
    /* +0x2a0: an array whose block the destructor releases whole; its
     * element is not traced */
    Array01343a80<u32> array2a0;
    Released0101ece0
        *object2b8; /* +0x2b8: released through its slot 3 while the object is active */
    Released0101ece0
        *object2c0; /* +0x2c0: released through its slot 3 while the object is active */
    u8 unknown2c8[0x8];
    /* +0x2d0: an array whose block the destructor releases whole; its
     * element is not traced */
    Array01343a80<u32> array2d0;
    u8 unknown2e8[0x8];
    /* +0x2f0: a record reset by the constructor (`lea rdi, [rbx+0x2f0];
     * call 0x1361760`); its name at +0x358 is released by the destructor */
    Slot013672d0 slot2f0;
    u8 unknown3b0[0x10];
    Object016d3bc0 part3c0; /* +0x3c0 */
    Object013da160 part460; /* +0x460: a member whose destructor is inlined (FUN_013da160) */
    /* +0x490: zero from the constructor, a store of its own where the two
     * ints after it are one (`mov dword [rbx+0x490], 0; mov qword
     * [rbx+0x494], 0xffffffff00000000` at 0xf7124f): not an int */
    float unknown490;
    int unknown494; /* +0x494: zero from the constructor; not traced */
    int unknown498; /* +0x498: -1 from the constructor; not traced */
    int unknown49c; /* +0x49c: 1 from the constructor; not traced */
    u8 unknown4a0[0x10];
    /* +0x4b0: two members destroyed by FUN_013d6ba0, an array: destroyed last
     * first with the array's start formed before the first destructor (`lea
     * rdi, [r14+0x590]; lea rbx, [r14+0x4b0]; call 0x13d6ba0` at 0xf71817);
     * FUN_013d6920 is called on each while the object is active */
    Object013d6ba0 parts4b0[2];
    int unknown670; /* +0x670: 2 from the constructor; not traced */
    u8 unknown674[0xc];
    Owned00f71430 *object680; /* +0x680: deleted while the object is active */
    int unknown688;           /* +0x688: zero from the constructor; not traced */
    Array01343a80<Holder00f71430 *>
        array690; /* +0x690: an array whose objects are deleted and which is emptied while the object is active */
};

/* the two parts' constructor: zeros, the including unit's VECTOR_W at
 * +0x70, 0 and -1 after it (one 8-byte store, 0xf71296), zeros to +0xd8 */
inline Object013d6ba0::Object013d6ba0()
    : unknown0(), unknown70(VECTOR_W.v), unknown80(0), unknown84(-1), unknown98(), ownedc0(0),
      unknownd0(0)
{
}

#endif
