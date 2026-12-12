/* src/include/tlg_game_object016bf378.h: the class whose vtable is at
 * 0x016bf378 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016BF378_H
#define TLG_GAME_OBJECT016BF378_H

#include "tlg_game_array.h"
#include "tlg_game_block.h"
#include "tlg_game_node.h"
#include "tlg_game_object00c1b7f0.h"
#include "tlg_game_object013d35e0.h"

/* derived names: the class whose vtable is at 0x16bf378
 * (config/vtables.derived.base.txt, stored by FUN_00f58fd0 FUN_00f59820),
 * derived from Object00c1b7f0. Its fields are typed from the constructor's
 * stores (FUN_00f58fd0) and traced only where its destructor FUN_00f59820
 * uses them: the shape of FUN_00f1a950
 * (leaf_00f1a950.cpp) with the members at this class's offsets;
 * the object at +0x338 is released while the int at +0x2b4 is set; the part at +0x690, six blocks from +0x678, the part at +0x390, the block at +0x320 and the array at +0x2f8 go first of the members, the block at +0x1c0 after the Name. */
class Object016bf378 : public Object00c1b7f0, public Object013cd320 /* derived name */
{
  public:
    /* FUN_00f58fd0 (func_00f6d1a0.cpp, the unit whose VECTOR_W it reads):
     * the registered boyA_gaze_Instance (0x8e0 bytes, FUN_00f54e40) */
    Object016bf378(const Name &name);
    virtual ~Object016bf378();

  private:
    u8 unknown194
        [0x24]; /* +0x194: in the tail padding of Object013cd320; zero from the constructor; not traced */
  public:
    AtomicRef0045c470<Object016b9108> owner; /* +0x1b8: a counted reference */

  private:
    /* +0x1c0: an array whose block the destructor releases whole; its
     * element is not traced */
    Array01343a80<u32> array1c0;
    int unknown1d8;      /* +0x1d8: zero from the constructor; not traced */
    Float4 unknown1dc;   /* +0x1dc: ones from the constructor; not traced */
    float unknown1ec;    /* +0x1ec: 1.0f from the constructor; not traced */
    float unknown1f0;    /* +0x1f0: 1.0f from the constructor; not traced */
    Float4 unknown1f4;   /* +0x1f4: ones from the constructor; not traced */
    Float4 unknown204;   /* +0x204: ones from the constructor; not traced */
    float unknown214;    /* +0x214: 1.0f from the constructor; not traced */
    float unknown218;    /* +0x218: 1.0f from the constructor; not traced */
    float unknown21c;    /* +0x21c: 1.0f from the constructor; not traced */
    u8 unknown220[0x70]; /* +0x220: zero from the constructor; not traced */
    float unknown290;    /* +0x290: 28.0f from the constructor; not traced */
    float unknown294;    /* +0x294: 11.0f from the constructor; not traced */
    float unknown298;    /* +0x298: -8.0f from the constructor; not traced */
    int unknown29c;      /* +0x29c: zero from the constructor; not traced */
    int unknown2a0;      /* +0x2a0: 1 from the constructor; not traced */
    Name name2a4;        /* +0x2a4: set by the constructor, released by the destructor */
    bool unknown2a8;     /* +0x2a8: false from the constructor; not traced */
    int unknown2ac;      /* +0x2ac: -1 from the constructor; not traced */
    int unknown2b0;      /* +0x2b0: -1 from the constructor; not traced */
    int active2b4;       /* +0x2b4: cleared by the destructor where it is set */
    int unknown2b8;      /* +0x2b8: zero from the constructor; not traced */

  public:
    Registry00f516f0 *registry; /* +0x2c0: the array this object is entered in, or null */

  private:
    void *unknown2c8; /* +0x2c8: not traced */
  public:
    AtomicRef0045c470<Object016b9108> held; /* +0x2d0: a counted reference */

  private:
    void *unknown2d8; /* +0x2d8: null from the constructor; not traced */
    void *unknown2e0; /* +0x2e0: null from the constructor; not traced */
    u8 unknown2e8[0x10];
    Array01343a80<Element0101ece0> array2f8; /* +0x2f8: an array of named elements */
    u8 unknown310[0x10];
    /* +0x320: an array whose block the destructor releases whole; its
     * element is not traced */
    Array01343a80<u32> array320;
    Released0101ece0
        *object338;  /* +0x338: released through its slot 3 while the object is active */
    Vec4 unknown340; /* +0x340: zero from the constructor; not traced */
    u8 unknown350[0x40];
    Object016d39f0 part390; /* +0x390: a member destroyed by FUN_013d3970 */
    int unknown5f0;         /* +0x5f0: 1 from the constructor; not traced */
    int unknown5f4;         /* +0x5f4: zero from the constructor; not traced */
    /* +0x5f8 to +0x690: six arrays whose blocks the destructor releases
     * whole; their elements are not traced */
    Array01343a80<u32> array5f8;
    Array01343a80<u32> array610;
    Array01343a80<u32> array628;
    int unknown640; /* +0x640: 1 from the constructor; not traced */
    int unknown644; /* +0x644: zero from the constructor; not traced */
    Array01343a80<u32> array648;
    Array01343a80<u32> array660;
    Array01343a80<u32> array678;
    Object016d3b48 part690; /* +0x690: a member destroyed by FUN_013d35e0 */
    /* +0x8d0 to +0x8dc: single stores (0xf59723 to 0xf59741), the first not
     * an int (cookbook 18022's note: not one run of four) */
    float unknown8d0; /* +0x8d0: zero from the constructor; not traced */
    int unknown8d4;   /* +0x8d4: zero from the constructor; not traced */
    int unknown8d8;   /* +0x8d8: -1 from the constructor; not traced */
    int unknown8dc;   /* +0x8dc: 1 from the constructor; not traced */
};

#endif
