/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"

/* derived names: an object of the two lists below: bit 0 of +0x24 marks
 * it active, its mask at +0x590 and its kind at +0x598 (3 is any kind) */
struct Item0063dce0 { /* derived name */
    u8 unknown0[0x24];
    u8 flags; /* +0x24 */
    u8 unknown25[0x590 - 0x25];
    unsigned mask; /* +0x590 */
    u8 unknown594[4];
    int kind; /* +0x598 */
};

/* derived names: what the owner holds at +0x2188: a list at +0x28 */
struct Group0063dce0 { /* derived name */
    u8 unknown0[0x28];
    Array05943280<Item0063dce0 *> items; /* +0x28 */
};

/* derived names: the owner FUN_0064a1f0 and FUN_0064d060 search */
struct Owner0063dce0 { /* derived name */
    u8 unknown0[0x2188];
    Group0063dce0 *group;                /* +0x2188 */
    Array05943280<Item0063dce0 *> items; /* +0x2190 */
};

/* the active items of a kind (or of any kind) holding every bit of a mask
 * gathered into `found`, emptied first: the group's, then the owner's own;
 * nothing without a group */
static inline void gather(Array05943280<Item0063dce0 *> &found,
                          Array05943280<Item0063dce0 *> &items, int kind,
                          unsigned mask) /* derived name */
{
    for (unsigned i = 0; i < items.size(); ++i) {
        Item0063dce0 *item = items.at(i);
        if ((item->flags & 1) && (item->kind == 3 || item->kind == kind) &&
            (item->mask & mask) == mask)
            found.push(item);
    }
}

void FUN_0063dce0(Owner0063dce0 *owner, Array05943280<Item0063dce0 *> *found, int kind,
                  unsigned mask)
{
    found->removeAll();
    if (!owner->group)
        return;
    gather(*found, owner->group->items, kind, mask);
    gather(*found, owner->items, kind, mask);
}
