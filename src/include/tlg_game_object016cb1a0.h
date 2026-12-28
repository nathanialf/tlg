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
 * either): the destructor is not virtual. The slots are the class's own
 * methods (leaf_0135e280.cpp to leaf_0135e480.cpp, leaf_005b04b0.cpp,
 * leaf_005b0500.cpp). 0x34 bytes. */
class Object016cb1a0 /* derived name */
{
  public:
    Object016cb1a0()
        : state8(), name18(D_15c91d2, false), name1c(D_15c91dc, false), name20(D_158608d, false),
          name24(D_1586095, false), name28(D_15860a3, false), name2c(D_15860af, false),
          name30(D_15860b7, false)
    {
    }

    /* derived names: the eighteen slots of 0x16cb1a0, each in its own unit but
     * slot 9 (0x42d0, 0 returned) */
    virtual int slot0() const;
    virtual int slot1() const;
    virtual int slot2() const;
    virtual int slot3() const;
    virtual int slot4() const;
    virtual int slot5() const;
    virtual int slot6() const;
    virtual int slot7() const;
    virtual int slot8() const;
    virtual int slot9() const;
    virtual int slot10(const Array05943280<Name> *ids) const;
    virtual int slot11() const;
    virtual int slot12() const;
    virtual int slot13(const Array05943280<Name> *ids) const;
    virtual int slot14(const Array05943280<Name> *ids) const;
    virtual int slot15() const;
    virtual int slot16() const;
    virtual int slot17() const;

  private:
    /* +0x8: zero, one 16-byte store; the second (+0xc) a kind the slots
     * compare with one or two values each, the last (+0x14) one compared with
     * 1 to 4 (slots 0 and 1) */
    int state8[4]; /* derived name */
    Name name18;   /* +0x18 */
    Name name1c;   /* +0x1c */
    Name name20;   /* +0x20 */
    Name name24;   /* +0x24 */
    Name name28;   /* +0x28 */
    Name name2c;   /* +0x2c */
    Name name30;   /* +0x30 */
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
          value550(), value570()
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
    Value005c61fe value550;        /* +0x550 */
    Value005c61fe value570;        /* +0x570 */
    Member0135d010 member590;      /* +0x590 */
    Member0135d360 member780;      /* +0x780 */
    Member0135d360 memberd50;      /* +0xd50 */
    Object016cb240 member1320;     /* +0x1320: its destructor 0x135c520 called */
};

/* derived names: a 0x6c-byte record of Part016abb00, twice at +0x2d8:
 * four floats of 1 (one unaligned 16-byte store of the constant at
 * 0x1531c20), 21 zero words and two words of -1 (0x5b0cd1 to 0x5b0d33) */
struct Record016abb00 /* derived name */
{
    Record016abb00() : scale(1, 1, 1, 1), unknown10()
    {
        unknown64 = unknown68 = -1;
    }

    Float4 scale;        /* +0x0: 1 each */
    u32 unknown10[0x15]; /* +0x10: zero */
    int unknown64;       /* +0x64: -1 */
    int unknown68;       /* +0x68: -1 */
};

/* derived names: the fourth base of Object016abb00, a weight at +0x19c8 of it
 * made zero. The 24 zero bytes ahead of it (Part016abb00's last) and this
 * word are one block only at the link (28 bytes from +0x19b0, 0x5b0d5c and
 * 0x5b0d64, after the first words of the records at +0x19d0): at the unit
 * stage no one function stores both, or the block would stand before
 * 0x5b0d3d. */
struct Weight005b0d5c /* derived name */
{
    Weight005b0d5c() : weight(0) {}

    float weight; /* +0x0 */
};

/* derived names: the fifth base of Object016abb00, at +0x19d0 of it, 0x2f0
 * bytes, records of 0 and 0 in Member0135d010's manner: three, three zero
 * words, three, then two runs of four after 16 zero bytes each, and 32 zero
 * bytes. Its constructor is still a call at the unit stage and goes in line
 * at the link (0x5b0d3d to 0x5b1234): the chunks of 16 stores counted from
 * its first one part the ids of the record at +0x140 (its first two words two
 * stores at 0x5b0f89) and not those of the record at +0x210 (one quadword,
 * 0x5b10f1). The first record's address is one step from the object's (its
 * two words merged, 0x5b0d51: the DAG combiner compares the stores' base
 * addresses), so the records are the object's own base. */
struct Records005b0d3d /* derived name */
{
    Records005b0d3d()
        : entry0(0, 0), entry30(0, 0), entry60(0, 0), unknown90(), entrya0(0, 0), entryd0(0, 0),
          entry100(0, 0), unknown130(), entry140(0, 0), entry170(0, 0), entry1a0(0, 0),
          entry1d0(0, 0), unknown200(), entry210(0, 0), entry240(0, 0), entry270(0, 0),
          entry2a0(0, 0), unknown2d0()
    {
    }

    Entry0135de10 entry0;     /* +0x0 */
    Entry0135de10 entry30;    /* +0x30 */
    Entry0135de10 entry60;    /* +0x60 */
    Triple0135d010 unknown90; /* +0x90 */
    u8 unknown9c[0x4];
    Entry0135de10 entrya0;  /* +0xa0 */
    Entry0135de10 entryd0;  /* +0xd0 */
    Entry0135de10 entry100; /* +0x100 */
    u64 unknown130[0x2];    /* +0x130 */
    Entry0135de10 entry140; /* +0x140 */
    Entry0135de10 entry170; /* +0x170 */
    Entry0135de10 entry1a0; /* +0x1a0 */
    Entry0135de10 entry1d0; /* +0x1d0 */
    u64 unknown200[0x2];    /* +0x200 */
    Entry0135de10 entry210; /* +0x210 */
    Entry0135de10 entry240; /* +0x240 */
    Entry0135de10 entry270; /* +0x270 */
    Entry0135de10 entry2a0; /* +0x2a0 */
    u64 unknown2d0[0x4];    /* +0x2d0 */
};

/* derived names: two weighted records of 5 and 0.2, +0x260 of Part016abb00,
 * a class of their own: the constructor's body makes both weights zero again
 * in one statement, the second's first (0x5b0cb3, 0x5b0cbd, before the word
 * after the pair, 0x5b0cc7) */
struct Pair005b0cb3 /* derived name */
{
    Pair005b0cb3() : entry0(5, 0.2f), entry38(5, 0.2f)
    {
        entry0.weight = entry38.weight = 0;
    }

    WeightedEntry0135de10 entry0;  /* +0x0 */
    WeightedEntry0135de10 entry38; /* +0x38 */
};

/* derived names: the third base of Object016abb00, at +0x1600 of it, 0x3c8
 * bytes without virtuals: FUN_005b05b0 makes its fields before it stores
 * the class's two vptrs (0x5b08a9 to 0x5b1234), as a base's constructor
 * runs first. Weighted records of 5 and 0.2, the two Record016abb00, then 24
 * zero bytes. */
struct Part016abb00 /* derived name */
{
    Part016abb00()
        : unknown0(), entry10(5, 0.2f), entry48(5, 0.2f), entry80(5, 0.2f), entryb8(5, 0.2f),
          unknownf0(0), unknown110(0), entry140(5, 0.2f), entry178(5, 0.2f), entry1b0(5, 0.2f),
          entry1e8(5, 0.2f), unknown220(0), unknown240(0), pair260(), unknown2d0(0), unknown3b0()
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
    Pair005b0cb3 pair260; /* +0x260 */
    int unknown2d0;       /* +0x2d0 */
    u8 unknown2d4[0x4];
    Record016abb00 records2d8[2]; /* +0x2d8 */
    u32 unknown3b0[0x6];          /* +0x3b0: zero */
};

/* derived names: the member at +0x1ce0 of Object016abb00, 0x30 bytes made
 * zero as one value before the words ahead of it (0x5b1246, 0x5b124e, then
 * 0x5b1256) */
struct State005b1246 /* derived name */
{
    u64 unknown0[0x4]; /* +0x0 */
    u32 unknown20;     /* +0x20 */
    int state24;       /* +0x24: 1 when FUN_004070b0 sets the value */
    float value28;     /* +0x28: a value of the world's tables (FUN_004070b0) */
    u32 unknown2c;     /* +0x2c */
};

/* derived names: the eight counted references at +0x1d18 of Object016abb00,
 * the shape of Object016abc58's (References005c63e5, tlg_game_object016cb260.h)
 * and a class of its own: each class's destructor has the eight releases in
 * line, which one class with one destructor for both does not give */
struct References016abb00 /* derived name */
{
    Ref00503fb0<Object016b9108> reference0;  /* +0x0 */
    Ref00503fb0<Object016b9108> reference8;  /* +0x8 */
    Ref00503fb0<Object016b9108> reference10; /* +0x10 */
    Ref00503fb0<Object016b9108> reference18; /* +0x18 */
    Ref00503fb0<Object016b9108> reference20; /* +0x20 */
    Ref00503fb0<Object016b9108> reference28; /* +0x28 */
    Ref00503fb0<Object016b9108> reference30; /* +0x30 */
    Ref00503fb0<Object016b9108> reference38; /* +0x38 */
};

/* derived name: the end of the player's variables, zero from the constructor:
 * the places of a lift, registered at +0x1db0 to +0x1df0 of
 * "PlayerPaVariableExt" (leaf_005abe60.cpp) */
struct Lift016abb00 {
    u32 unknown0[0x14];
    Float4Data liftPosRt;     /* +0x50: "liftPosRt" */
    Float4Data liftPosLf;     /* +0x60: "liftPosLf" */
    Float4Data liftBasePosRt; /* +0x70: "liftBasePosRt" */
    Float4Data liftBasePosLf; /* +0x80: "liftBasePosLf" */
    int liftPosUpdated;       /* +0x90: "liftPosUpdated" */
};

/* derived names: the class whose vtable is at 0x16abb00
 * (config/vtables.derived.base.txt, stored by its constructor FUN_005b05b0
 * and its complete destructor FUN_005b14b0), 0x1ea0 bytes (`mov edi,
 * 0x1ea0` before operator new in its creator FUN_005abd00): PaVariableExt
 * first (the destructor ends in a jump to 0x1358d70), Part016cb1a0 at
 * +0x190 (the second vptr, 0x16abb70, stored at +0x190 beside the first),
 * Part016abb00 at +0x1600, Weight005b0d5c at +0x19c8 and Records005b0d3d at
 * +0x19d0; Object016abc58's shape with 0x570 bytes more
 * (tlg_game_object016cb260.h). The complete destructor (leaf_005b14b0.cpp,
 * the class's key function, so that file emits the vtable) empties the
 * references at +0x1df8 and +0x1e00 by exchange, then the members go, last
 * first, and the bases; FUN_005b1ff0, slot 1, is the deleting one. */
class Object016abb00 : public PaVariableExt,
                       public Part016cb1a0,
                       public Part016abb00,
                       public Weight005b0d5c,
                       public Records005b0d3d /* derived name */
{
  public:
    Object016abb00(const Name &name); /* FUN_005b05b0 */
    virtual ~Object016abb00();

    /* derived name: 0x135e490, as Object016abc58's */
    virtual int paSlot9() const;

  private:
    u64 unknown1cc0[0x2]; /* +0x1cc0 */
    int unknown1cd0;      /* +0x1cd0 */
    Name name1cd4;        /* +0x1cd4 */
    u8 unknown1cd8[0x8];

  public:
    State005b1246 state1ce0; /* +0x1ce0 */

  private:
    float unknown1d10; /* +0x1d10: 3 */
    u8 unknown1d14[0x4];
    References016abb00 references1d18; /* +0x1d18 */
    u8 unknown1d58[0x8];

  public:
    Lift016abb00 unknown1d60; /* +0x1d60..+0x1df3: zero */

  private:
    u8 unknown1df4[0x4];
    AtomicRef0045c470<Object016b9108> held1df8; /* +0x1df8: emptied by exchange first */
    AtomicRef0045c470<Object016b9108> held1e00; /* +0x1e00: emptied by exchange first */
    Name name1e08;                              /* +0x1e08 */
    u32 unknown1e0c[0x6];                       /* +0x1e0c: zero */
    u8 unknown1e24[0xc];

  public:
    Values005c641d values1e30; /* +0x1e30 */
};

static_assert(sizeof(Part016abb00) == 0x3c8 && sizeof(Records005b0d3d) == 0x2f0 &&
                  sizeof(Object016abb00) == 0x1ea0,
              "Object016abb00's bases");

#endif
