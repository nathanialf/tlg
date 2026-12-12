/* src/include/tlg_game_object016aa5d8.h: the class whose vtable is at
 * 0x16aa5d8 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016AA5D8_H
#define TLG_GAME_OBJECT016AA5D8_H

#include "tlg_types.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object016aaa40.h"
#include "tlg_math.h"
#include "tlg_simd.h"
#include "tlg_game_frame.h"

/* derived names: the class whose vtable is at 0x16aa5d8
 * (config/vtables.derived.base.txt, stored by its constructor FUN_004e1910 and its
 * destructor FUN_004e1d20), derived from Object016aaa40. Its fields are traced
 * where the destructor tears them down (the arrays' owner indexes and locks
 * stored by the constructor at +0x10 and +0x14 of each): a counted
 * reference, arrays of names, arrays of values with no destructor (their
 * elements not traced) and names. The destructor is the class's key function
 * (leaf_004e1d20.cpp), so that unit emits the vtable and the destructors. */

/* derived names: the part at +0x90 of the member below, 0x30 bytes: made
 * with its array and the unit's VECTOR_W, then set back by its own reset
 * (the constructor stores +0xb0 at 0x4e1afc before the two ints and the
 * array's emptying, and again after them, 0x4e1ba5), which the member's
 * reset repeats in the same order (FUN_01353c60). Both are defined in
 * func_004e7580.cpp, the unit whose VECTOR_W they read. */
struct Part016aa5d8_2f0 { /* derived name */
    Part016aa5d8_2f0();
    void reset();

    int unknown0;                /* +0x0 */
    int unknown4;                /* +0x4 */
    Array01343a80<Vec4> values8; /* +0x8: emptied to no capacity by the reset */
    Vec4 unknown20;              /* +0x20: VECTOR_W */
};

/* derived names: the member at +0x260 of the class below, 0x108 bytes:
 * its reset (FUN_01353c60, func_004e7580.cpp, the unit whose VECTOR_W it
 * reads) is called by the constructor (0x4e1bfa) and by slot 30
 * (0x4e33a8). 0x120 bytes (16-byte aligned: the reset's vmovaps), so the
 * class's array at +0x368 is its last member. Its array at +0x98 holds 16-byte-aligned elements (the
 * reset's reallocation passes 0x10); the other fields are named by offset,
 * their meaning not traced. */
struct Member016aa5d8_260 { /* derived name */
    Member016aa5d8_260();
    void reset();

    Vec4 unknown0; /* +0x0: (0, 0, 1, 1) from the reset */
    int unknown10; /* +0x10 */
    u8 unknown14[0xc];
    /* +0x20: added to the position by slot 22 in the flying states (read
     * lane by lane, its w copied), cleared by the reset */
    Float4A offset; /* derived name */
    /* +0x30: VECTOR_W from the reset; slot 22 turns the rotation by it
     * (FUN_013439c0) */
    Float4A rotation; /* derived name */
    int unknown40;    /* +0x40 */
    u8 unknown44[0x4];
    u64 unknown48[3];        /* +0x48 */
    Vec4 unknown60[3];       /* +0x60 */
    Part016aa5d8_2f0 part90; /* +0x90 */
    Vec4 unknownc0[4];       /* +0xc0 */
    int unknown100;          /* +0x100 */
    /* +0x108: elements not traced; the class's destructor releases its
     * block before the one at +0x98 (0x4e1df7, 0x4e1e38) */
    Array01343a80<u32> values108;
};

/* derived names: the two frames at +0x380 of the class below, made and
 * then set to the same values again (the constructor's eight stores from
 * 0x4e1c0e to 0x4e1c66, before the fields after them; func_004e7580.cpp) */
struct Frames016aa5d8_380 { /* derived name */
    Frames016aa5d8_380();

    Frame016c1128 frame0;  /* +0x0 */
    Frame016c1128 frame20; /* +0x20: (0, 0, 0, 1) and VECTOR_W from slot 29 */
};

class Object016aa5d8 : public Object016aaa40 /* derived name */
{
  public:
    /* FUN_004e1910, func_004e7580.cpp */
    Object016aa5d8(const Name &name);
    virtual ~Object016aa5d8();
    /* slot 7 (its pointer at 0x16aa620): FUN_004e2330 (func_004e7580.cpp) */
    virtual void FUN_001af750();
    /* slot 8 (its pointer at 0x16aa628): FUN_004e2790 (leaf_004e2790.cpp) */
    virtual void slot8(); /* derived name */
    /* slot 22 (FUN_004e6d40, leaf_004e6d40.cpp) */
    virtual void slot22(void *argument, Float4A *position, Float4A *rotation,
                        float step); /* derived name */
    /* slot 29 (0x16aa6d0): func_004e7580.cpp */
    virtual void FUN_004e31c0();
    /* slot 30 (0x16aa6d8): not written */
    virtual void FUN_004e32e0();

  private:
    Ref00503fb0<Object016b9108> held1a0;     /* +0x1a0 */
    Array01343a80<Name> names1a8;            /* +0x1a8 */
    Array01343a80<Name> names1c0;            /* +0x1c0 */
    Array01343a80<Name> names1d8;            /* +0x1d8 */
    Array01343a80<Name> names1f0;            /* +0x1f0 */
    Array01343a80<Entry016aaa40> entries208; /* +0x208 */
    Name name220;                            /* +0x220 */
    Name name224;                            /* +0x224 */
    u8 unknown228[0x8];
    /* +0x230, +0x240: the root joint's ("jt_Origin") offset at the end of
     * the clips of the states "BUTTERFLY_fly_start" and "BUTTERFLY_fly_end"
     * (slot 7), cleared by the constructor */
    Vec4 flyStartOrigin;          /* derived name */
    Vec4 flyEndOrigin;            /* derived name */
    bool originsRead;             /* +0x250: set by slot 7; derived name */
    Member016aa5d8_260 member260; /* +0x260 */
    Frames016aa5d8_380 frames380; /* +0x380 */
    int unknown3c0;               /* +0x3c0 */
    int unknown3c4;               /* +0x3c4 */
    u8 unknown3c8;                /* +0x3c8 */
    Vec4 unknown3d0;              /* +0x3d0 */
    u64 unknown3e0;               /* +0x3e0 */
    u8 unknown3e8[0x8];
    int unknown3f0;      /* +0x3f0 */
    float unknown3f4[4]; /* +0x3f4: (1, 1, 1, 4) */
    float unknown404;    /* +0x404: 0.1 */
    int unknown408;      /* +0x408 */
    float unknown40c[4]; /* +0x40c: (10, 40, 10, 30) */
    float unknown41c;    /* +0x41c: 1.7 */
    float unknown420;    /* +0x420: 5 */
    Name name424;        /* +0x424 */
    Name name428;        /* +0x428 */
    Name name42c;        /* +0x42c */
};

#endif
