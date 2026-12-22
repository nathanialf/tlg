/* src/include/tlg_game_object016ab930.h: the class whose vtable is at
 * 0x16ab930 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016AB930_H
#define TLG_GAME_OBJECT016AB930_H

#include <stddef.h>

#include "tlg_game_array01343a80.h"
#include "tlg_game_name.h"
#include "tlg_game_names0135c310.h"
#include "tlg_game_entry0134b7a0.h"
#include "tlg_game_nametable.h"
#include "tlg_game_object016b9108.h"
#include "tlg_math.h"

/* derived names: an element of the array at +0x40, beside the record of
 * names of the same index at +0x28 (0x90 bytes, 16-aligned: the array's
 * growth passes 0x10). FUN_005a7710 makes one with 1, 1, 0, 0 at +0x0 and
 * -1.0f at +0x14; FUN_0052a540 skips one whose int at +0xc is 0 and
 * otherwise multiplies by the rotation at +0x50 (FUN_013439c0); FUN_0039de50
 * reads the ninth's int at +0xc, its float at +0x14 and its vectors at +0x20
 * and +0x30. FUN_005a7710's copy of a new one stores +0x18 as one 4-byte run
 * of its own (two fields) and +0x70 as a 32-byte run, and drops +0x10 and
 * the vectors (each copied lane by lane). */
struct Entry016ab930 { /* derived name */

    Entry016ab930() : unknown0(1), unknown4(1), unknown8(0), unknownc(0), unknown14(-1.0f) {}

    int unknown0;       /* +0x0 */
    int unknown4;       /* +0x4 */
    int unknown8;       /* +0x8 */
    int unknownc;       /* +0xc */
    int unknown10;      /* +0x10 */
    float unknown14;    /* +0x14 */
    u16 unknown18;      /* +0x18 */
    u16 unknown1a;      /* +0x1a */
    Float4A vector20;   /* +0x20: FUN_0039de50 reads the ninth's, with +0x30 */
    Float4A vector30;   /* +0x30 */
    Float4A vector40;   /* +0x40 */
    Float4A rotation50; /* +0x50 */
    Float4A vector60;   /* +0x60 */
    u8 unknown70[0x20];
};

static_assert(sizeof(Entry016ab930) == 0x90 && offsetof(Entry016ab930, vector20) == 0x20 &&
                  offsetof(Entry016ab930, rotation50) == 0x50 &&
                  offsetof(Entry016ab930, unknown70) == 0x70,
              "Entry016ab930");

/* derived names: the class whose vtable is at 0x16ab930
 * (config/vtables.derived.base.txt, stored by its factory's constructor
 * FUN_005a6e70, 0x1108 bytes: leaf_005a7130.cpp), a root class
 * (tlg_game_object016b9108.h). FUN_005a79c0 empties its first two arrays.
 * Its complete destructor FUN_005a74c0 is its members' destructors, last
 * first (the body is empty): the table at +0xe8 (emptied when it holds
 * entries, then its blocks freed), the arrays at +0x90, +0x78, +0x60 and
 * +0x40 (elements with no destructor), the records at +0x28 (each destroyed,
 * FUN_0135c310), then the root's destructor (the names dropped).
 * FUN_005a76f0, slot 1, is the deleting one. The destructor is the class's
 * key function (leaf_005a74c0.cpp). The element types of the arrays at
 * +0x60 to +0x90 and the bytes between are not traced. */
class Object016ab930 : public Object016b9108 /* derived name */
{
  public:
    /* inlined in the creator FUN_005a6e70 (0x5a6f7d to 0x5a70e6): the
     * arrays, the 32 bytes at +0xb0 zeroed, -1.0 at +0xd0, the two words at
     * +0xd8 and the table cleared by one memset (0x1020 bytes from +0xd8),
     * the table's pool, then the int at +0xa8 last */
    Object016ab930(const Name &name)
        : Object016b9108(name), unknownb0(), unknownd0(-1.0f), unknownd8(), table()
    {
        unknowna8 = 0;
    }

    virtual ~Object016ab930();

    /* a record of the three names and seven empty ones appended at +0x28,
     * a new element at +0x40 (FUN_005a7710, from FUN_005269a0) */
    void add(Name first, Name second, Name third); /* derived name */

  private:
    u8 unknown24[0x4];
    Array01343a80<Names0135c310> names28;   /* +0x28 */
    Array01343a80<Entry016ab930> entries40; /* +0x40 */
    u8 unknown58[0x8];
    Array01343a80<u32> values60; /* +0x60 */
    Array01343a80<u32> values78; /* +0x78 */
    Array01343a80<u32> values90; /* +0x90 */
    int unknowna8;               /* +0xa8: zero, stored after the table */
    u8 unknownac[0x4];
    u32 unknownb0[8]; /* +0xb0: zero from the constructor */
    float unknownd0;  /* +0xd0: -1.0 from the constructor */
    u8 unknownd4[0x4];
    u64 unknownd8[2];                    /* +0xd8: zero from the constructor */
    NameTable<Entry0134b7a0, 512> table; /* +0xe8 */
};

#endif
