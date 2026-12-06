/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"

/* derived names: FUN_01395e80 (no direct caller) hands FUN_00b3e690 (not
 * written) every item of the block at +0x10 of the object at +0x30 that an
 * entry of the description at +0x20 names (the entry's list of indices
 * chosen by the description's selector at +0x10, `xor 1`, read from the
 * entry's start at +0x38), first with the level at +0x6c, then for each
 * level of the array at +0xd0 (0x58 bytes each), from the last
 * down to the first, with the block moved on by the description's stride
 * at +0xc each time. The level is passed by reference to a pointer to a
 * constant level, a temporary made at each call (one stack slot, stored
 * before each call); the moved block is tested for null (`add rbx, [rbp-0x58];
 * ... je`), the first one before anything is done. The classes are not traced. */
struct Item01395e80 { /* derived name */
    u8 unknown0[0x50];
};

struct Level01395e80 { /* derived name */
    u8 unknown0[0x58];
};

struct Entry01395e80 {                /* derived name */
    Array05943280<unsigned> lists[2]; /* +0x0 */
    u8 unknown30[0x8];
    unsigned start38; /* +0x38 */
    u8 unknown3c[0x4];
};

struct Description01395e80 { /* derived name */
    u8 unknown0[0xc];
    unsigned stride0c; /* +0xc: the items of one level */
    unsigned select10; /* +0x10 */
    u8 unknown14[0xc];
    Array05943280<Entry01395e80> entries; /* +0x20 */
};

struct Source01395e80 { /* derived name */
    u8 unknown0[0x10];
    Item01395e80 *items10; /* +0x10 */
};

struct Object01395e80 { /* derived name */
    void visitLevel(Item01395e80 *items, Level01395e80 *level);

    u8 unknown0[0x20];
    Description01395e80 *description20; /* +0x20 */
    u8 unknown28[0x8];
    Source01395e80 *source30; /* +0x30 */
    u8 unknown38[0x34];
    Level01395e80 level6c; /* +0x6c */
    u8 unknownc4[0xc];
    Array05943280<Level01395e80> levels; /* +0xd0 */
};

void FUN_00b3e690(Object01395e80 *self, Item01395e80 *item,
                  const Level01395e80 *const &level); /* derived name */

/* the items every entry names, with one level; nothing for no items */
inline void Object01395e80::visitLevel(Item01395e80 *items, Level01395e80 *level)
{
    if (!items)
        return;
    const unsigned count = description20->entries.size();
    for (unsigned i = 0; i < count; ++i) {
        Entry01395e80 &entry = description20->entries.at(i);
        Array05943280<unsigned> &list = entry.lists[description20->select10 ^ 1];
        const unsigned end = list.size();
        const unsigned *indices = &list[0];
        for (unsigned j = entry.start38; j < end; ++j)
            FUN_00b3e690(this, &items[indices[j]], level);
    }
}

void FUN_01395e80(Object01395e80 *self) /* derived name */
{
    Item01395e80 *items = self->source30->items10;
    if (!items)
        return;
    self->visitLevel(items, &self->level6c);
    const unsigned stride = self->description20->stride0c;
    for (unsigned k = self->levels.size(); k-- != 0;) {
        items += stride;
        self->visitLevel(items, &self->levels.at(k));
    }
}
