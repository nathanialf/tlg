/* src/include/tlg_game_object016c0b40.h: the class whose vtable is at
 * 0x016c0b40 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016C0B40_H
#define TLG_GAME_OBJECT016C0B40_H

#include "tlg_game_array.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_node.h"
#include "tlg_game_object00c1b7f0.h"
#include "tlg_game_object013ef2e0.h"

/* derived names: what the pointer at +0x220 of the class below leads to: an
 * object whose pointer at +0x28 holds three counted references at +0x28,
 * +0x30 and +0x38, emptied in that order by the class's destructor while
 * it is active, behind a test of that pointer (0x10061f1: `mov rax,
 * [r14+0x220]; mov r15, [rax+0x28]; test r15, r15`). The rest is not
 * traced. */
struct Refs01006120 { /* derived name */
    u8 unknown0[0x28];
    AtomicRef0045c470<Object016b9108> ref28; /* +0x28 */
    AtomicRef0045c470<Object016b9108> ref30; /* +0x30 */
    AtomicRef0045c470<Object016b9108> ref38; /* +0x38 */
};

struct Owner01006120 { /* derived name */
    u8 unknown0[0x28];
    Refs01006120 *refs28; /* +0x28 */
};

/* derived names: the class whose vtable is at 0x16c0b40
 * (config/vtables.derived.base.txt, stored by FUN_01005ce0 FUN_01006120),
 * derived from Object00c1b7f0. Its fields are traced only where its
 * destructor FUN_01006120 uses them: the shape of FUN_00f1a950
 * (leaf_00f1a950.cpp) with the members at this class's offsets;
 * the three references the object at +0x220 leads to are emptied and the object at +0x290 released while the int at +0x20c is set; the part at +0x308, the block at +0x278 and the array at +0x250 go first of the members, the block at +0x1c0 after the Name. */
class Object016c0b40 : public Object00c1b7f0, public Object013cd320 /* derived name */
{
  public:
    /* FUN_01005ce0 (func_01015800.cpp, the unit whose VECTOR_W it reads) */
    Object016c0b40(const Name &name);

    virtual ~Object016c0b40();

  private:
    u8 unknown194
        [0x24]; /* +0x194: in the tail padding of Object013cd320; zero from the constructor; not traced */

  public:
    AtomicRef0045c470<Object016b9108> owner; /* +0x1b8: a counted reference */

  private:
    Array01343a80<u8> array1c0; /* +0x1c0: the elements not traced */
    int unknown1d8;             /* +0x1d8: zero from the constructor; not traced */
    int unknown1dc;             /* +0x1dc: zero from the constructor; not traced */
    float unknown1e0[6];        /* +0x1e0: 1.0 each from the constructor; not traced */
    int unknown1f8;             /* +0x1f8: zero from the constructor; not traced */
    Name name1fc;               /* +0x1fc: set by the constructor, released by the destructor */
    bool unknown200;            /* +0x200: false from the constructor; not traced */
    int unknown204;             /* +0x204: -1 from the constructor; not traced */
    int unknown208;             /* +0x208: -1 from the constructor; not traced */
    int active20c;              /* +0x20c: cleared by the destructor where it is set */
    int unknown210;             /* +0x210: zero from the constructor; not traced */
    Registry00f516f0 *registry; /* +0x218: the array this object is entered in, or null */
    Owner01006120
        *owner220; /* +0x220: the object whose references are emptied while this one is active */
    AtomicRef0045c470<Object016b9108> held; /* +0x228: a counted reference */
    void *unknown230;                       /* +0x230: null from the constructor; not traced */
    void *unknown238;                       /* +0x238: null from the constructor; not traced */
    u8 unknown240[0x10];
    Array01343a80<Element0101ece0> array250; /* +0x250: an array of named elements */
    u8 unknown268[0x10];
    Array01343a80<u8> array278; /* +0x278: the elements not traced */
    Released0101ece0
        *object290; /* +0x290: released through its slot 3 while the object is active */
    u8 unknown298[0x8];
    Vec4 unknown2a0; /* +0x2a0: zero from the constructor; not traced */
    u8 unknown2b0[0x10];
    Vec4 unknown2c0; /* +0x2c0: VECTOR_W from the constructor; not traced */
    u8 unknown2d0[0x10];
    Vec4 unknown2e0; /* +0x2e0: zero from the constructor; not traced */
    Vec4 unknown2f0; /* +0x2f0: VECTOR_W from the constructor; not traced */
    u8 unknown300[0x8];
    Object013ef2e0 part308; /* +0x308: a member whose destructor is inlined (FUN_013ef2e0) */
};

#endif
