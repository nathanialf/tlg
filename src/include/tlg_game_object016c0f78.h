/* src/include/tlg_game_object016c0f78.h: the class whose vtable is at
 * 0x016c0f78 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016C0F78_H
#define TLG_GAME_OBJECT016C0F78_H

#include "tlg_game_array.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_node.h"
#include "tlg_game_object00c1b7f0.h"
#include "tlg_game_object013d35e0.h"
#include "tlg_game_object01052d30.h"

/* derived names: the class whose vtable is at 0x16c0f78
 * (config/vtables.derived.base.txt, stored by FUN_01047db0 FUN_01048190),
 * derived from Object00c1b7f0. Its fields are traced only where its
 * destructor FUN_01048190 uses them: the shape of FUN_00f1a950
 * (leaf_00f1a950.cpp) with the members at this class's offsets;
 * the objects at +0x290 and +0x298 are released and the one at +0x2a0 deleted while the int at +0x20c is set; the block at +0x278 and the array at +0x250 go first of the members, the four Names from +0x1ec after the Name at +0x1fc. */
class Object016c0f78 : public Object00c1b7f0, public Object013cd320 /* derived name */
{
  public:
    /* FUN_01047db0 (func_01061fe0.cpp, the unit whose VECTOR_W it reads) */
    Object016c0f78(const Name &name);

    virtual ~Object016c0f78();

  private:
    u8 unknown194
        [0x24]; /* +0x194: in the tail padding of Object013cd320; zero from the constructor; not traced */
  public:
    AtomicRef0045c470<Object016b9108> owner; /* +0x1b8: a counted reference */

  private:
    int unknown1c0; /* +0x1c0: zero from the constructor (one clear with the part's tail); not traced */
    float unknown1c4;           /* +0x1c4: 1.0 from the constructor; not traced */
    float unknown1c8;           /* +0x1c8: 1.0 from the constructor; not traced */
    float unknown1cc;           /* +0x1cc: not set by the constructor; not traced */
    float unknown1d0;           /* +0x1d0: 0.5 from the constructor; not traced */
    float unknown1d4;           /* +0x1d4: 0.35 from the constructor; not traced */
    float unknown1d8;           /* +0x1d8: 0.5 from the constructor; not traced */
    float unknown1dc;           /* +0x1dc: 1.0 from the constructor; not traced */
    Name name1e0;               /* +0x1e0: released by the destructor */
    Name name1e4;               /* +0x1e4: released by the destructor */
    Name name1e8;               /* +0x1e8: released by the destructor */
    Name name1ec;               /* +0x1ec: released by the destructor */
    int unknown1f0;             /* +0x1f0: zero from the constructor; not traced */
    int unknown1f4;             /* +0x1f4: zero from the constructor; not traced */
    int unknown1f8;             /* +0x1f8: zero from the constructor; not traced */
    Name name1fc;               /* +0x1fc: set by the constructor, released by the destructor */
    bool unknown200;            /* +0x200: false from the constructor; not traced */
    int unknown204;             /* +0x204: -1 from the constructor; not traced */
    int unknown208;             /* +0x208: -1 from the constructor; not traced */
    int active20c;              /* +0x20c: cleared by the destructor where it is set */
    int unknown210;             /* +0x210: zero from the constructor; not traced */
    Registry00f516f0 *registry; /* +0x218: the array this object is entered in, or null */
    void *unknown220;           /* +0x220: not traced */
    AtomicRef0045c470<Object016b9108> held; /* +0x228: a counted reference */
    void *unknown230;                       /* +0x230: null from the constructor; not traced */
    void *unknown238;                       /* +0x238: null from the constructor; not traced */
    u8 unknown240[0x10];
    Array01343a80<Element0101ece0> array250; /* +0x250: an array of named elements */
    u8 unknown268[0x10];
    Array01343a80<u8> array278; /* +0x278: the elements not traced */
    Released0101ece0
        *object290; /* +0x290: released through its slot 3 while the object is active */
    Released0101ece0
        *object298; /* +0x298: released through its slot 3 while the object is active */

  public:
    Object01052d30 *object2a0; /* +0x2a0: deleted while the object is active */

  private:
    u8 unknown2a8[0x8];
    int unknown2b0; /* +0x2b0: 2 from the constructor; not traced */
};

#endif
