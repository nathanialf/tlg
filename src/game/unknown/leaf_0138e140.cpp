/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_cache0138e140.h"

/* FUN_0138e140: the cache's object for a name, made when the map has none,
 * with `heap` as the thread's heap meanwhile: an object of the type at
 * 0x5938160 made under the empty name (FUN_00cbc5a0, mode 0), given the name
 * and the cache, a reference to it appended to the array at +0x28
 * (FUN_0138e360) and its index put in the map under the name
 * (FUN_00a84840) */
Item0138e140 *Cache0138e140::get(Owner05943280 *heap, const Name &name)
{
    ThreadHeapScope05943280 scope(heap);
    const unsigned key = name.index;
    int index;
    MapNode0138e140 *node = map.chains[key & 0xff];
    for (; node; node = node->next)
        if (node->key == key)
            break;
    if (node) {
        index = node->index;
    } else {
        Item0138e140 *item =
            static_cast<Item0138e140 *>(FUN_00cbc5a0(D_5945a38, D_5938160, Name(), 0));
        item->key = name;
        item->cache = this;
        index = objects.add(Ref00503fb0<Object016b9108>(item));
        FUN_00a84840(&map, &name, key, index);
    }
    Item0138e140 *found = 0;
    if (index >= 0)
        found = static_cast<Item0138e140 *>(objects.at(index).get());
    return found;
}
