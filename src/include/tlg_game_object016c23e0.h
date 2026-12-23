/* src/include/tlg_game_object016c23e0.h: the class whose vtable is at
 * 0x016c23e0 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016C23E0_H
#define TLG_GAME_OBJECT016C23E0_H

#include "tlg_game_array.h"
#include "tlg_game_block.h"
#include "tlg_game_node.h"
#include "tlg_game_object00c1b7f0.h"
#include "tlg_game_object013d35e0.h"
#include "tlg_game_object013dd7d0.h"
#include "tlg_game_object016cb260.h"
#include "tlg_game_object016d4b78.h"
#include "tlg_game_fade013d2490.h"
#include "tlg_game_record013dfcb0.h"
#include "tlg_game_step00fb5c50.h"
#include "tlg_math.h"

class Object016c2418;   /* src/game/unknown/leaf_01232670.cpp */
struct Context016b4560; /* tlg_game_base016b4560.h */
class Object016c23e0;   /* below */

/* the four names of Object016d7498, from literals (`literal` false) */
extern const char D_15c9995[18];
extern const char D_15c99a7[18];
extern const char D_15c99b9[19];
extern const char D_15c99cc[19];

/* derived names: the class of the vtable at 0x16d7498
 * (config/vtables.derived.base.txt, stored by FUN_01227740 and by its
 * destructor 0x147a620, the row named for it, D15), 0x8f0 bytes, at +0x2d0
 * of Object016c23e0. Its constructor is inlined into its holder's
 * (FUN_01227740 from 0x12279af); the destructor (not written) releases the
 * four Names last first, gives up the pool, destroys the two
 * Object013dd7d0, the arrays of the member at +0x2b0, the Object016d4b78
 * and the array at +0x8. The fields not stored by the constructor are not
 * traced. */
class Object016d7498 /* derived name */
{
  public:
    Object016d7498()
        : unknown28(4), weight270(0.0f), state274(0), value278(-1), unknown27c(1), unknown290(-1),
          unknown298(-1), unknown2a0(4), holder8d8(0), name8e0(D_15c9995, false),
          name8e4(D_15c99a7, false), name8e8(D_15c99b9, false), name8ec(D_15c99cc, false)
    {
    }

    virtual ~Object016d7498();

    Array01343a80<StepRecord00fb5c50> records; /* +0x8: one for each side */
    u8 unknown20[0x8];
    int unknown28; /* +0x28: 4 from the constructor; not traced */
    u8 unknown2c[0x4];
    Object016d4b78 words; /* +0x30: a word for each value of the target, and their pairs */
    /* +0x270..+0x27c: a blend, read by FUN_01228180 (and by its copy
     * FUN_00f96d50 at +0x560 of its class): a weight raised toward 1.0f,
     * a state (1, 2 or 3), the value it follows and a flag cleared there */
    float weight270; /* +0x270: 0.0f from the constructor (derived name) */
    int state274;    /* +0x274: zero from the constructor (derived name) */
    int value278;    /* +0x278: -1 from the constructor (derived name) */
    int unknown27c;  /* +0x27c: 1 from the constructor; not traced */
    /* +0x280, +0x288: the model that holds the context and its target (0x12318cb,
     * 0x12318d2) */
    Object016c23e0 *model;
    FadeTarget013d2490 *target;
    s64 unknown290; /* +0x290: -1 from the constructor; not traced */
    s64 unknown298; /* +0x298: -1 from the constructor; not traced */
    int unknown2a0; /* +0x2a0: 4 from the constructor; not traced */
    u8 unknown2a4[0xc];
    Member0135d360 member2b0;           /* +0x2b0 */
    Object013dd7d0 unknown880;          /* +0x880 */
    Object013dd7d0 unknown8a8;          /* +0x8a8 */
    PoolRef01343090<Pool0147a620> pool; /* +0x8d0 */
    StepHolder00fb5c50 *holder8d8;      /* +0x8d8: null from the constructor */
    Name name8e0;                       /* +0x8e0 */
    Name name8e4;                       /* +0x8e4 */
    Name name8e8;                       /* +0x8e8 */
    Name name8ec;                       /* +0x8ec */
};

/* derived names: the queue of records "AddFixFootQueue" names, at most 33
 * (FUN_01246b00) */
struct FixFootQueue01246b00 { /* derived name */
    u8 unknown0[0x1598];
    Array05943280<Record013dfcb0 *> records; /* +0x1598 */
};

/* derived names: the class whose vtable is at 0x16c23e0
 * (config/vtables.derived.base.txt, stored by FUN_01227740 FUN_01227c70),
 * derived from Object00c1b7f0. Its fields are traced only where its
 * destructor FUN_01227c70 uses them: the shape of FUN_00f1a950
 * (leaf_00f1a950.cpp) with the members at this class's offsets;
 * the pool of the part at +0x2d0 is given up and the object at +0x2c8 released while the int at +0x248 is set; the part at +0x2d0, the array at +0x2b0 and the array at +0x288 go first of the members. */
class Object016c23e0 : public Object00c1b7f0, public Object013cd320 /* derived name */
{
  public:
    /* FUN_01227740 (func_01249ca0.cpp, the unit whose VECTOR_W it reads),
     * called by its factory FUN_012275e0: the form of Object016c1300's
     * constructor, with this class's offsets */
    Object016c23e0(const Name &name);

    virtual ~Object016c23e0();

  private:
    u8 unknown194
        [0x24]; /* +0x194: in the tail padding of Object013cd320; zero from the constructor; not traced */
  public:
    AtomicRef0045c470<Object016b9108> owner; /* +0x1b8: a counted reference */

  private:
    int unknown1c0;    /* +0x1c0: zero from the constructor; not traced */
    Float4 unknown1c4; /* +0x1c4: ones from the constructor; not traced */
    Float4 unknown1d4; /* +0x1d4: ones from the constructor; not traced */
    Float4 unknown1e4; /* +0x1e4: ones from the constructor; not traced */
    Float4 unknown1f4; /* +0x1f4: ones from the constructor; not traced */
    Float4 unknown204; /* +0x204: ones from the constructor; not traced */
    u8 unknown214[0xc];
    Float4 unknown220; /* +0x220: zero from the constructor; not traced */
    float unknown230;  /* +0x230: -1.0f from the constructor; not traced */
    int unknown234;    /* +0x234: zero from the constructor; not traced */
    Name name238;      /* +0x238: set by the constructor, released by the destructor */
    bool unknown23c;   /* +0x23c: false from the constructor; not traced */
    int unknown240;    /* +0x240: -1 from the constructor; not traced */
    int unknown244;    /* +0x244: -1 from the constructor; not traced */
    int active248;     /* +0x248: cleared by the destructor where it is set */
    int unknown24c;    /* +0x24c: zero from the constructor; not traced */

  public:
    Registry00f516f0 *registry; /* +0x250: the array this object is entered in, or null */
    Object016c2418 *maker;      /* +0x258: the object whose slot 5 made it (FUN_012320e0) */
    /* +0x260: a counted reference, the group of the context it was made in */
    AtomicRef0045c470<Object016b9108> held;

    /* called by its maker's slot 5 with the context (FUN_012320e0); not traced */
    void FUN_01228180(Context016b4560 *context); /* derived name */

  private:
    void *unknown268; /* +0x268: null from the constructor; not traced */
    void *unknown270; /* +0x270: null from the constructor; not traced */
    u8 unknown278[0x8];

  public:
    FixFootQueue01246b00 *queue; /* +0x280 */

  private:
    Array01343a80<Element0101ece0> array288; /* +0x288: an array of named elements */
    u8 unknown2a0[0x10];
    Array01343a80<int> array2b0; /* +0x2b0: the element is not traced */
    Released0101ece0
        *object2c8; /* +0x2c8: released through its slot 3 while the object is active */

  public:
    Object016d7498
        part2d0; /* +0x2d0: a member destroyed by FUN_0147a620; its pool is given up while the object is active */
};

#endif
