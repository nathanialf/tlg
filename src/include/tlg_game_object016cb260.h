/* src/include/tlg_game_object016cb260.h: the classes whose vtables are at
 * 0x16cb260 and 0x16abc58 (game region; docs/TARGETS.md). Every name here
 * is derived. */
#ifndef TLG_GAME_OBJECT016CB260_H
#define TLG_GAME_OBJECT016CB260_H

#include "tlg_types.h"
#include "tlg_math.h"
#include "tlg_game_array.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object016cb108.h"
#include "tlg_game_object016cb240.h"

/* derived names: the member at +0xd0 of Object016cb260 (+0x260 of
 * Object016abc58), 0x460 bytes, made by FUN_0135c800 (not inlined): two
 * 16-byte aligned stores at +0x400 and +0x420 (0x135cfbe, 0x135cfda), and
 * two arrays whose elements have no destructor at +0x430 and +0x448, their
 * blocks given back by the holder's destructor (0x5c6dde, 0x5c6e1f). The
 * rest is not traced. */
struct Member0135c800 /* derived name */
{
    Member0135c800(); /* FUN_0135c800 */

    u8 unknown0[0x400];
    Float4A unknown400; /* +0x400 */
    u8 unknown410[0x10];
    Float4A unknown420;           /* +0x420 */
    Array05943280<u32> values430; /* +0x430: the element type is not traced */
    Array05943280<u32> values448; /* +0x448: the element type is not traced */
};

/* derived names: the two members at +0x760 and +0xd30 of Object016cb260
 * (+0x8f0 and +0xec0 of Object016abc58), 0x5d0 bytes each, made by
 * FUN_0135d360 (not inlined): two arrays whose elements have no destructor
 * at +0x568 and +0x580, their blocks given back by the holder's destructor
 * (0x5c6cda to 0x5c6d9d). The rest is not traced. */
struct Member0135d360 /* derived name */
{
    Member0135d360(); /* FUN_0135d360 */

    u8 unknown0[0x568];
    Array05943280<u32> values568; /* +0x568: the element type is not traced */
    Array05943280<u32> values580; /* +0x580: the element type is not traced */
    u8 unknown598[0x38];
};

/* derived names: the member at +0x570 of Object016cb260 (+0x700 of
 * Object016abc58), 0x1f0 bytes (up to the next member at +0x760), made by
 * FUN_0135d010 (not inlined), with nothing to release. Not traced. */
struct Member0135d010 /* derived name */
{
    Member0135d010(); /* FUN_0135d010 */

    u8 unknown0[0x1f0];
};

/* derived names: the class whose vtable is at 0x16cb260
 * (config/vtables.derived.base.txt, stored by FUN_005c6060 FUN_005c6620),
 * the second base of Object016abc58, at +0x190 of it (both store its vptr
 * there, 0x16cb270, the second after the members of Object016abc58 are
 * gone): its constructor and destructor are in line in that class's.
 * 0x1450 bytes, 16-byte aligned (its first member's aligned fields). Its
 * constructor (in line in FUN_005c6060) zeroes the words at +0x8..+0x10
 * and +0x20/+0x24 (each a dword store: float zeros, as the records'), makes
 * three weighted records of weight 1 (tlg_game_object016cb240.h), then its
 * members, the two records at +0x530 and +0x550 (16 zero bytes and a zero
 * word each) between the first two members' calls. */
class Object016cb260 /* derived name */
{
  public:
    Object016cb260()
        : unknown8(0), unknownc(0), unknown10(0), unknown20(0), unknown24(0), entry28(1, 0, 0),
          entry60(1, 0, 0), entry98(1, 0, 0), unknown530(), unknown540(0), unknown550(),
          unknown560(0)
    {
    }

    virtual ~Object016cb260() {}

  private:
    float unknown8;  /* +0x8 */
    float unknownc;  /* +0xc */
    float unknown10; /* +0x10 */
    u8 unknown14[0xc];
    float unknown20;               /* +0x20 */
    float unknown24;               /* +0x24 */
    WeightedEntry0135de10 entry28; /* +0x28 */
    WeightedEntry0135de10 entry60; /* +0x60 */
    WeightedEntry0135de10 entry98; /* +0x98 */
    Member0135c800 memberd0;       /* +0xd0 */
    u64 unknown530[0x2];           /* +0x530 */
    int unknown540;                /* +0x540 */
    u8 unknown544[0xc];
    u64 unknown550[0x2]; /* +0x550 */
    int unknown560;      /* +0x560 */
    u8 unknown564[0xc];
    Member0135d010 member570;  /* +0x570 */
    Member0135d360 member760;  /* +0x760 */
    Member0135d360 memberd30;  /* +0xd30 */
    Object016cb240 member1300; /* +0x1300: its destructor 0x135c520 called */
};

/* derived names: the class whose vtable is at 0x16abc58
 * (config/vtables.derived.base.txt, stored by its constructor FUN_005c6060
 * and its complete destructor FUN_005c6620), 0x1910 bytes (`mov edi,
 * 0x1910` before operator new in its creator FUN_005c1730), derived from
 * Object016cb108 (the constructor calls 0x13589f0 first, the destructor
 * ends in a jump to 0x1358d70) and Object016cb260 at +0x190. The complete
 * destructor FUN_005c6620 (leaf_005c6620.cpp, the class's key function, so
 * that file emits the vtable) has an empty body: the members' destructors
 * run last first, then the second base's in line, then the first base's.
 * FUN_005c6e80, slot 1, is the deleting one. Members from the destructor's
 * releases; the rest is not traced. */
class Object016abc58 : public Object016cb108, public Object016cb260 /* derived name */
{
  public:
    Object016abc58(const Name &name); /* FUN_005c6060 */
    virtual ~Object016abc58();

  private:
    u64 unknown15e0[0x2];            /* +0x15e0 */
    WeightedEntry0135de10 entry15f0; /* +0x15f0: 5 and 0.2 */
    u8 unknown1628[0x8];
    int unknown1630; /* +0x1630 */
    u8 unknown1634[0x1c];
    int unknown1650; /* +0x1650 */
    u8 unknown1654[0x5c];
    WeightedEntry0135de10 entry16b0; /* +0x16b0 */
    WeightedEntry0135de10 entry16e8; /* +0x16e8 */
    u64 unknown1720[0x4];            /* +0x1720 */
    int unknown1740;                 /* +0x1740 */
    Name name1744;                   /* +0x1744 */
    u8 unknown1748[0x8];
    u64 unknown1750[0x6]; /* +0x1750 */
    float unknown1780;    /* +0x1780: 3 */
    u8 unknown1784[0x4];
    /* +0x1788 to +0x17c0: eight counted references, released last first */
    Ref00503fb0<Object016b9108> reference1788; /* +0x1788 */
    Ref00503fb0<Object016b9108> reference1790; /* +0x1790 */
    Ref00503fb0<Object016b9108> reference1798; /* +0x1798 */
    Ref00503fb0<Object016b9108> reference17a0; /* +0x17a0 */
    Ref00503fb0<Object016b9108> reference17a8; /* +0x17a8 */
    Ref00503fb0<Object016b9108> reference17b0; /* +0x17b0 */
    Ref00503fb0<Object016b9108> reference17b8; /* +0x17b8 */
    Ref00503fb0<Object016b9108> reference17c0; /* +0x17c0 */
    u8 unknown17c8[0x8];
    u32 unknown17d0[0x25]; /* +0x17d0..+0x1863: zero */
    u8 unknown1864[0x4];
    Ref00503fb0<Object016b9108> reference1868; /* +0x1868 */
    Ref00503fb0<Object016b9108> reference1870; /* +0x1870 */
    Name name1878;                             /* +0x1878 */
    u32 unknown187c[0x6];                      /* +0x187c: zero */
    u8 unknown1894[0xc];
    u64 unknown18a0[0x2]; /* +0x18a0: zero */
    /* +0x18b0 to +0x18f8: four arrays whose elements have no destructor,
     * each with its lock word (the constructor stores each owner's index and
     * a free lock at +0x10 and +0x14 of it); the element types are not
     * traced */
    Array01343a80<u32> values18b0;
    Array01343a80<u32> values18c8;
    Array01343a80<u32> values18e0;
    Array01343a80<u32> values18f8;
};

#endif
