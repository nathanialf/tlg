/* src/include/tlg_game_object016c19c8.h: the class whose vtable is at
 * 0x016c19c8 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016C19C8_H
#define TLG_GAME_OBJECT016C19C8_H

#include "tlg_game_array01343a80.h"
#include "tlg_game_node.h"
#include "tlg_game_object00c1b7f0.h"

struct Item011b22a0; /* derived name; leaf_011b22a0.cpp */

/* derived names: the class whose vtable is at 0x016c19c8
 * (config/vtables.derived.base.txt, stored by FUN_011b1f50 FUN_011b22a0),
 * over Object00c1b7f0 and Object013cd320: its destructor FUN_011b22a0 calls
 * 0x13cd320 and ends in a jump to 0xc1b7f0. Its creator FUN_011b1df0 takes the
 * first type of the pair at 0x5ad6210 and allocates 0x2a0 bytes. Its fields
 * are traced where its constructor FUN_011b1f50, its destructor FUN_011b22a0
 * and FUN_011b4080 use them: the shape of Object016bfb28 (its constructor
 * FUN_00f6f220) with the members at this class's offsets; the first four
 * objects of the array at +0x238 are deleted while the int at +0x1f8 is
 * set. */
class Object016c19c8 : public Object00c1b7f0, public Object013cd320 /* derived name */
{
  public:
    /* FUN_011b1f50 (func_011b60f0.cpp, the unit whose VECTOR_W it reads) */
    Object016c19c8(const Name &name);

    virtual ~Object016c19c8();

  private:
    u8 unknown194
        [0x24]; /* +0x194: in the tail padding of Object013cd320; zero from the constructor; not traced */

  public:
    AtomicRef0045c470<Object016b9108> owner; /* +0x1b8: the owner, a counted reference */

  private:
    int unknown1c0;             /* +0x1c0: 1 from the constructor; not traced */
    int unknown1c4;             /* +0x1c4: zero from the constructor; not traced */
    Array01343a80<u8> array1c8; /* +0x1c8: the elements not traced */
    int unknown1e0;             /* +0x1e0: zero from the constructor; not traced */
    int unknown1e4;             /* +0x1e4: zero from the constructor; not traced */
    Name name1e8;               /* +0x1e8: set by the constructor, released by the destructor */
    bool unknown1ec;            /* +0x1ec: false from the constructor; not traced */
    int unknown1f0;             /* +0x1f0: -1 from the constructor; not traced */
    int unknown1f4;             /* +0x1f4: -1 from the constructor; not traced */
    int active1f8;              /* +0x1f8: cleared by the destructor where it is set */
    int unknown1fc;             /* +0x1fc: zero from the constructor; not traced */
    Registry00f516f0 *registry; /* +0x200: the array this object is entered in, or null */
    void *unknown208;           /* +0x208: not traced */
    AtomicRef0045c470<Object016b9108> held; /* +0x210: a counted reference */
    void *unknown218;                       /* +0x218: null from the constructor; not traced */
    void *unknown220;                       /* +0x220: null from the constructor; not traced */
    u8 unknown228[0x10];
    Array01343a80<Item011b22a0 *>
        array238; /* +0x238: an array whose first four objects are deleted while the object is active */
    u8 unknown250[0x10];
    u8 unknown260[0x40]; /* +0x260: zero from the constructor; not traced */
};

#endif
