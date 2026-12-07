/* src/include/tlg_game_propertytable0139e980.h: a table of properties and
 * the cursor FUN_0139e980 sets over it (game region; docs/TARGETS.md),
 * moved from leaf_00c11cf0.cpp for FUN_00bebb40 and the two objects that
 * hold one (leaf_00c03260.cpp, leaf_0058d410.cpp). Every name here is
 * derived. */
#ifndef TLG_GAME_PROPERTYTABLE0139E980_H
#define TLG_GAME_PROPERTYTABLE0139E980_H

#include <stddef.h>

#include "tlg_types.h"
#include "tlg_game_name.h"

/* derived names: the type of a property, 40 bytes: its kind (10 a name)
 * and its flags (0x10000: an array of 32) */
struct PropertyType0139e980 { /* derived name */
    int kind;                 /* +0x0 */
    u32 flags;                /* +0x4 */
    u8 unknown8[0x20];
};

/* derived names: a table of properties: their count at +0x4, the hash of
 * each at +0x8, their order at +0x10 (its first int -1 until FUN_0139e980
 * sorts the hashes into it), the key of each at +0x18, the type of each at +0x28, the offset of each from the
 * second on at +0x30 (the first is at offset 0), a byte of flags each at
 * +0x38 (bit 7: the array form is in use) and their data at +0x40 */
struct PropertyTable0139e980 { /* derived name */
    u32 unknown0;
    u32 count; /* +0x4 */
    /* +0x8: 8 bytes each, read into FUN_0139e980's sort (`mov rcx, [r15+8];
     * mov rcx, [rcx+r13*8]` at 0x139ea30), compared unsigned by its
     * comparator (`cmp rcx, [rsi]; ja` at 0x139eae8) */
    const u64 *hashes;
    /* +0x10: an int each, -1 first while unsorted (`mov rax, [r15+0x10];
     * cmp dword [rax], -1` at 0x139e9bb), written from the sort at
     * 0x139ea7f */
    int *order;
    Name *keys; /* +0x18 */
    u8 unknown20[0x8];
    const PropertyType0139e980 *types; /* +0x28 */
    const int *offsets;                /* +0x30 */
    const u8 *flags;                   /* +0x38 */
    u8 *data;                          /* +0x40 */

    /* the offset of a property's data: the first's is 0 */
    int offsetOf(unsigned index) const /* derived name */
    {
        int offset = 0;
        if (index)
            offset = offsets[index - 1];
        return offset;
    }
};

static_assert(offsetof(PropertyTable0139e980, hashes) == 0x8 &&
                  offsetof(PropertyTable0139e980, order) == 0x10,
              "PropertyTable0139e980::hashes, order");
static_assert(offsetof(PropertyTable0139e980, types) == 0x28, "PropertyTable0139e980::types");
static_assert(offsetof(PropertyTable0139e980, data) == 0x40, "PropertyTable0139e980::data");

/* derived names: a cursor over a property table: the index reached and the
 * table, set by FUN_0139e980 (which also sorts the table's keys once) */
struct PropertyCursor0139e980 {   /* derived name */
    unsigned index;               /* +0x0 */
    PropertyTable0139e980 *table; /* +0x8 */

    bool find(u32 key) /* derived name */
    {
        for (unsigned i = index; i < table->count; ++i) {
            if (table->keys[i].index == key) {
                index = i;
                return true;
            }
        }
        return false;
    }

    void set(u32 value) /* derived name */
    {
        int offset = 0;
        if (index)
            offset = table->offsets[index - 1];
        *reinterpret_cast<u32 *>(table->data + offset) = value;
    }
};

void FUN_0139e980(PropertyCursor0139e980 *cursor, PropertyTable0139e980 *table); /* derived name */

/* the names the table holds released before the table is (leaf_00bebb40.cpp) */
void FUN_00bebb40(PropertyTable0139e980 *table); /* derived name */

#endif
