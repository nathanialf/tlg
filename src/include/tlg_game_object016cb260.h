/* src/include/tlg_game_object016cb260.h: the classes whose vtables are at
 * 0x16cb260 and 0x16abc58 (game region; docs/TARGETS.md). Every name here
 * is derived. */
#ifndef TLG_GAME_OBJECT016CB260_H
#define TLG_GAME_OBJECT016CB260_H

#include "tlg_types.h"
#include "tlg_math.h"
#include "tlg_game_array.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object016cb108.h"
#include "tlg_game_object016cb240.h"
#include "tlg_game_plane00fbb4b0.h"

/* derived names: the member at +0xd0 of Object016cb260 (+0x260 of
 * Object016abc58), 0x460 bytes, made by FUN_0135c800 (not inlined):
 * eighteen weighted records (the first made with 1 and 1, the others with 5
 * and 0.2), a float, two 16-byte aligned values cleared by the body
 * (0x135cfbe, 0x135cfda) around a float made 1 (0x135ceb3) and two cleared
 * words, and two arrays with their locks whose elements have no destructor
 * (+0x430 and +0x448: the lock word at +0x14 of each stored free after the
 * owner's index, 0x135ceef), their blocks given back by the holder's
 * destructor (0x5c6dde, 0x5c6e1f). The body sets the weights in its own
 * order (0x135cf32 to 0x135d000). */
struct Member0135c800 /* derived name */
{
    Member0135c800(); /* FUN_0135c800 */

    WeightedEntry0135de10 entry0;   /* +0x0 */
    WeightedEntry0135de10 entry38;  /* +0x38 */
    WeightedEntry0135de10 entry70;  /* +0x70 */
    WeightedEntry0135de10 entrya8;  /* +0xa8 */
    WeightedEntry0135de10 entrye0;  /* +0xe0 */
    WeightedEntry0135de10 entry118; /* +0x118 */
    WeightedEntry0135de10 entry150; /* +0x150 */
    WeightedEntry0135de10 entry188; /* +0x188 */
    WeightedEntry0135de10 entry1c0; /* +0x1c0 */
    WeightedEntry0135de10 entry1f8; /* +0x1f8 */
    WeightedEntry0135de10 entry230; /* +0x230 */
    WeightedEntry0135de10 entry268; /* +0x268 */
    WeightedEntry0135de10 entry2a0; /* +0x2a0 */
    WeightedEntry0135de10 entry2d8; /* +0x2d8 */
    WeightedEntry0135de10 entry310; /* +0x310 */
    WeightedEntry0135de10 entry348; /* +0x348 */
    WeightedEntry0135de10 entry380; /* +0x380 */
    WeightedEntry0135de10 entry3b8; /* +0x3b8 */
    float unknown3f0;               /* +0x3f0 */
    u8 unknown3f4[0xc];
    /* +0x400 and +0x420: vectors with no constructor, each cleared by one
     * aligned store in the body (0x135cfbe, 0x135cfda); four float stores
     * would merge into a memset at the block's end (MemCpyOptimizer.cpp
     * tryMergingIntoMemset inserts where its scan stops), and a Float4A's
     * empty constructor leaves the member's address in the entry block,
     * which keeps it in a register across the arrays' heap index */
    Vec4 unknown400;  /* +0x400 */
    float unknown410; /* +0x410: 1 */
    float unknown414; /* +0x414 */
    float unknown418; /* +0x418 */
    u8 unknown41c[0x4];
    Vec4 unknown420;              /* +0x420 */
    Array01343a80<u32> values430; /* +0x430: the element type is not traced */
    Array01343a80<u32> values448; /* +0x448: the element type is not traced */
};

/* derived names: the two members at +0x760 and +0xd30 of Object016cb260
 * (+0x8f0 and +0xec0 of Object016abc58), 0x5d0 bytes each, made by
 * FUN_0135d360 (not inlined, no call in it): six weighted records, a
 * 16-byte value made zero (0x135d4f8) and cleared again last by the
 * body (0x135dd85), an array of four records with no weight (its
 * constructor loop ends the block, so the value's memset stands before
 * the array's first store, 0x135d57e), fifteen weighted records
 * (every record made with 5 and 0.2), two arrays with their locks whose
 * elements have no destructor at +0x568 and +0x580 (the lock word at +0x14
 * of each stored free after the owner's index, 0x135dcde, 0x135dd20), their
 * blocks given back by the holder's destructor (0x5c6cda to 0x5c6d9d), and
 * a 16-byte value made zero at +0x5c0. The body sets the weights in its own
 * order (0x135dd30 to 0x135dd80). */
struct Member0135d360 /* derived name */
{
    Member0135d360(); /* FUN_0135d360 */

    WeightedEntry0135de10 entry0;  /* +0x0 */
    WeightedEntry0135de10 entry38; /* +0x38 */
    WeightedEntry0135de10 entry70; /* +0x70 */
    WeightedEntry0135de10 entrya8; /* +0xa8 */
    float weighte0;                /* +0xe0 */
    u8 unknowne4[0x4];
    Entry0135de10 entrye8;          /* +0xe8: its +0x24 made 1 (0x135d4c4) */
    WeightedEntry0135de10 entry118; /* +0x118 */
    Float4 unknown150;              /* +0x150 */
    Entry0135de10 entries160[4];    /* +0x160 */
    WeightedEntry0135de10 entry220; /* +0x220 */
    WeightedEntry0135de10 entry258; /* +0x258 */
    WeightedEntry0135de10 entry290; /* +0x290 */
    WeightedEntry0135de10 entry2c8; /* +0x2c8 */
    WeightedEntry0135de10 entry300; /* +0x300 */
    WeightedEntry0135de10 entry338; /* +0x338 */
    WeightedEntry0135de10 entry370; /* +0x370 */
    WeightedEntry0135de10 entry3a8; /* +0x3a8 */
    WeightedEntry0135de10 entry3e0; /* +0x3e0 */
    WeightedEntry0135de10 entry418; /* +0x418 */
    WeightedEntry0135de10 entry450; /* +0x450 */
    WeightedEntry0135de10 entry488; /* +0x488 */
    WeightedEntry0135de10 entry4c0; /* +0x4c0 */
    WeightedEntry0135de10 entry4f8; /* +0x4f8 */
    WeightedEntry0135de10 entry530; /* +0x530 */
    /* +0x568, +0x580: the planes of the input's first and second record
     * (FUN_00fa67e0, FUN_00fa6a10) */
    Array01343a80<Plane00fbb4b0> planes568;
    Array01343a80<Plane00fbb4b0> planes580;
    u8 unknown598[0x28];
    Float4 unknown5c0; /* +0x5c0 */
};

/* derived names: three zero words at +0x70 of Member0135d010, made as one
 * value (an 8-byte and a 4-byte store, 0x135d09b) and cleared again last
 * first by the owner's body (0x135d33d to 0x135d34b) */
struct Triple0135d010 /* derived name */
{
    int unknown0; /* +0x0 */
    int unknown4; /* +0x4 */
    int unknown8; /* +0x8 */
};

/* derived names: the member at +0x570 of Object016cb260 (+0x700 of
 * Object016abc58), 0x1f0 bytes (up to the next member at +0x760), made by
 * FUN_0135d010 (not inlined), with nothing to release: two weighted records
 * (their weights made zero first), three zero words, three records, then
 * four records each after a weight the constructor's body alone stores
 * (their first stores are the records' own, 0x135d15a). The body makes
 * every weight zero again and the three words, last first. */
struct Member0135d010 /* derived name */
{
    Member0135d010(); /* FUN_0135d010 */

    WeightedEntry0135de10 entry0;  /* +0x0 */
    WeightedEntry0135de10 entry38; /* +0x38 */
    Triple0135d010 unknown70;      /* +0x70 */
    u8 unknown7c[0x4];
    Entry0135de10 entry80; /* +0x80 */
    Entry0135de10 entryb0; /* +0xb0 */
    Entry0135de10 entrye0; /* +0xe0 */
    float weight110;       /* +0x110 */
    u8 unknown114[0x4];
    Entry0135de10 entry118; /* +0x118 */
    float weight148;        /* +0x148 */
    u8 unknown14c[0x4];
    Entry0135de10 entry150; /* +0x150 */
    float weight180;        /* +0x180 */
    u8 unknown184[0x4];
    Entry0135de10 entry188; /* +0x188 */
    float weight1b8;        /* +0x1b8 */
    u8 unknown1bc[0x4];
    Entry0135de10 entry1c0; /* +0x1c0 */
};

/* derived names: the two records at +0x530 and +0x550 of Object016cb260,
 * 0x20 bytes: a 16-byte value and a word, made zero by a constructor of
 * their own (each one 20-byte clear before the address of the next member
 * is taken: 0x5c61f3 to 0x5c6218) */
struct Value005c61fe /* derived name */
{
    Value005c61fe() : unknown0(), unknown10(0) {}

    u64 unknown0[0x2]; /* +0x0 */
    int unknown10;     /* +0x10 */
    u8 unknown14[0xc];
};

/* derived names: the class whose vtable is at 0x16cb260
 * (config/vtables.derived.base.txt, stored by FUN_005c6060 FUN_005c6620),
 * the second base of Object016abc58, at +0x190 of it (both store its vptr
 * there, 0x16cb270, the second after the members of Object016abc58 are
 * gone): its constructor and destructor are in line in that class's.
 * 0x1450 bytes, 16-byte aligned (its first member's aligned fields). Its
 * constructor (in line in FUN_005c6060) zeroes, after its base's words at
 * +0x8..+0x10, the words at +0x20/+0x24 (each a dword store), makes
 * three weighted records of weight 1 (tlg_game_object016cb240.h), then its
 * members, the two records at +0x530 and +0x550 (16 zero bytes and a zero
 * word each) between the first two members' calls. */
/* derived names: the three float zeros at +0x8..+0x10 of Object016cb260,
 * a base without virtuals placed after its vptr: FUN_005c6060 stores them
 * before the vptr at +0x190 (0x5c6084 to 0x5c60a9), as a base's
 * constructor runs before the class stores its own vptr */
struct Base016cb260 /* derived name */
{
    Base016cb260() : unknown0(0), unknown4(0), unknown8(0) {}

    float unknown0; /* +0x0 */
    float unknown4; /* +0x4 */
    float unknown8; /* +0x8 */
};

class Object016cb260 : public Base016cb260 /* derived name */
{
  public:
    Object016cb260()
        : unknown20(0), unknown24(0), entry28(1, 0, 0), entry60(1, 0, 0), entry98(1, 0, 0),
          value530(), value550()
    {
    }

    virtual ~Object016cb260() {}

  private:
    u8 unknown14[0xc];
    float unknown20;               /* +0x20 */
    float unknown24;               /* +0x24 */
    WeightedEntry0135de10 entry28; /* +0x28 */
    WeightedEntry0135de10 entry60; /* +0x60 */
    WeightedEntry0135de10 entry98; /* +0x98 */
    Member0135c800 memberd0;       /* +0xd0 */
    Value005c61fe value530;        /* +0x530 */
    Value005c61fe value550;        /* +0x550 */
    Member0135d010 member570;      /* +0x570 */
    Member0135d360 member760;      /* +0x760 */
    Member0135d360 memberd30;      /* +0xd30 */
    Object016cb240 member1300;     /* +0x1300: its destructor 0x135c520 called */
};

/* derived names: the class whose vtable is at 0x16abc58
 * (config/vtables.derived.base.txt, stored by its constructor FUN_005c6060
 * and its complete destructor FUN_005c6620), 0x1910 bytes (`mov edi,
 * 0x1910` before operator new in its creator FUN_005c1730), derived from
 * PaVariableExt (the constructor calls 0x13589f0 first, the destructor
 * ends in a jump to 0x1358d70), Object016cb260 at +0x190 and Part016abc58
 * at +0x15e0. The complete
 * destructor FUN_005c6620 (leaf_005c6620.cpp, the class's key function, so
 * that file emits the vtable) has an empty body: the members' destructors
 * run last first, then the second base's in line, then the first base's.
 * FUN_005c6e80, slot 1, is the deleting one. Members from the destructor's
 * releases; the rest is not traced. */
/* derived names: the first piece of Part016abc58: a 16-byte value made zero,
 * then a record whose weight the constructor's body alone stores, as
 * Member0135d010's (0x5c6260, the record from 0x5c626c, the weight after it
 * at 0x5c62c4) */
struct Piece005c6260 /* derived name */
{
    Piece005c6260() : unknown0(), entry18(5, 0.2f)
    {
        weight10 = 0;
    }

    u64 unknown0[0x2]; /* +0x0 */
    float weight10;    /* +0x10 */
    u8 unknown14[0x4];
    Entry0135de10 entry18; /* +0x18: 5 and 0.2 */
};

/* derived names: the third base of Object016abc58, at +0x15e0 of it, 0x140
 * bytes without virtuals: FUN_005c6060 makes its fields before it stores
 * the class's two vptrs (0x5c6260 to 0x5c63b1), as a base's constructor
 * runs first; the members of Object016abc58 come after them. */
struct Part016abc58 /* derived name */
{
    Part016abc58() : unknown50(0), unknown70(0), entryd0(0, 0), entry108(0, 0) {}

    Piece005c6260 piece0; /* +0x0 (+0x15e0) */
    u8 unknown48[0x8];
    int unknown50; /* +0x50 */
    u8 unknown54[0x1c];
    int unknown70; /* +0x70 */
    u8 unknown74[0x5c];
    WeightedEntry0135de10 entryd0;  /* +0xd0 */
    WeightedEntry0135de10 entry108; /* +0x108 */
};

/* derived names: the eight counted references at +0x1788 of Object016abc58, a
 * class of their own: its constructor clears them as one block before the
 * members after them (0x5c63e5, 0x5c63ed), the destructor releases them last
 * first (0x5c6882 on) */
struct References005c63e5 /* derived name */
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

/* derived names: the member at +0x18a0 of Object016abc58, a class of its own:
 * a 16-byte value made zero, cleared with the first array's words as one block
 * before the references ahead of it (0x5c641d), then four arrays whose
 * elements have no destructor, each with its lock word (the constructor stores
 * each owner's index and a free lock at +0x10 and +0x14 of it); the element
 * types of the first three are not traced */
struct Values005c641d /* derived name */
{
    Values005c641d() : unknown0() {}

    u64 unknown0[0x2];           /* +0x0 */
    Array01343a80<u32> values10; /* +0x10 */
    Array01343a80<u32> values28; /* +0x28 */
    Array01343a80<u32> values40; /* +0x40 */
    /* +0x58: registered "FootContact_velo" in both classes (+0x18f8 of
     * "SoldierPaVariableExt", +0x1e88 of "PlayerPaVariableExt"): the feet's
     * velocities (FUN_0147f100, FUN_013e8d20) */
    Array01343a80<Float4A> footContactVelo;
};

class Object016abc58 : public PaVariableExt,
                       public Object016cb260,
                       public Part016abc58 /* derived name */
{
  public:
    Object016abc58(const Name &name); /* FUN_005c6060 */
    virtual ~Object016abc58();

    /* derived name: the int at +0x19c (0x135e490, slot 9 of 0x16abc58 and of
     * Object016abb00's 0x16abb00) */
    virtual int paSlot9() const;

  private:
    u64 unknown1720[0x4]; /* +0x1720 */
    int unknown1740;      /* +0x1740 */
    Name name1744;        /* +0x1744 */
    u8 unknown1748[0x8];
    u64 unknown1750[0x6]; /* +0x1750 */
    float unknown1780;    /* +0x1780: 3 */
    u8 unknown1784[0x4];
    References005c63e5 references1788; /* +0x1788 */
    u8 unknown17c8[0x8];
    u32 unknown17d0[0x25]; /* +0x17d0..+0x1863: zero */
    u8 unknown1864[0x4];
    Ref00503fb0<Object016b9108> reference1868; /* +0x1868 */
    Ref00503fb0<Object016b9108> reference1870; /* +0x1870 */
    Name name1878;                             /* +0x1878 */
    u32 unknown187c[0x6];                      /* +0x187c: zero */
    u8 unknown1894[0xc];

  public:
    Values005c641d values18a0; /* +0x18a0 */
};

#endif
