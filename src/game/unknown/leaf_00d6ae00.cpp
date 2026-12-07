/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b9108.h"

/* derived names: a counted object the holder below keeps in its arrays,
 * bit 7 of its byte at +0x87 set while it is one of the holder's */
struct Item00d6ae00 : Object016b9108 { /* derived name */
    u8 unknown24[0x63];
    u8 flags87; /* +0x87 */
};

/* derived names: the holder FUN_00d6ae00 is handed (called by FUN_00d6a9a0
 * and FUN_00d6c0a0): its items at +0x28 and the ones waiting to leave at
 * +0x40 */
struct Holder00d6ae00 { /* derived name */
    u8 unknown0[0x28];
    Array05943280<Ref00503fb0<Item00d6ae00>> items;   /* +0x28 */
    Array05943280<Ref00503fb0<Item00d6ae00>> leaving; /* +0x40 */
};

/* derived name: every item waiting to leave taken out of the items, its
 * bit 7 at +0x87 cleared, then the waiting ones dropped */
void FUN_00d6ae00(Holder00d6ae00 *holder)
{
    for (unsigned i = 0; i < holder->leaving.size(); ++i) {
        Item00d6ae00 *item = holder->leaving.at(i).get();
        int index = holder->items.indexOf(Ref00503fb0<Item00d6ae00>(item));
        if (index >= 0) {
            item->flags87 &= 0x7f;
            holder->items.removeAt(index);
        }
    }
    holder->leaving.removeAll();
}
