/* src/include/tlg_game_object016c2fc0.h: the class whose vtable is at
 * 0x016c2fc0 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016C2FC0_H
#define TLG_GAME_OBJECT016C2FC0_H

#include "tlg_game_array01343a80.h"
#include "tlg_game_node.h"
#include "tlg_game_object00c1b7f0.h"

class Base016b4560;     /* tlg_game_base016b4560.h */
struct Context016b4560; /* tlg_game_base016b4560.h */

/* derived names: the class whose vtable is at 0x016c2fc0
 * (config/vtables.derived.base.txt, stored by FUN_01295e60), over
 * Object00c1b7f0 and Object013cd320: its destructor FUN_012961d0 calls
 * 0x13cd320 and ends in a jump to 0xc1b7f0. Its creator FUN_01295d00 takes the
 * first type of the pair at 0x5ad8578 and allocates 0x320 bytes. Its fields
 * are traced where its constructor FUN_01295e60, its destructor
 * FUN_012961d0 and FUN_01299990 use them: the shape of Object016bfb28 (its
 * constructor FUN_00f6f220 the twin of this one) with the members at this
 * class's offsets, and two groups of four vectors (zero and the w axis in
 * turn) at +0x260 and +0x2d0. */
class Object016c2fc0 : public Object00c1b7f0, public Object013cd320 /* derived name */
{
  public:
    /* FUN_01295e60 (func_01299ce0.cpp, the unit whose VECTOR_W it reads) */
    Object016c2fc0(const Name &name);

    virtual ~Object016c2fc0();

  private:
    u8 unknown194
        [0x24]; /* +0x194: in the tail padding of Object013cd320; zero from the constructor; not traced */

  public:
    AtomicRef0045c470<Object016b9108> owner; /* +0x1b8: the owner, a counted reference */

  private:
    Array01343a80<u8> array1c0; /* +0x1c0: the elements not traced */
    int unknown1d8;             /* +0x1d8: 1 from the constructor; not traced */
    Name name1dc;               /* +0x1dc: set by the constructor, released by the destructor */
    bool unknown1e0;            /* +0x1e0: false from the constructor; not traced */
    int unknown1e4;             /* +0x1e4: -1 from the constructor; not traced */
    int unknown1e8;             /* +0x1e8: -1 from the constructor; not traced */
    int active1ec;              /* +0x1ec: cleared by the destructor where it is set */
    int unknown1f0;             /* +0x1f0: zero from the constructor; not traced */

  public:
    Registry00f516f0 *registry; /* +0x1f8: the array this object is entered in, or null */
    Base016b4560 *maker;        /* +0x200: the object whose slot 5 made it (FUN_012995f0) */
    /* +0x208: a counted reference, the group of the context it was made in */
    AtomicRef0045c470<Object016b9108> held;

    /* called by its maker's slot 5 with the context (FUN_012995f0); not traced */
    void FUN_012964f0(Context016b4560 *context); /* derived name */

  private:
    void *unknown210; /* +0x210: null from the constructor; not traced */
    void *unknown218; /* +0x218: null from the constructor; not traced */
    u8 unknown220[0x20];
    void *unknown240; /* +0x240: null from the constructor; not traced */
    u8 unknown248[0x18];
    Vec4 unknown260; /* +0x260: zero from the constructor; not traced */
    Vec4 unknown270; /* +0x270: VECTOR_W from the constructor; not traced */
    Vec4 unknown280; /* +0x280: zero from the constructor; not traced */
    Vec4 unknown290; /* +0x290: VECTOR_W from the constructor; not traced */
    u8 unknown2a0[0x8];
    int unknown2a8;   /* +0x2a8: zero from the constructor; not traced */
    void *unknown2b0; /* +0x2b0: null from the constructor; not traced */
    u8 unknown2b8[0x18];
    Vec4 unknown2d0; /* +0x2d0: zero from the constructor; not traced */
    Vec4 unknown2e0; /* +0x2e0: VECTOR_W from the constructor; not traced */
    Vec4 unknown2f0; /* +0x2f0: zero from the constructor; not traced */
    Vec4 unknown300; /* +0x300: VECTOR_W from the constructor; not traced */
    u8 unknown310[0x8];
    int unknown318; /* +0x318: zero from the constructor; not traced */
};

#endif
