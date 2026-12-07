/* src/include/tlg_game_object016a9a38.h: the class whose vtable is at 0x16a9a38
 * (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016A9A38_H
#define TLG_GAME_OBJECT016A9A38_H

#include "tlg_types.h"
#include "tlg_game_array.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object00abc3b0.h"
#include "tlg_game_object00abf490.h"
#include "tlg_game_object016a9990.h"
#include "tlg_game_object016b2930.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_value004af700.h"
#include "tlg_libc.h"
#include "tlg_math.h"

/* derived names: the object kept at +0x380 of Object016a9a38, 0x18 bytes
 * (`mov edi, 0x18` before operator new in FUN_0042dd90), set by that
 * constructor: 0, -1, 0 and -1 in one 16-byte store (its constant at
 * 0x152d020), -1.0f and a clear byte; freed by its destructor with operator
 * delete alone; not traced further */
struct Part016a9a38_380 { /* derived name */

    Part016a9a38_380()
        : unknown0(0), unknown4(0xffffffff), unknown8(0), unknownc(-1), unknown10(-1.0f),
          unknown14(0)
    {
    }

    u32 unknown0;    /* +0x0 */
    u32 unknown4;    /* +0x4 */
    u32 unknown8;    /* +0x8 */
    int unknownc;    /* +0xc */
    float unknown10; /* +0x10 */
    u8 unknown14;    /* +0x14 */
};

/* derived names: the object kept at +0x388 of Object016a9a38, 0x60 bytes
 * (`mov edi, 0x60` before operator new in FUN_0042dd90), set by that
 * constructor (an aligned 16-byte store of zero at +0x0, the floats from
 * +0x10 in one 32-byte store); freed by its destructor with operator delete
 * alone; not traced further */
struct Part016a9a38_388 { /* derived name */

    /* the fields set in the body in the base's order (the stores before
     * and after each run of zeros keep the runs apart: one 13-byte fill
     * from +0x48 and one 16-byte store at +0x0, the rest single stores) */
    Part016a9a38_388()
    {
        unknown42 = 0;
        unknown40 = 0;
        unknown3c = 0;
        unknown30 = -HUGE_VALF;
        unknown34 = 0;
        unknown10 = -HUGE_VALF;
        unknown14 = HUGE_VALF;
        unknown18 = HUGE_VALF;
        unknown1c = 0.5f;
        unknown20 = 1.5f;
        unknown24 = 0.0f;
        unknown28 = 0.0f;
        unknown2c = 0.0f;
        unknown45 = 0;
        unknown43 = 0;
        unknown48 = 0;
        unknown4c = 0;
        unknown50 = 0;
        unknown54 = 0;
        unknown5c = -1;
        unknown38 = 0;
        unknown44 = 0;
        unknown0 = Float4A(0.0f, 0.0f, 0.0f, 0.0f);
        unknown58 = -1;
    }

    Float4A unknown0; /* +0x0 */
    float unknown10;  /* +0x10 */
    float unknown14;  /* +0x14 */
    float unknown18;  /* +0x18 */
    float unknown1c;  /* +0x1c */
    float unknown20;  /* +0x20 */
    float unknown24;  /* +0x24 */
    float unknown28;  /* +0x28 */
    float unknown2c;  /* +0x2c */
    float unknown30;  /* +0x30 */
    int unknown34;    /* +0x34 */
    int unknown38;    /* +0x38 */
    int unknown3c;    /* +0x3c */
    u16 unknown40;    /* +0x40 */
    u8 unknown42;     /* +0x42 */
    u8 unknown43;     /* +0x43 */
    u8 unknown44;     /* +0x44 */
    u8 unknown45;     /* +0x45 */
    int unknown48;    /* +0x48 */
    int unknown4c;    /* +0x4c */
    int unknown50;    /* +0x50 */
    u8 unknown54;     /* +0x54 */
    int unknown58;    /* +0x58 */
    int unknown5c;    /* +0x5c */
};

/* derived names: an element of the array at +0x1820 of Object016a9a38, 0x30
 * bytes (`lea rsi, [rcx+rcx*2]; shl rsi, 4`): an int, its name at +0x4
 * released by the array's teardown, and two 16-byte aligned points
 * (FUN_0045f700 makes one; FUN_004620a0 empties the array) */
struct Entry016a9a38_1820 { /* derived name */
    int unknown0;           /* +0x0 */
    Name name4;             /* +0x4 */
    Float4A unknown10;      /* +0x10 */
    Float4A unknown20;      /* +0x20 */
};

/* derived names: the class whose vtable is at 0x16a9a38
 * (config/vtables.derived.base.txt, stored by FUN_0042dd90 FUN_0042e5e0), 0x1840 bytes
 * (`mov edi, 0x1840` before operator new in its creator FUN_0042dc30),
 * derived from Object016a9990 (its complete destructor FUN_0042e5e0 ends
 * `jmp 0x42ca10`). The destructor's body empties five references by
 * exchange and deletes the four objects at +0x370 to +0x388; the members are
 * then released, the last first. The fields are traced from that
 * destructor; the rest is not traced. FUN_0042f930, slot 1, is the
 * deleting destructor. */
class Object016a9a38 : public Object016a9990 /* derived name */
{
  public:
    Object016a9a38(const Name &name); /* FUN_0042dd90 */
    virtual ~Object016a9a38();

    /* FUN_004303d0 (leaf_004303d0.cpp): the two names, the value at
     * +0x17e0 and the value at +0x1810 put back, the two arrays emptied */
    void clearTargets(); /* derived name */

  private:
    Weights016b2930 weights110; /* +0x110: as Object016b2930's at +0x320 */
    u8 unknown220[0x8];
    Ref00503fb0<Object016b9108> reference228; /* +0x228 */
    u8 unknown230[0x110];
    Ref00503fb0<Object016b9108> reference340; /* +0x340 */
    Ref00503fb0<Object016b9108> reference348; /* +0x348 */
    Ref00503fb0<Object016b9108> reference350; /* +0x350 */
    Ref00503fb0<Object016b9108> reference358; /* +0x358 */
    Ref00503fb0<Object016b9108> reference360; /* +0x360 */
    u8 unknown368[0x8];
    Object00abf490 *object370;                /* +0x370: null from the constructor's members */
    Object00abc3b0 *object378;                /* +0x378 */
    Part016a9a38_380 *object380;              /* +0x380 */
    Part016a9a38_388 *object388;              /* +0x388 */
    Ref00503fb0<Object016b9108> reference390; /* +0x390 */
    Name name398;                             /* +0x398 */
    Name name39c;                             /* +0x39c */
    int unknown3a0;                           /* +0x3a0 */
    u8 unknown3a4[0x4];
    u64 unknown3a8; /* +0x3a8: zeroed by the constructor's body */
    Name name3b0;   /* +0x3b0 */
    u8 unknown3b4[0x14];
    Ref00503fb0<Object016b9108> reference3c8; /* +0x3c8 */
    u8 unknown3d0[0x14];
    Name name3e4; /* +0x3e4 */
    Name name3e8; /* +0x3e8 */
    u8 unknown3ec[0x14];
    Array01343a80<int> array400;  /* +0x400: elements not traced */
    Array01343a80<Name> names418; /* +0x418 */
    u8 unknown430[0x8];
    Ref00503fb0<Object016b9108> reference438; /* +0x438 */
    Array01343a80<int> array440;              /* +0x440: elements not traced */
    u8 unknown458[0x108];
    Name name560; /* +0x560 */
    Name name564; /* +0x564 */
    u8 unknown568[0x58];
    int unknown5c0; /* +0x5c0 */
    int unknown5c4; /* +0x5c4 */
    int unknown5c8; /* +0x5c8 */
    u8 unknown5cc[0x4];
    Float4A unknown5d0; /* +0x5d0 */
    u8 unknown5e0[0x3c0];
    Ref00503fb0<Object016b9108> reference9a0; /* +0x9a0 */
    Ref00503fb0<Object016b9108> reference9a8; /* +0x9a8 */
    Array01343a80<int> array9b0;              /* +0x9b0: elements not traced */
    Name name9c8;                             /* +0x9c8 */
    u8 unknown9cc[0x3c];
    Name namea08; /* +0xa08 */
    u8 unknowna0c[0x6c];
    Name namea78; /* +0xa78 */
    u8 unknowna7c[0x2e4];
    Ref00503fb0<Object016b9108> referenced60; /* +0xd60 */
    u64 unknownd68;                           /* +0xd68: zeroed by the constructor's body */
    u8 unknownd70[0x4];
    Name named74; /* +0xd74 */
    u8 unknownd78[0x8];
    int unknownd80; /* +0xd80: 0x40 from the constructor */
    int unknownd84; /* +0xd84: 8 from the constructor */
    u8 unknownd88[0x868];
    u64 unknown15f0; /* +0x15f0: zeroed by the constructor's body */
    u8 unknown15f8[0x8];
    Ref00503fb0<Object016b9108> reference1600; /* +0x1600 */
    Name name1608;                             /* +0x1608 */
    Name name160c;                             /* +0x160c */
    u8 unknown1610[0x1d0];
    float unknown17e0; /* +0x17e0: -infinity when reset, then the game's value */
    Name name17e4;     /* +0x17e4 */
    Name name17e8;     /* +0x17e8 */
    u8 unknown17ec[0x4];
    /* +0x17f0: 16-byte aligned elements (the block given back with
     * alignment 0x10 at 0x430510), not traced further */
    Array01343a80<Float4A> array17f0;
    u8 unknown1808[0x8];
    Value004af700 value1810;                       /* +0x1810 */
    Array01343a80<Entry016a9a38_1820> entries1820; /* +0x1820 */
    u8 unknown1838[0x8];
};

#endif
