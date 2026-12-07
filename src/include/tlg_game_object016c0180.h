/* src/include/tlg_game_object016c0180.h: the class whose vtable is at
 * 0x016c0180 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016C0180_H
#define TLG_GAME_OBJECT016C0180_H

#include "tlg_game_array01343a80.h"
#include "tlg_game_node.h"
#include "tlg_game_object00c1b7f0.h"

class Base016b4560;     /* tlg_game_base016b4560.h */
struct Context016b4560; /* tlg_game_base016b4560.h */
struct Record00fc6b30;  /* leaf_00fc6b30.cpp */

/* derived names: the class whose vtable is at 0x16c0180
 * (config/vtables.derived.base.txt, stored by FUN_00fbde90 FUN_00fbe380),
 * over Object00c1b7f0 and Object013cd320: its destructor FUN_00fbe380 calls
 * 0x13cd320 and ends in a jump to 0xc1b7f0. Its creator FUN_00fbdd30 takes
 * the first type of the pair at 0x5acf128 and allocates 0x300 bytes. Its
 * fields are traced where its constructor FUN_00fbde90, its destructor
 * FUN_00fbe380 and FUN_00fc5a20 use them: the shape of Object016bfb28 (its
 * constructor FUN_00f6f220) with the members at this class's offsets, no
 * array at +0x1c0; the ten arrays from +0x210 (their lock words at +0x14,
 * the constructor's) are emptied and their blocks let go while the int at
 * +0x1d0 is set (+0x210, +0x240, +0x270, then +0x228, +0x258, +0x288, then
 * the last four). */
class Object016c0180 : public Object00c1b7f0, public Object013cd320 /* derived name */
{
  public:
    /* FUN_00fbde90 (func_00fc6c80.cpp, the unit whose VECTOR_W it reads) */
    Object016c0180(const Name &name);

    virtual ~Object016c0180();

  private:
    u8 unknown194
        [0x24]; /* +0x194: in the tail padding of Object013cd320; zero from the constructor; not traced */

  public:
    AtomicRef0045c470<Object016b9108> owner; /* +0x1b8: the owner, a counted reference */

  private:
    Name name1c0;    /* +0x1c0: set by the constructor, released by the destructor */
    bool unknown1c4; /* +0x1c4: false from the constructor; not traced */
    int unknown1c8;  /* +0x1c8: -1 from the constructor; not traced */
    int unknown1cc;  /* +0x1cc: -1 from the constructor; not traced */
    int active1d0;   /* +0x1d0: cleared by the destructor where it is set */
    int unknown1d4;  /* +0x1d4: zero from the constructor; not traced */

  public:
    Registry00f516f0 *registry; /* +0x1d8: the array this object is entered in, or null */
    Base016b4560 *maker;        /* +0x1e0: the object whose slot 5 made it (FUN_00fc5680) */
    /* +0x1e8: a counted reference, the group of the context it was made in */
    AtomicRef0045c470<Object016b9108> held;

    /* called by its maker's slot 5 with the context (FUN_00fc5680 at
     * 0xfc59f5, also on an object it found); not traced */
    void FUN_00fbecb0(Context016b4560 *context); /* derived name */

    /* FUN_00fc6b30 (leaf_00fc6b30.cpp): 21 weights of the record from one
     * of the four float arrays from +0x2a0, scaled */
    void FUN_00fc6b30(Record00fc6b30 *record, int kind, float scale); /* derived name */

  private:
    void *unknown1f0; /* +0x1f0: null from the constructor; not traced */
    void *unknown1f8; /* +0x1f8: null from the constructor; not traced */
    u8 unknown200[0x10];
    Array01343a80<int>
        array210; /* +0x210: an array emptied and its block let go while the object is active; the element is not traced */
    Array01343a80<int>
        array228; /* +0x228: an array emptied and its block let go while the object is active; the element is not traced */
    Array01343a80<int>
        array240; /* +0x240: an array emptied and its block let go while the object is active; the element is not traced */
    Array01343a80<int>
        array258; /* +0x258: an array emptied and its block let go while the object is active; the element is not traced */
    Array01343a80<int>
        array270; /* +0x270: an array emptied and its block let go while the object is active; the element is not traced */
    Array01343a80<int>
        array288; /* +0x288: an array emptied and its block let go while the object is active; the element is not traced */
    Array01343a80<float>
        array2a0; /* +0x2a0: an array of floats emptied and its block let go while the object is active; FUN_00fc6b30 scales 21 of them */
    Array01343a80<float>
        array2b8; /* +0x2b8: an array of floats emptied and its block let go while the object is active; FUN_00fc6b30 scales 21 of them */
    Array01343a80<float>
        array2d0; /* +0x2d0: an array of floats emptied and its block let go while the object is active; FUN_00fc6b30 scales 21 of them */
    Array01343a80<float>
        array2e8; /* +0x2e8: an array of floats emptied and its block let go while the object is active; FUN_00fc6b30 scales 21 of them */
};

#endif
