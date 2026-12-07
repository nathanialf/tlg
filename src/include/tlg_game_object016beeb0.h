/* src/include/tlg_game_object016beeb0.h: the class whose vtable is at
 * 0x016beeb0 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016BEEB0_H
#define TLG_GAME_OBJECT016BEEB0_H

#include "tlg_game_array.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_node.h"
#include "tlg_game_object00c1b7f0.h"
#include "tlg_game_object011f7800.h"

/* derived names: the class whose vtable is at 0x16beeb0
 * (config/vtables.derived.base.txt, stored by FUN_00f2b8b0 FUN_00f2bd20),
 * derived from Object00c1b7f0. Its fields are traced only where its
 * destructor FUN_00f2bd20 uses them: the shape of FUN_00f1a950
 * (leaf_00f1a950.cpp) with the members at this class's offsets;
 * while the int at +0x220 is set the objects at +0x2f8 and +0x2f0 are released, the entries' objects of the array at +0x290 deleted and the array emptied, and the four references from +0x268 emptied; the blocks from +0x338, the block at +0x2d8, the arrays at +0x2b0 and +0x290 and the four references go first of the members. */
class Object016beeb0 : public Object00c1b7f0, public Object013cd320 /* derived name */
{
  public:
    /* FUN_00f2b8b0 (func_00f509e0.cpp, the unit whose VECTOR_W it reads) */
    Object016beeb0(const Name &name);

    virtual ~Object016beeb0();

  private:
    u8 unknown194
        [0x24]; /* +0x194: in the tail padding of Object013cd320; zero from the constructor; not traced */
  public:
    AtomicRef0045c470<Object016b9108> owner; /* +0x1b8: a counted reference */

  private:
    int unknown1c0; /* +0x1c0: zero from the constructor (one clear with the part's tail); not traced */
    int unknown1c4;             /* +0x1c4: zero from the constructor; not traced */
    int unknown1c8;             /* +0x1c8: zero from the constructor; not traced */
    float unknown1cc;           /* +0x1cc: 1.0 from the constructor; not traced */
    float unknown1d0;           /* +0x1d0: 1.0 from the constructor; not traced */
    int unknown1d4;             /* +0x1d4: 1 from the constructor; not traced */
    int unknown1d8;             /* +0x1d8: 1 from the constructor; not traced */
    float unknown1dc;           /* +0x1dc: 0.3 from the constructor; not traced */
    float unknown1e0;           /* +0x1e0: 0.4 from the constructor; not traced */
    float unknown1e4;           /* +0x1e4: 0.6 from the constructor; not traced */
    float unknown1e8;           /* +0x1e8: 0.8 from the constructor; not traced */
    float unknown1ec;           /* +0x1ec: 1.0 from the constructor; not traced */
    float unknown1f0;           /* +0x1f0: 40.0 from the constructor; not traced */
    int unknown1f4;             /* +0x1f4: zero from the constructor; not traced */
    int unknown1f8;             /* +0x1f8: zero from the constructor; not traced */
    int unknown1fc;             /* +0x1fc: zero from the constructor; not traced */
    int unknown200;             /* +0x200: zero from the constructor; not traced */
    int unknown204;             /* +0x204: zero from the constructor; not traced */
    int unknown208;             /* +0x208: zero from the constructor; not traced */
    int unknown20c;             /* +0x20c: zero from the constructor; not traced */
    Name name210;               /* +0x210: set by the constructor, released by the destructor */
    bool unknown214;            /* +0x214: false from the constructor; not traced */
    int unknown218;             /* +0x218: -1 from the constructor; not traced */
    int unknown21c;             /* +0x21c: -1 from the constructor; not traced */
    int active220;              /* +0x220: cleared by the destructor where it is set */
    int unknown224;             /* +0x224: zero from the constructor; not traced */
    Registry00f516f0 *registry; /* +0x228: the array this object is entered in, or null */
    void *unknown230;           /* +0x230: not traced */
    AtomicRef0045c470<Object016b9108> held; /* +0x238: a counted reference */

  public:
    /* +0x240: null from the constructor; its name read by FUN_00f3bc70 */
    Object016b9108 *unknown240;

  private:
    void *unknown248; /* +0x248: null from the constructor; not traced */
    u8 unknown250[0x18];

  public:
    AtomicRef0045c470<Object016cd3f8> refs268
        [4]; /* +0x268: four counted references, each node's pointer at +0xa0 cleared and the reference emptied while the object is active */

  private:
    int count288; /* +0x288: 4 from the constructor, the references' count; not traced */
    Array01343a80<Entry011f7800>
        array290; /* +0x290: an array whose entries' objects are deleted and which is emptied while the object is active */
    u8 unknown2a8[0x8];
    Array01343a80<Element0101ece0> array2b0; /* +0x2b0: an array of named elements */
    u8 unknown2c8[0x10];
    Array01343a80<u8> array2d8; /* +0x2d8: the elements not traced */
    Released0101ece0
        *object2f0; /* +0x2f0: released through its slot 3 while the object is active */
    Released0101ece0
        *object2f8;             /* +0x2f8: released through its slot 3 while the object is active */
    int unknown300;             /* +0x300: 1 from the constructor; not traced */
    int unknown304;             /* +0x304: zero from the constructor; not traced */
    Array01343a80<u8> array308; /* +0x308: the elements not traced */
    Array01343a80<u8> array320; /* +0x320: the elements not traced */
    Array01343a80<u8> array338; /* +0x338: the elements not traced */
};

#endif
