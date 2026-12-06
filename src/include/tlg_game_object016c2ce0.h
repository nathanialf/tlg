/* src/include/tlg_game_object016c2ce0.h: the class whose vtable is at
 * 0x016c2ce0 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016C2CE0_H
#define TLG_GAME_OBJECT016C2CE0_H

#include "tlg_game_array01343a80.h"
#include "tlg_game_node.h"
#include "tlg_game_object00c1b7f0.h"

class Base016b4560;     /* tlg_game_base016b4560.h */
struct Context016b4560; /* tlg_game_base016b4560.h */

/* derived names: the class whose vtable is at 0x016c2ce0
 * (config/vtables.derived.base.txt, stored by FUN_01271200 FUN_01271520),
 * over Object00c1b7f0 and Object013cd320: its destructor FUN_01271520 calls
 * 0x13cd320 and ends in a jump to 0xc1b7f0. Its creator FUN_012710a0 takes the
 * first type of the pair at 0x5ad7e98 and allocates 0x270 bytes. Its fields
 * are traced where its constructor FUN_01271200, its destructor FUN_01271520
 * and FUN_01275420 use them: the shape of Object016bfb28 (its constructor
 * FUN_00f6f220) with the members at this class's offsets, no array at +0x1c0
 * (the zero int there one clear with the part's tail and the owner); the
 * objects at +0x258 and +0x260 are released while the object is active. */
class Object016c2ce0 : public Object00c1b7f0, public Object013cd320 /* derived name */
{
  public:
    /* FUN_01271200 (func_012766f0.cpp, the unit whose VECTOR_W it reads) */
    Object016c2ce0(const Name &name);

    virtual ~Object016c2ce0();

  private:
    u8 unknown194
        [0x24]; /* +0x194: in the tail padding of Object013cd320; zero from the constructor; not traced */

  public:
    AtomicRef0045c470<Object016b9108> owner; /* +0x1b8: the owner, a counted reference */

  private:
    int unknown1c0;   /* +0x1c0: zero from the constructor; not traced */
    float unknown1c4; /* +0x1c4: 1.0 from the constructor; not traced */
    Name name1c8;     /* +0x1c8: set by the constructor, released by the destructor */
    bool unknown1cc;  /* +0x1cc: false from the constructor; not traced */
    int unknown1d0;   /* +0x1d0: -1 from the constructor; not traced */
    int unknown1d4;   /* +0x1d4: -1 from the constructor; not traced */
    int active1d8;    /* +0x1d8: cleared by the destructor where it is set */
    int unknown1dc;   /* +0x1dc: zero from the constructor; not traced */

  public:
    Registry00f516f0 *registry; /* +0x1e0: the array this object is entered in, or null */
    Base016b4560 *maker;        /* +0x1e8: the object whose slot 5 made it (FUN_01275080) */
    /* +0x1f0: a counted reference, the group of the context it was made in */
    AtomicRef0045c470<Object016b9108> held;

    /* called by its maker's slot 5 with the context (FUN_01275080); not traced */
    void FUN_01271940(Context016b4560 *context); /* derived name */

  private:
    void *unknown1f8; /* +0x1f8: null from the constructor; not traced */
    void *unknown200; /* +0x200: null from the constructor; not traced */
    u8 unknown208[0x10];
    Array01343a80<Element0101ece0> array218; /* +0x218: an array of named elements */
    u8 unknown230[0x10];
    Array01343a80<u8> array240; /* +0x240: the elements not traced */
    Released0101ece0
        *object258; /* +0x258: released through its slot 3 while the object is active */
    Released0101ece0
        *object260; /* +0x260: released through its slot 3 while the object is active */
};

#endif
