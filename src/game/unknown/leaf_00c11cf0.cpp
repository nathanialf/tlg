/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"

/* derived names: a table of properties: their count at +0x4, the key of
 * each at +0x18, the offset of each from the second on at +0x30 (the first
 * is at offset 0) and their data at +0x40 */
struct PropertyTable0139e980 { /* derived name */
    u32 unknown0;
    u32 count; /* +0x4 */
    u8 unknown8[0x10];
    const u32 *keys; /* +0x18 */
    u8 unknown20[0x10];
    const int *offsets; /* +0x30 */
    u8 unknown38[8];
    u8 *data; /* +0x40 */
};

/* derived names: a cursor over a property table: the index reached and the
 * table, set by FUN_0139e980 (which also sorts the table's keys once) */
struct PropertyCursor0139e980 {   /* derived name */
    unsigned index;               /* +0x0 */
    PropertyTable0139e980 *table; /* +0x8 */

    bool find(u32 key) /* derived name */
    {
        for (unsigned i = index; i < table->count; ++i) {
            if (table->keys[i] == key) {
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

/* derived names: two property keys (named slots read by FUN_00c11cf0) */
extern u32 D_594996c;
extern u32 D_5949970;

/* derived names: a map of 64-bit keys to values kept in one block: the
 * count at +0x8, the keys at +0x10, the offset of each value from the
 * second on at +0x18, the block at +0x28 */
struct ValueMap00c11cf0 { /* derived name */
    u8 unknown0[8];
    u32 count;          /* +0x8 */
    const u64 *keys;    /* +0x10 */
    const int *offsets; /* +0x18 */
    u8 unknown20[8];
    const u8 *base; /* +0x28 */

    const void *find(u64 key) const /* derived name */
    {
        for (unsigned i = 0; i < count; ++i) {
            if (keys[i] == key) {
                int offset = 0;
                if (i != 0 && i < count)
                    offset = offsets[i - 1];
                return base + offset;
            }
        }
        return 0;
    }
};

struct Object00c11cf0 { /* derived name */
    u8 unknown0[0x100];
    PropertyTable0139e980 *properties; /* +0x100 */
};

/* derived name: the two words a map holds for a key written into the
 * object's property table, at the slots named D_594996c and D_5949970 */
// NONMATCHING: 295 bytes against the base's 327 (round 1027E, 1 compile): two classes. (1) The map's
// `i != 0 && i < count` test on the found index is kept in the base (`cmp ecx, -1; je; lea eax, [rcx+1];
// cmp eax, r8d; jae`, LSR's IV i-1) and folded here (the loop's own `i < count` dominates the inlined find's
// found block before rotation): the base's found index likely leaves the loop through a phi first. (2) After
// each property store the base reloads only the table's count, not the cursor's index or table (this build
// reloads all three): the stored word's type aliases the count and not the index.
void FUN_00c11cf0(Object00c11cf0 *self, u64 key, const ValueMap00c11cf0 *map) /* derived name */
{
    const u32 *values = static_cast<const u32 *>(map->find(key));
    if (!values)
        return;
    PropertyCursor0139e980 cursor;
    FUN_0139e980(&cursor, self->properties);
    if (cursor.find(D_594996c))
        cursor.set(values[0]);
    if (cursor.find(D_5949970))
        cursor.set(values[1]);
}
