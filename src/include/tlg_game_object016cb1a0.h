/* src/include/tlg_game_object016cb1a0.h: the class whose vtable is at 0x16cb1a0,
 * the class over it and Object016abb00 (game region; docs/TARGETS.md). Every
 * name here is derived. */
#ifndef TLG_GAME_OBJECT016CB1A0_H
#define TLG_GAME_OBJECT016CB1A0_H

#include "tlg_types.h"
#include "tlg_game_array.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object016cb108.h"
#include "tlg_game_object016cb240.h"
#include "tlg_game_object016cb260.h"

/* the seven names of Object016cb1a0, from literals (`literal` false) */
extern const char D_15c91d2[10];
extern const char D_15c91dc[10];
extern const char D_158608d[8];
extern const char D_1586095[14];
extern const char D_15860a3[12];
extern const char D_15860af[8];
extern const char D_15860b7[10];

/* derived names: the class whose vtable is at 0x16cb1a0
 * (config/vtables.derived.base.txt, stored by FUN_005b05b0 FUN_005b14b0),
 * the base of Part016cb1a0 (the second base of Object016abb00, at +0x190 of
 * it): FUN_005b05b0 stores its vptr at +0x190 (0x5b05de), clears the 16
 * bytes at +0x198 and makes the seven names, then stores the same vptr
 * again for the class over it (0x5b06f4); the complete destructor stores it
 * twice as well (0x5b1c8e before the members go, 0x5b1e20 before the names'
 * releases). The vtable holds eighteen slots and no destructor (its next
 * words at 0x16cb230 are the zero offset and type of 0x16cb240's), the
 * same eighteen as the secondary vtable at 0x16abb60 (no destructor thunk
 * either): the destructor is not virtual. The slots are matched as free
 * functions over Object0135e290 (leaf_0135e280.cpp to leaf_0135e480.cpp)
 * and are not declared here again (docs/FINISHING.md rule 6): the
 * placeholder virtual destructor below keeps the class polymorphic until
 * they become this class's methods. The vtable has no destructor slot, so
 * the placeholder is to go then (with the eleven rows re-pointed, a round
 * of its own). 0x34 bytes. */
class Object016cb1a0 /* derived name */
{
  public:
    Object016cb1a0()
        : unknown8(), name18(D_15c91d2, false), name1c(D_15c91dc, false), name20(D_158608d, false),
          name24(D_1586095, false), name28(D_15860a3, false), name2c(D_15860af, false),
          name30(D_15860b7, false)
    {
    }

    virtual ~Object016cb1a0() {}

  private:
    u64 unknown8[0x2]; /* +0x8: zero, one 16-byte store */
    Name name18;       /* +0x18 */
    Name name1c;       /* +0x1c */
    Name name20;       /* +0x20 */
    Name name24;       /* +0x24 */
    Name name28;       /* +0x28 */
    Name name2c;       /* +0x2c */
    Name name30;       /* +0x30 */
};

/* derived names: the class over Object016cb1a0 (its vtable merged into
 * 0x16cb1a0 by the link, config/vtables.derived.base.txt `merges`): adds no
 * slot. Object016cb260's members at 0x20 bytes further on (its fields from
 * +0x20, tlg_game_object016cb260.h): two zero floats at +0x40, three
 * weighted records of weight 1 (0x5b06fb to 0x5b0836), Member0135c800 at
 * +0xf0, two 16-byte zeros with a zero word each at +0x550 and +0x570
 * (0x5b0850 to 0x5b086a, between the first two members' calls),
 * Member0135d010 at +0x590, two Member0135d360 at +0x780 and +0xd50,
 * Object016cb240 at +0x1320 (0x135c520 its destructor). 0x1470 bytes. */
class Part016cb1a0 : public Object016cb1a0 /* derived name */
{
  public:
    Part016cb1a0()
        : unknown40(0), unknown44(0), entry48(1, 0, 0), entry80(1, 0, 0), entryb8(1, 0, 0),
          unknown550(), unknown560(0), unknown570(), unknown580(0)
    {
    }

  private:
    u8 unknown34[0xc];
    float unknown40;               /* +0x40 */
    float unknown44;               /* +0x44 */
    WeightedEntry0135de10 entry48; /* +0x48 */
    WeightedEntry0135de10 entry80; /* +0x80 */
    WeightedEntry0135de10 entryb8; /* +0xb8 */
    Member0135c800 memberf0;       /* +0xf0 */
    u64 unknown550[0x2];           /* +0x550 */
    int unknown560;                /* +0x560 */
    u8 unknown564[0xc];
    u64 unknown570[0x2]; /* +0x570 */
    int unknown580;      /* +0x580 */
    u8 unknown584[0xc];
    Member0135d010 member590;  /* +0x590 */
    Member0135d360 member780;  /* +0x780 */
    Member0135d360 memberd50;  /* +0xd50 */
    Object016cb240 member1320; /* +0x1320: its destructor 0x135c520 called */
};

/* derived names: a 0x6c-byte record of Part016abb00, twice at +0x2d8:
 * four floats of 1 (one unaligned 16-byte store of the constant at
 * 0x1531c20), 21 zero words and two words of -1 (0x5b0cd1 to 0x5b0d33) */
struct Record016abb00 /* derived name */
{
    Record016abb00() : unknown10(), unknown64(-1), unknown68(-1)
    {
        scale[0] = 1;
        scale[1] = 1;
        scale[2] = 1;
        scale[3] = 1;
    }

    float scale[4];      /* +0x0: 1 each */
    u32 unknown10[0x15]; /* +0x10: zero */
    int unknown64;       /* +0x64: -1 */
    int unknown68;       /* +0x68: -1 */
};

/* derived names: the third base of Object016abb00, at +0x1600 of it, 0x6b0
 * bytes without virtuals: FUN_005b05b0 makes its fields before it stores
 * the class's two vptrs (0x5b08a9 to 0x5b1234), as a base's constructor
 * runs first. Weighted records of 5 and 0.2, the two Record016abb00, then
 * records of 0 and 0 in Member0135d010's manner (a weighted one, two, three
 * zero words, three, then two runs of four after 16 zero bytes each). */
struct Part016abb00 /* derived name */
{
    Part016abb00()
        : unknown0(), entry10(5, 0.2f), entry48(5, 0.2f), entry80(5, 0.2f), entryb8(5, 0.2f),
          unknownf0(0), unknown110(0), entry140(5, 0.2f), entry178(5, 0.2f), entry1b0(5, 0.2f),
          entry1e8(5, 0.2f), unknown220(0), unknown240(0), entry260(5, 0.2f), entry298(5, 0.2f),
          unknown2d0(0), unknown3b0(), entry3c8(0, 0), entry400(0, 0), entry430(0, 0), unknown460(),
          entry470(0, 0), entry4a0(0, 0), entry4d0(0, 0), unknown500(), entry510(0, 0),
          entry540(0, 0), entry570(0, 0), entry5a0(0, 0), unknown5d0(), entry5e0(0, 0),
          entry610(0, 0), entry640(0, 0), entry670(0, 0), unknown6a0()
    {
    }

    u64 unknown0[0x2];             /* +0x0 (+0x1600) */
    WeightedEntry0135de10 entry10; /* +0x10 */
    WeightedEntry0135de10 entry48; /* +0x48 */
    WeightedEntry0135de10 entry80; /* +0x80 */
    WeightedEntry0135de10 entryb8; /* +0xb8 */
    int unknownf0;                 /* +0xf0 */
    u8 unknownf4[0x1c];
    int unknown110; /* +0x110 */
    u8 unknown114[0x2c];
    WeightedEntry0135de10 entry140; /* +0x140 */
    WeightedEntry0135de10 entry178; /* +0x178 */
    WeightedEntry0135de10 entry1b0; /* +0x1b0 */
    WeightedEntry0135de10 entry1e8; /* +0x1e8 */
    int unknown220;                 /* +0x220 */
    u8 unknown224[0x1c];
    int unknown240; /* +0x240 */
    u8 unknown244[0x1c];
    WeightedEntry0135de10 entry260; /* +0x260 */
    WeightedEntry0135de10 entry298; /* +0x298 */
    int unknown2d0;                 /* +0x2d0 */
    u8 unknown2d4[0x4];
    Record016abb00 records2d8[2];   /* +0x2d8 */
    u32 unknown3b0[0x6];            /* +0x3b0: zero */
    WeightedEntry0135de10 entry3c8; /* +0x3c8 */
    Entry0135de10 entry400;         /* +0x400 */
    Entry0135de10 entry430;         /* +0x430 */
    Triple0135d010 unknown460;      /* +0x460 */
    u8 unknown46c[0x4];
    Entry0135de10 entry470; /* +0x470 */
    Entry0135de10 entry4a0; /* +0x4a0 */
    Entry0135de10 entry4d0; /* +0x4d0 */
    u64 unknown500[0x2];    /* +0x500 */
    Entry0135de10 entry510; /* +0x510 */
    Entry0135de10 entry540; /* +0x540 */
    Entry0135de10 entry570; /* +0x570 */
    Entry0135de10 entry5a0; /* +0x5a0 */
    u64 unknown5d0[0x2];    /* +0x5d0 */
    Entry0135de10 entry5e0; /* +0x5e0 */
    Entry0135de10 entry610; /* +0x610 */
    Entry0135de10 entry640; /* +0x640 */
    Entry0135de10 entry670; /* +0x670 */
    u64 unknown6a0[0x2];    /* +0x6a0 */
};

/* derived names: the class whose vtable is at 0x16abb00
 * (config/vtables.derived.base.txt, stored by its constructor FUN_005b05b0
 * and its complete destructor FUN_005b14b0), 0x1ea0 bytes (`mov edi,
 * 0x1ea0` before operator new in its creator FUN_005abd00): Object016cb108
 * first (the destructor ends in a jump to 0x1358d70), Part016cb1a0 at
 * +0x190 (the second vptr, 0x16abb70, stored at +0x190 beside the first),
 * Part016abb00 at +0x1600; Object016abc58's shape with 0x570 bytes more
 * (tlg_game_object016cb260.h). The complete destructor (leaf_005b14b0.cpp,
 * the class's key function, so that file emits the vtable) empties the
 * references at +0x1df8 and +0x1e00 by exchange, then the members go, last
 * first, and the bases; FUN_005b1ff0, slot 1, is the deleting one. */
class Object016abb00 : public Object016cb108,
                       public Part016cb1a0,
                       public Part016abb00 /* derived name */
{
  public:
    Object016abb00(const Name &name); /* FUN_005b05b0 */
    virtual ~Object016abb00();

  private:
    u64 unknown1cb0[0x4]; /* +0x1cb0 */
    int unknown1cd0;      /* +0x1cd0 */
    Name name1cd4;        /* +0x1cd4 */
    u8 unknown1cd8[0x8];
    u64 unknown1ce0[0x4]; /* +0x1ce0 */
    u32 unknown1d00;      /* +0x1d00 */

  public:
    int state1d04;   /* +0x1d04: 1 when FUN_004070b0 sets the value */
    float value1d08; /* +0x1d08: a value of the world's tables (FUN_004070b0) */

  private:
    u32 unknown1d0c;   /* +0x1d0c */
    float unknown1d10; /* +0x1d10: 3 */
    u8 unknown1d14[0x4];
    /* +0x1d18 to +0x1d50: eight counted references, released last first */
    Ref00503fb0<Object016b9108> reference1d18; /* +0x1d18 */
    Ref00503fb0<Object016b9108> reference1d20; /* +0x1d20 */
    Ref00503fb0<Object016b9108> reference1d28; /* +0x1d28 */
    Ref00503fb0<Object016b9108> reference1d30; /* +0x1d30 */
    Ref00503fb0<Object016b9108> reference1d38; /* +0x1d38 */
    Ref00503fb0<Object016b9108> reference1d40; /* +0x1d40 */
    Ref00503fb0<Object016b9108> reference1d48; /* +0x1d48 */
    Ref00503fb0<Object016b9108> reference1d50; /* +0x1d50 */
    u8 unknown1d58[0x8];
    u32 unknown1d60[0x25]; /* +0x1d60..+0x1df3: zero */
    u8 unknown1df4[0x4];
    AtomicRef0045c470<Object016b9108> held1df8; /* +0x1df8: emptied by exchange first */
    AtomicRef0045c470<Object016b9108> held1e00; /* +0x1e00: emptied by exchange first */
    Name name1e08;                              /* +0x1e08 */
    u32 unknown1e0c[0x6];                       /* +0x1e0c: zero */
    u8 unknown1e24[0xc];
    u64 unknown1e30[0x2]; /* +0x1e30: zero */
    /* +0x1e40 to +0x1e88: four arrays whose elements have no destructor,
     * each with its lock word (the owner's index and a free lock at +0x10
     * and +0x14 of each); the element types are not traced */
    Array01343a80<u32> values1e40;
    Array01343a80<u32> values1e58;
    Array01343a80<u32> values1e70;
    Array01343a80<u32> values1e88;
};

#endif
