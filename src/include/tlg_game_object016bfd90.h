/* src/include/tlg_game_object016bfd90.h: the class whose vtable is at
 * 0x016bfd90 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016BFD90_H
#define TLG_GAME_OBJECT016BFD90_H

#include "tlg_game_array01343a80.h"
#include "tlg_game_node.h"
#include "tlg_game_object00c1b7f0.h"

/* derived names: the class whose vtable is at 0x016bfd90
 * (config/vtables.derived.base.txt, stored by FUN_00f86720 FUN_00f86a70),
 * over Object00c1b7f0 and Object013cd320: its destructor FUN_00f86a70 calls
 * 0x13cd320 and ends in a jump to 0xc1b7f0. Its creator FUN_00f865c0 takes the
 * first type of the pair at 0x5acedc0 and allocates 0x2b0 bytes. Its fields
 * are traced where its constructor FUN_00f86720, its destructor FUN_00f86a70
 * and FUN_00f8c430 use them: the shape of Object016bfb28 (its constructor
 * FUN_00f6f220) with the members at this class's offsets, no array at +0x1c0
 * (the zero int there one clear with the part's tail and the owner); while
 * the object is active the objects at +0x220 and +0x228 are released and the
 * four references at +0x278 emptied. */
class Object016bfd90 : public Object00c1b7f0, public Object013cd320 /* derived name */
{
  public:
    /* FUN_00f86720 (func_00f909f0.cpp, the unit whose VECTOR_W it reads) */
    Object016bfd90(const Name &name);

    virtual ~Object016bfd90();

  private:
    u8 unknown194
        [0x24]; /* +0x194: in the tail padding of Object013cd320; zero from the constructor; not traced */

  public:
    AtomicRef0045c470<Object016b9108> owner; /* +0x1b8: the owner, a counted reference */

  private:
    int unknown1c0;             /* +0x1c0: zero from the constructor; not traced */
    float unknown1c4;           /* +0x1c4: 1.0 from the constructor; not traced */
    float unknown1c8;           /* +0x1c8: 1.0 from the constructor; not traced */
    int unknown1cc;             /* +0x1cc: zero from the constructor; not traced */
    Name name1d0;               /* +0x1d0: set by the constructor, released by the destructor */
    bool unknown1d4;            /* +0x1d4: false from the constructor; not traced */
    int unknown1d8;             /* +0x1d8: -1 from the constructor; not traced */
    int unknown1dc;             /* +0x1dc: -1 from the constructor; not traced */
    int active1e0;              /* +0x1e0: cleared by the destructor where it is set */
    int unknown1e4;             /* +0x1e4: zero from the constructor; not traced */
    Registry00f516f0 *registry; /* +0x1e8: the array this object is entered in, or null */
    void *unknown1f0;           /* +0x1f0: not traced */
    AtomicRef0045c470<Object016b9108> held; /* +0x1f8: a counted reference */
    void *unknown200;                       /* +0x200: null from the constructor; not traced */
    void *unknown208;                       /* +0x208: null from the constructor; not traced */
    u8 unknown210[0x10];
    Released0101ece0
        *object220; /* +0x220: released through its slot 3 while the object is active */
    Released0101ece0
        *object228; /* +0x228: released through its slot 3 while the object is active */
    Array01343a80<Element0101ece0> array230; /* +0x230: an array of named elements */
    u8 unknown248[0x10];
    Array01343a80<u8> array258; /* +0x258: the elements not traced */
    u8 unknown270[0x8];
    AtomicRef0045c470<Object016b9108>
        refs278[4]; /* +0x278: four counted references emptied while the object is active */
    int count298;   /* +0x298: 4 from the constructor, the references' count; not traced */
    AtomicRef0045c470<Object016b9108> ref2a0; /* +0x2a0: a counted reference */
};

#endif
