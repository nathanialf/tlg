/* src/include/tlg_game_object016c1b78.h: the class whose vtable is at
 * 0x016c1b78 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016C1B78_H
#define TLG_GAME_OBJECT016C1B78_H

#include "tlg_game_array01343a80.h"
#include "tlg_game_node.h"
#include "tlg_game_object00c1b7f0.h"

struct RefsOwner011e5830; /* derived name; leaf_011e5830.cpp */
struct World011e5830;     /* derived name; leaf_011e5830.cpp */

/* derived names: the class whose vtable is at 0x016c1b78
 * (config/vtables.derived.base.txt, stored by FUN_011e5520 FUN_011e5830),
 * over Object00c1b7f0 and Object013cd320: its destructor FUN_011e5830 calls
 * 0x13cd320 and ends in a jump to 0xc1b7f0. Its creator FUN_011e53c0 takes the
 * first type of the pair at 0x5ad7270 and allocates 0x300 bytes. Its fields
 * are traced where its constructor FUN_011e5520, its destructor FUN_011e5830
 * and FUN_011ed2b0 use them: the shape of Object016bfb28 (its constructor
 * FUN_00f6f220 the twin of this one) with the members at this class's
 * offsets; while the int at +0x1e8 is set the reference at +0x290 is
 * emptied, the objects at +0xaf30 and +0xaf20 of the one at +0x220 deleted
 * and five references the one at +0x218 leads to emptied; the Name at +0x298
 * and the reference at +0x290 go first of the members. */
class Object016c1b78 : public Object00c1b7f0, public Object013cd320 /* derived name */
{
  public:
    /* FUN_011e5520 (func_011ed600.cpp, the unit whose VECTOR_W it reads) */
    Object016c1b78(const Name &name);

    virtual ~Object016c1b78();

  private:
    u8 unknown194
        [0x24]; /* +0x194: in the tail padding of Object013cd320; zero from the constructor; not traced */

  public:
    AtomicRef0045c470<Object016b9108> owner; /* +0x1b8: the owner, a counted reference */

  private:
    Array01343a80<u8> array1c0; /* +0x1c0: the elements not traced */
    Name name1d8;               /* +0x1d8: set by the constructor, released by the destructor */
    bool unknown1dc;            /* +0x1dc: false from the constructor; not traced */
    int unknown1e0;             /* +0x1e0: -1 from the constructor; not traced */
    int unknown1e4;             /* +0x1e4: -1 from the constructor; not traced */
    int active1e8;              /* +0x1e8: cleared by the destructor where it is set */
    int unknown1ec;             /* +0x1ec: zero from the constructor; not traced */
    Registry00f516f0 *registry; /* +0x1f0: the array this object is entered in, or null */
    void *unknown1f8;           /* +0x1f8: not traced */
    AtomicRef0045c470<Object016b9108> held; /* +0x200: a counted reference */
    void *unknown208;                       /* +0x208: null from the constructor; not traced */
    void *unknown210;                       /* +0x210: null from the constructor; not traced */
    RefsOwner011e5830 *
        owner218; /* +0x218: the object whose five references are emptied while this one is active */
    World011e5830 *world220; /* +0x220: what the object gives up while it is active */
    u8 unknown228[0x68];
    AtomicRef0045c470<Object016b9108> ref290; /* +0x290: a counted reference */
    Name name298;                             /* +0x298: released by the destructor */
    u8 unknown29c[0x14];
    u8 unknown2b0[0x50]; /* +0x2b0: zero from the constructor; not traced */
};

#endif
