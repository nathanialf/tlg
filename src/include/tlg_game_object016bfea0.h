/* src/include/tlg_game_object016bfea0.h: the class whose vtable is at
 * 0x016bfea0 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016BFEA0_H
#define TLG_GAME_OBJECT016BFEA0_H

#include "tlg_game_array.h"
#include "tlg_libc.h"
#include "tlg_game_fade013d2490.h"
#include "tlg_game_block.h"
#include "tlg_game_node.h"
#include "tlg_game_object00c1b7f0.h"
#include "tlg_game_object013d35e0.h"
#include "tlg_game_object016c23e0.h"
#include "tlg_game_solver00f9ab50.h"

class Object016bfed8;   /* src/game/unknown/leaf_00fa2180.cpp */
struct Context016b4560; /* tlg_game_base016b4560.h */
class Object016bfea0;   /* below */

/* derived names: the class of the vtable at 0x16d4b58
 * (config/vtables.derived.base.txt, stored by FUN_00f96270 and by its
 * destructor 0x13dc6c0, the row named for it, D15), at +0x2f0 of
 * Object016bfea0. Its constructor (inlined into FUN_00f96270 from 0xf96413)
 * and its destructor are those of Object016d7498 (tlg_game_object016c23e0.h)
 * store for store, with the same four name strings, under its own vtable:
 * the same members, the pool of its own kind. */
class Object016d4b58 /* derived name */
{
  public:
    Object016d4b58()
        : unknown28(4), weight270(0.0f), state274(0), value278(-1), unknown27c(1), unknown290(-1),
          unknown298(-1), unknown2a0(4), holder8d8(0), name8e0(D_15c9995, false),
          name8e4(D_15c99a7, false), name8e8(D_15c99b9, false), name8ec(D_15c99cc, false)
    {
    }

    /* 0x13dc6c0 (leaf_013e4b40.cpp, the unit of Object016d4b78's destructor it inlines) */
    virtual ~Object016d4b58();

    /* a value of the holder's target as the context fades it, the value
     * itself without a holder: the pair kept for it (two floats for each
     * value of the target, the 32-bit offset doubled, `add r15d, r15d; and
     * r15d, -4` at 0xfb8ba3 and 0xfb8c44) eased from its first float towards
     * the value by (1 - cos(pi t)) / 2, kept within 0 and 1, and stored as
     * the pair's second, whose address is the answer (0xfb8be0, 0xfb8c62;
     * FUN_013e21c0 hands the float itself back). derived name */
    const float *faded(const float *value) const
    {
        if (!holder8d8)
            return value;
        unsigned offset = reinterpret_cast<const char *>(value) -
                          reinterpret_cast<const char *>(holder8d8->target160.get());
        float *pair = &words.pairs.active->at(offset * 2 / sizeof(float));
        float weight = (1.0f - cosf(weight270 * 3.14159265f)) * 0.5f;
        weight = weight < 0.0f ? 0.0f : (weight < 1.0f ? weight : 1.0f);
        pair[1] = pair[0] + weight * (*value - pair[0]);
        return &pair[1];
    }

    Array01343a80<StepRecord00fb5c50> records; /* +0x8: one for each side */
    u8 unknown20[0x8];
    int unknown28; /* +0x28: 4 from the constructor; not traced */
    u8 unknown2c[0x4];
    Object016d4b78 words; /* +0x30: a word for each value of the target, and their pairs */
    /* +0x270..+0x27c: the blend FUN_00f96d50 reads (at +0x560 of its holder) */
    float weight270; /* +0x270: 0.0f from the constructor (derived name) */
    int state274;    /* +0x274: zero from the constructor (derived name) */
    int value278;    /* +0x278: -1 from the constructor (derived name) */
    int unknown27c;  /* +0x27c: 1 from the constructor; not traced */
    /* +0x280, +0x288: the model that holds the context and its target
     * (0xfa13eb, 0xfa13f2) */
    Object016bfea0 *model;
    FadeTarget013d2490 *target;
    s64 unknown290; /* +0x290: -1 from the constructor; not traced */
    s64 unknown298; /* +0x298: -1 from the constructor; not traced */
    int unknown2a0; /* +0x2a0: 4 from the constructor; not traced */
    u8 unknown2a4[0xc];
    Member0135d360 member2b0;           /* +0x2b0 */
    Object013dd7d0 unknown880;          /* +0x880 */
    Object013dd7d0 unknown8a8;          /* +0x8a8 */
    PoolRef01343090<Pool013dc6c0> pool; /* +0x8d0 */
    StepHolder00fb5c50 *holder8d8;      /* +0x8d8: null from the constructor */
    Name name8e0;                       /* +0x8e0 */
    Name name8e4;                       /* +0x8e4 */
    Name name8e8;                       /* +0x8e8 */
    Name name8ec;                       /* +0x8ec */
};

/* derived names: the class whose vtable is at 0x16bfea0
 * (config/vtables.derived.base.txt, stored by FUN_00f96270 FUN_00f96800),
 * derived from Object00c1b7f0. Its fields are traced only where its
 * destructor FUN_00f96800 uses them: the shape of FUN_00f1a950
 * (leaf_00f1a950.cpp) with the members at this class's offsets;
 * the pool of the part at +0x2f0 is given up and the object at +0x2e8 released while the int at +0x268 is set; the block at +0xbf0, the part at +0x2f0, the block at +0x2d0 and the array at +0x2a8 go first of the members. */
class Object016bfea0 : public Object00c1b7f0, public Object013cd320 /* derived name */
{
  public:
    /* FUN_00f96270 (func_00fba4b0.cpp, the unit whose VECTOR_W it reads):
     * the form of Object016c23e0's constructor with this class's offsets */
    Object016bfea0(const Name &name);

    virtual ~Object016bfea0();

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

  public:
    /* the makers of func_00fbaaf0.cpp hand on the addresses of lanes of the next three */
    Float4 unknown1f4; /* +0x1f4: ones from the constructor; not traced */
    Float4 unknown204; /* +0x204: ones from the constructor; not traced */
    Float4 unknown214; /* +0x214: ones from the constructor; not traced */

  private:
    Float4 unknown224; /* +0x224: ones from the constructor; not traced */
    float unknown234;  /* +0x234: 1.0f from the constructor; not traced */
    u8 unknown238[0x8];
    Float4 unknown240; /* +0x240: zero from the constructor; not traced */
    float unknown250;  /* +0x250: -1.0f from the constructor; not traced */
    int unknown254;    /* +0x254: zero from the constructor; not traced */
    Name name258;      /* +0x258: set by the constructor, released by the destructor */
    bool unknown25c;   /* +0x25c: false from the constructor; not traced */
    int unknown260;    /* +0x260: -1 from the constructor; not traced */
    int unknown264;    /* +0x264: -1 from the constructor; not traced */
    int active268;     /* +0x268: cleared by the destructor where it is set */
    int unknown26c;    /* +0x26c: zero from the constructor; not traced */

  public:
    Registry00f516f0 *registry; /* +0x270: the array this object is entered in, or null */
    Object016bfed8 *maker;      /* +0x278: the object whose slot 5 made it (FUN_00fa1bf0) */
    /* +0x280: a counted reference, the group of the context it was made in */
    AtomicRef0045c470<Object016b9108> held;

    /* called by its maker's slot 5 with the context (FUN_00fa1bf0); not traced */
    void FUN_00f96d50(Context016b4560 *context); /* derived name */

  private:
    void *unknown288; /* +0x288: null from the constructor; not traced */
    void *unknown290; /* +0x290: null from the constructor; not traced */
    u8 unknown298[0x8];

  public:
    Solver00f9ab50 *solver; /* +0x2a0 */

  private:
    Array01343a80<Element0101ece0> array2a8; /* +0x2a8: an array of named elements */
    u8 unknown2c0[0x10];

  public:
    /* +0x2d0: an int per kind of plane (FUN_00fa6c50 at 0xfaa660 by index,
     * FUN_00fa5620 the fourth) */
    Array01343a80<int> planeKinds;
    Released0101ece0
        *object2e8; /* +0x2e8: released through its slot 3 while the object is active */
    Object016d4b58
        part2f0; /* +0x2f0: a member destroyed by FUN_013dc6c0; its pool is given up while the object is active */

  private:
    Float4 unknownbe0;           /* +0xbe0: zero from the constructor; not traced */
    Array01343a80<int> arraybf0; /* +0xbf0: the element is not traced */
};

#endif
