/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_cache0138e140.h"

/* NONMATCHING: 289 vs 655 bytes, 177 instructions in the base (d1119). The base holds the array's
 * removal in line (0xc1bf37 to 0xc1c09a); here it is a call of FUN_01351240.
 * FUN_00c1be50: the object looked for from the array's last on; nothing when the cache does not
 * hold it. Its name's node is taken out of its chain and given back to the free ones, then the
 * array's last object takes its place, its name set to the index in the map (FUN_00a84840) */
void Cache0138e140::FUN_00c1be50(Item0138e140 *item)
{
    for (int i = objects.size(); i > 0; --i) {
        const int index = i - 1;
        if (objects.at(index).get() != item)
            continue;
        const unsigned key = item->key.index;
        MapNode0138e140 *previous = 0;
        for (MapNode0138e140 *node = map.chains[key & 0xff]; node; node = node->next) {
            if (node->key == key) {
                if (previous)
                    previous->next = node->next;
                else
                    map.chains[key & 0xff] = node->next;
                node->~MapNode0138e140();
                node->next = map.free;
                map.free = node;
                --map.count;
                break;
            }
            previous = node;
        }
        if (objects.removeSwap(index)) {
            const Item0138e140 *moved = static_cast<const Item0138e140 *>(objects.at(index).get());
            FUN_00a84840(&map, &moved->key, moved->key.index, index);
        }
        return;
    }
}
