/* src/include/tlg_game_object016b3ae8.h: the 0x90-byte class whose vtable is
 * at 0x16b3ae8 (config/vtables.derived.base.txt), and the counted objects it
 * holds (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016B3AE8_H
#define TLG_GAME_OBJECT016B3AE8_H

#include "tlg_types.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b9108.h"
#include "tlg_math.h"

/* derived names: the object a manager's +0xa8 holds (FUN_004aeee0 sets it)
 * and FUN_004ae010 starts the class below from (FUN_00ad84a0): a range of
 * two floats at +0x24 and +0x28 and an int at +0x38. Their meaning is not
 * traced. */
class Value004aeee0 : public Object016b9108 /* derived name */
{
  public:
    /* a time drawn between two, by the same formula at both places (0xad84da to 0xad8511, 0x43fc27 to
     * 0x43fc63) */
    struct Span {   /* derived name */
        float high; /* +0x0 */
        float low;  /* +0x4 */

        /* defined with start() (leaf_00ad84a0.cpp): FUN_0043c7b0 adds the time behind the whole draw
         * (0x43fc6b), which its own text does not give: a function of another file, taken in line at
         * the link. That the file is this one is not proven */
        float drawn() const; /* derived name */
    };

    Span span24; /* +0x24 */
    u8 unknown2c[0xc];
    int unknown38; /* +0x38 */
    u8 unknown3c[0x14];

    Span spans50[8]; /* +0x50: by the count of soldiers (0x43fc1b) */
};

/* derived names: what the class below holds at +0x80: an object over the
 * root class whose byte at +0x24 takes the flag 0x80 when it is let go; not
 * traced further */
class Target00ad82b0 : public Object016b9108 /* derived name */
{
  public:
    u8 flags24; /* +0x24 */
};

/* derived names: made by FUN_004ae010 and FUN_004ae230 (the constructor in
 * line: the vptr, the two references at +0x80 cleared in one 16-byte store,
 * the rotation at +0x70 set to VECTOR_W; func_00ad8990.cpp) and started by
 * FUN_00ad84a0: flags at +0x8 to +0xd, a time at +0x14 drawn between the
 * value's two floats, two copies of a point at +0x40 and +0x50, a point at
 * +0x60, a rotation at +0x70 (FUN_004ae230 copies its argument there), a
 * counted reference at +0x80, exchanged, and the value held at +0x88. The
 * destructor (FUN_00ad82b0) marks the object at +0x80 (flag 0x80 at its
 * +0x24) and empties that reference by compare-and-swap; the members are
 * released after it. FUN_00ad8480, slot 1, is the deleting destructor. */
class Object016b3ae8 /* derived name */
{
  public:
    Object016b3ae8();
    virtual ~Object016b3ae8();

    /* 0xad84a0 */
    void start(const Float4A &position, Value004aeee0 &value); /* derived name */

    bool unknown8; /* +0x8 */
    bool unknown9; /* +0x9 */
    bool unknownA; /* +0xa */
    bool unknownB; /* +0xb */
    bool unknownC; /* +0xc */
    bool unknownD; /* +0xd */
    u8 unknownE[0x2];
    int unknown10;   /* +0x10 */
    float time14;    /* +0x14 */
    int unknown18;   /* +0x18 */
    int unknown1c;   /* +0x1c */
    float unknown20; /* +0x20 */
    u8 unknown24[0x1c];
    Float4A unknown40;  /* +0x40 */
    Float4A unknown50;  /* +0x50 */
    Float4A unknown60;  /* +0x60 */
    Float4A rotation70; /* +0x70 */

  private:
    AtomicRef0045c470<Target00ad82b0> held80; /* +0x80 */
    AtomicRef0045c470<Object016b9108> held88; /* +0x88 */
};

#endif
