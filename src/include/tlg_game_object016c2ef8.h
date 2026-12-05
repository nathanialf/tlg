/* src/include/tlg_game_object016c2ef8.h: the class whose vtable is at
 * 0x016c2ef8 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016C2EF8_H
#define TLG_GAME_OBJECT016C2EF8_H

#include "tlg_game_array01343a80.h"
#include "tlg_game_node.h"
#include "tlg_game_object00c1b7f0.h"

/* derived names: the class whose vtable is at 0x016c2ef8
 * (config/vtables.derived.base.txt, stored by FUN_0128ec10 FUN_0128ef90),
 * over Object00c1b7f0 and Object013cd320: its destructor FUN_0128ef90 calls
 * 0x13cd320 and ends in a jump to 0xc1b7f0. Its creator FUN_0128eab0 takes the
 * first type of the pair at 0x5ad8408 and allocates 0x290 bytes. Its fields
 * are traced where its constructor FUN_0128ec10, its destructor FUN_0128ef90
 * and FUN_01292990 use them: the shape of Object016bfb28 (its constructor
 * FUN_00f6f220) with the members at this class's offsets. */
class Object016c2ef8 : public Object00c1b7f0, public Object013cd320 /* derived name */
{
  public:
    /* FUN_0128ec10 (func_01295b40.cpp, the unit whose VECTOR_W it reads) */
    Object016c2ef8(const Name &name);

    virtual ~Object016c2ef8();

  private:
    u8 unknown194
        [0x24]; /* +0x194: in the tail padding of Object013cd320; zero from the constructor; not traced */

  public:
    AtomicRef0045c470<Object016b9108> owner; /* +0x1b8: the owner, a counted reference */

  private:
    Array01343a80<u8> array1c0; /* +0x1c0: the elements not traced */
    int unknown1d8;             /* +0x1d8: zero from the constructor; not traced */
    int unknown1dc;             /* +0x1dc: 1 from the constructor; not traced */
    int unknown1e0;             /* +0x1e0: 1 from the constructor; not traced */
    int unknown1e4;             /* +0x1e4: 1 from the constructor; not traced */
    float unknown1e8;           /* +0x1e8: 1.0 from the constructor; not traced */
    float unknown1ec;           /* +0x1ec: 1.0 from the constructor; not traced */
    float unknown1f0;           /* +0x1f0: 1.0 from the constructor; not traced */
    Name name1f4;               /* +0x1f4: set by the constructor, released by the destructor */
    bool unknown1f8;            /* +0x1f8: false from the constructor; not traced */
    int unknown1fc;             /* +0x1fc: -1 from the constructor; not traced */
    int unknown200;             /* +0x200: -1 from the constructor; not traced */
    int active204;              /* +0x204: cleared by the destructor where it is set */
    int unknown208;             /* +0x208: zero from the constructor; not traced */
    Registry00f516f0 *registry; /* +0x210: the array this object is entered in, or null */
    void *unknown218;           /* +0x218: not traced */
    AtomicRef0045c470<Object016b9108> held; /* +0x220: a counted reference */
    void *unknown228;                       /* +0x228: null from the constructor; not traced */
    void *unknown230;                       /* +0x230: null from the constructor; not traced */
    u8 unknown238[0x10];
    Array01343a80<Element0101ece0> array248; /* +0x248: an array of named elements */
    u8 unknown260[0x10];
    Array01343a80<u8> array270; /* +0x270: the elements not traced */
    Released0101ece0
        *object288; /* +0x288: released through its slot 3 while the object is active */
};

#endif
