/* src/include/tlg_game_object016c25a0.h: the class whose vtable is at
 * 0x016c25a0 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016C25A0_H
#define TLG_GAME_OBJECT016C25A0_H

#include "tlg_game_array01343a80.h"
#include "tlg_game_node.h"
#include "tlg_game_object00c1b7f0.h"

class Base016b4560;     /* tlg_game_base016b4560.h */
struct Context016b4560; /* tlg_game_base016b4560.h */
#include "tlg_game_object00fe9c50.h"

/* derived names: the class whose vtable is at 0x016c25a0
 * (config/vtables.derived.base.txt, stored by FUN_0124e7e0 FUN_0124eb70),
 * over Object00c1b7f0 and Object013cd320: its destructor FUN_0124eb70 calls
 * 0x13cd320 and ends in a jump to 0xc1b7f0. Its creator FUN_0124e680 takes the
 * first type of the pair at 0x5ad7c58. Its fields are traced where its
 * constructor FUN_0124e7e0, its destructor FUN_0124eb70 and FUN_012529d0 use
 * them: the shape of Object016bfb28 (its constructor FUN_00f6f220) with the
 * members at this class's offsets and thirteen floats from +0x1e4; the
 * object at +0x2c8 is given up by FUN_01256320 and deleted, then the objects
 * at +0x2b8 and +0x2c0 are released, while the int at +0x234 is set; the
 * array at +0x2a0 and the array at +0x278 go first of the members, the Names
 * at +0x1e0 and +0x1dc and the array at +0x1c0 after the Name at +0x224. */
class Object016c25a0 : public Object00c1b7f0, public Object013cd320 /* derived name */
{
  public:
    /* FUN_0124e7e0 (func_0126c7f0.cpp, the unit whose VECTOR_W it reads) */
    Object016c25a0(const Name &name);

    virtual ~Object016c25a0();

  private:
    u8 unknown194
        [0x24]; /* +0x194: in the tail padding of Object013cd320; zero from the constructor; not traced */

  public:
    AtomicRef0045c470<Object016b9108> owner; /* +0x1b8: the owner, a counted reference */

  private:
    Array01343a80<u8> array1c0; /* +0x1c0: the elements not traced */
    int unknown1d8;             /* +0x1d8: zero from the constructor; not traced */
    Name name1dc;               /* +0x1dc: released by the destructor */
    Name name1e0;               /* +0x1e0: released by the destructor */
    float unknown1e4;           /* +0x1e4: 1.0 from the constructor; not traced */
    float unknown1e8;           /* +0x1e8: 1.0 from the constructor; not traced */
    float unknown1ec;           /* +0x1ec: 1.0 from the constructor; not traced */
    float unknown1f0;           /* +0x1f0: 45.0 from the constructor; not traced */
    float unknown1f4;           /* +0x1f4: 90.0 from the constructor; not traced */
    float unknown1f8;           /* +0x1f8: 120.0 from the constructor; not traced */
    float unknown1fc;           /* +0x1fc: 45.0 from the constructor; not traced */
    float unknown200;           /* +0x200: 45.0 from the constructor; not traced */
    float unknown204;           /* +0x204: 0.0 from the constructor; not traced */
    float unknown208;           /* +0x208: 20.0 from the constructor; not traced */
    float unknown20c;           /* +0x20c: 40.0 from the constructor; not traced */
    float unknown210;           /* +0x210: 45.0 from the constructor; not traced */
    float unknown214;           /* +0x214: 45.0 from the constructor; not traced */
    int unknown218;             /* +0x218: zero from the constructor; not traced */
    int unknown21c;             /* +0x21c: zero from the constructor; not traced */
    int unknown220;             /* +0x220: zero from the constructor; not traced */
    Name name224;               /* +0x224: set by the constructor, released by the destructor */
    bool unknown228;            /* +0x228: false from the constructor; not traced */
    int unknown22c;             /* +0x22c: -1 from the constructor; not traced */
    int unknown230;             /* +0x230: -1 from the constructor; not traced */
    int active234;              /* +0x234: cleared by the destructor where it is set */
    int unknown238;             /* +0x238: zero from the constructor; not traced */

  public:
    Registry00f516f0 *registry; /* +0x240: the array this object is entered in, or null */
    Base016b4560 *maker;        /* +0x248: the object whose slot 5 made it (FUN_01252630) */
    /* +0x250: a counted reference, the group of the context it was made in */
    AtomicRef0045c470<Object016b9108> held;

    /* called by its maker's slot 5 with the context (FUN_01252630); not traced */
    void FUN_0124f080(Context016b4560 *context); /* derived name */

  private:
    void *unknown258; /* +0x258: null from the constructor; not traced */
    void *unknown260; /* +0x260: null from the constructor; not traced */
    u8 unknown268[0x10];
    Array01343a80<Element0101ece0> array278; /* +0x278: an array of named elements */
    u8 unknown290[0x10];
    Array01343a80<u8> array2a0; /* +0x2a0: the elements not traced */
    Released0101ece0
        *object2b8; /* +0x2b8: released through its slot 3 while the object is active */
    Released0101ece0
        *object2c0; /* +0x2c0: released through its slot 3 while the object is active */
    Object016d74e8
        *object2c8; /* +0x2c8: given up by FUN_01256320 and deleted while the object is active */
    /* +0x2d0: not traced; 0x2e0 bytes in all (the type "soldierA_lift_Instance" is
     * registered with that size; its creator allocates it) */
    u8 unknown2d0[0x10];
};

#endif
