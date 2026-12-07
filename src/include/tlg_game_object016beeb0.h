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
#include "tlg_game_owner00f707b0.h"

class Object016beee8; /* leaf_00f33190.cpp */

/* derived names: the speed the owner keeps at +0x288 (FUN_00f320c0's two
 * function objects set its rate from a period) */
struct Speed00f320c0 { /* derived name */

    /* the rate for a period, none for a zero period */
    void setPeriod(float period) /* derived name */
    {
        rate1c = period != 0.0f ? 1.0f / period : 0.0f;
    }

    u8 unknown0[0x1c];
    float rate1c; /* +0x1c */
    u8 unknown20[0xc];
    float period2c; /* +0x2c */
};

/* derived names: the owner of those objects as FUN_00f320c0 reads it: its
 * level at +0x19c and its speed at +0x288 */
class Boy00f320c0 : public Owner00f707b0 /* derived name */
{
  private:
    u8 unknown190[0xc];

  public:
    int level19c; /* +0x19c */

  private:
    u8 unknown1a0[0xe8];

  public:
    Speed00f320c0 speed288; /* +0x288 */
};

/* derived names: an entry of the array at +0x308, 12 bytes: the value for a
 * change from one level to another */
struct Change00f320c0 { /* derived name */
    int from;
    int to;
    float value;
};

/* derived names: an entry of the arrays at +0x320 and +0x338, 8 bytes */
struct Value00f320c0 { /* derived name */
    int level;
    float value;
};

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

    void FUN_00f2c5d0(); /* derived name: called once the slots are made; not traced */

    /* the owner's rate under the object's name read (FUN_00f320c0 at 0xf32953) */
    void readRate() /* derived name */
    {
        rate1b0 = owner28->rateOf(name210)->values.unknown4;
        rate1b4 = owner28->rateOf(name210)->values.unknown0;
    }

    /* the fields from +0x194 to +0x260 as the run of the maker's slot 5
     * (FUN_00f320c0, leaf_00f33190.cpp) reads and sets them */
    u8 unknown194
        [0x18];     /* +0x194: in the tail padding of Object013cd320; zero from the constructor */
    int unknown1ac; /* +0x1ac: set, the run stops before the slots */
    int rate1b0;    /* +0x1b0 */
    int rate1b4;    /* +0x1b4 */

  public:
    AtomicRef0045c470<Object016b9108> owner; /* +0x1b8: a counted reference */

  public:
    int unknown1c0; /* +0x1c0: zero from the constructor (one clear with the part's tail); not traced */
    int unknown1c4;   /* +0x1c4: zero from the constructor; not traced */
    int unknown1c8;   /* +0x1c8: zero from the constructor; not traced */
    float unknown1cc; /* +0x1cc: 1.0 from the constructor; not traced */
    float unknown1d0; /* +0x1d0: 1.0 from the constructor; not traced */
    int unknown1d4;   /* +0x1d4: 1 from the constructor; not traced */
    int unknown1d8;   /* +0x1d8: 1 from the constructor; not traced */
    float unknown1dc; /* +0x1dc: 0.3 from the constructor; not traced */
    float unknown1e0; /* +0x1e0: 0.4 from the constructor; not traced */
    float unknown1e4; /* +0x1e4: 0.6 from the constructor; not traced */
    float unknown1e8; /* +0x1e8: 0.8 from the constructor; not traced */
    float unknown1ec; /* +0x1ec: 1.0 from the constructor; not traced */
    float unknown1f0; /* +0x1f0: 40.0 from the constructor; not traced */
    int unknown1f4;   /* +0x1f4: zero from the constructor; not traced */
    int unknown1f8;   /* +0x1f8: zero from the constructor; not traced */
    int unknown1fc;   /* +0x1fc: zero from the constructor; not traced */
    int unknown200;   /* +0x200: zero from the constructor; not traced */
    int unknown204;   /* +0x204: zero from the constructor; not traced */
    int unknown208;   /* +0x208: zero from the constructor; not traced */
    int unknown20c;   /* +0x20c: zero from the constructor; not traced */
    Name name210;     /* +0x210: set by the constructor, released by the destructor */
    bool done214;     /* +0x214: false from the constructor; set, the run stops after the slots */
    int unknown218;   /* +0x218: -1 from the constructor; not traced */
    int unknown21c;   /* +0x21c: -1 from the constructor; not traced */
    int active220;    /* +0x220: cleared by the destructor where it is set */
    int bound224;     /* +0x224: zero from the constructor; set after the first pass 2 */
    Registry00f516f0 *registry; /* +0x228: the array this object is entered in, or null */
    Object016beee8 *maker;      /* +0x230: the object that made it (FUN_00f320c0) */
    AtomicRef0045c470<Object016b9108> held; /* +0x238: a counted reference */

  public:
    /* +0x240: null from the constructor; its name read by FUN_00f3bc70 */
    Object016b9108 *unknown240;

  public:
    void *unknown248;        /* +0x248: null from the constructor; the owner's pointer at +0xb8 */
    Owner00f707b0 *owner250; /* +0x250: the owner (FUN_00f320c0) */
    Boy00f320c0 *owner258;   /* +0x258: the owner again, read for its level and its speed */
    u8 unknown260[0x8];

  public:
    AtomicRef0045c470<Object016cd3f8> refs268
        [4]; /* +0x268: four counted references, each node's pointer at +0xa0 cleared and the reference emptied while the object is active */

  public:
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
        *object2f8; /* +0x2f8: released through its slot 3 while the object is active */
    int unknown300; /* +0x300: 1 from the constructor; while set the level is applied again */
    int unknown304; /* +0x304: zero from the constructor; the level last applied */
    /* +0x308: the values for a change from one level to another */
    Array01343a80<Change00f320c0> array308;
    Array01343a80<Value00f320c0> array320; /* +0x320: the values for a level, looked in first */
    Array01343a80<Value00f320c0> array338; /* +0x338: the values for a level, looked in second */
};

#endif
