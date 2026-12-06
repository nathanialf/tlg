/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_name.h"
#include "tlg_game_node.h"

/* derived names: a menu item as an entry holds it: counted, its name at
 * +0x28 and its position at +0x38 */
struct Vec2 { /* derived name: an entry's position */
    float x, y;
};

struct Item0087aab0 : Object016b9108 /* derived name */
{
    u8 unknown24[0x4];
    Name name28; /* +0x28 */
    u8 unknown2c[0xc];
    Vec2 position38; /* +0x38 */
};

/* derived names: the menu's items, a scene node's component array as
 * seen from here (+0x58, its count at +0x60), read at a signed index */
struct Items0087aab0 /* derived name */
{
    u8 unknown0[0x58];
    Item0087aab0 **items; /* +0x58 */
    unsigned count;       /* +0x60 */

    Item0087aab0 *at(int index) const /* derived name */
    {
        return items[index];
    }
};

/* derived names: the game record at 0x57c9390, its member at +0xd0 and
 * that one's menu items at +0x238 */
struct Member057c9390_d0 /* derived name */
{
    u8 unknown0[0x238];
    Items0087aab0 *items238; /* +0x238 */
};

struct Record0087aab0 /* derived name */
{
    u8 unknown0[0xd0];
    Member057c9390_d0 *unknownd0; /* +0xd0 */
};

extern Record0087aab0 *D_57c9390;

/* derived name: a menu entry as func_0088b4e0.cpp's, its item held by a
 * counted reference at +0x8 */
struct Entry008ab9e0 /* derived name */
{
    u8 unknown0[0x8];
    Ref00503fb0<Item0087aab0> item; /* +0x8 */
};

void FUN_0087a660(Entry008ab9e0 *entry, const Vec2 *position); /* derived name */

/* derived name: the entry's item looked up again by its name among the
 * menu's items (none when no item has it), then the entry placed at the
 * item's position */
void FUN_0087aab0(Entry008ab9e0 *entry) /* derived name */
{
    if (entry->item.get()->name28.index != 0) {
        Items0087aab0 *items = D_57c9390->unknownd0->items238;
        const Name name = entry->item.get()->name28;
        Item0087aab0 *found = 0;
        for (unsigned i = 0; i < items->count; ++i) {
            if (items->at(i)->name28 == name) {
                found = items->at(i);
                break;
            }
        }
        entry->item = Ref00503fb0<Item0087aab0>(found);
    }
    Vec2 position = entry->item.get()->position38;
    FUN_0087a660(entry, &position);
}
