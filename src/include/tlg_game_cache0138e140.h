/* src/include/tlg_game_cache0138e140.h: a cache of objects made by name
 * (game region; docs/TARGETS.md), moved out of leaf_0138e140.cpp. Every
 * name here is derived. */
#ifndef TLG_GAME_CACHE0138E140_H
#define TLG_GAME_CACHE0138E140_H

#include "tlg_game_block.h"
#include "tlg_game_map0138e140.h"
#include "tlg_game_object0134f620.h"
#include "tlg_game_object05945a38.h"

class Cache0138e140; /* derived name */

/* derived name: the type of the objects the cache makes for the steps */
extern Type00503fb0 *D_5938160;

/* derived names: an object the cache makes: the root class's, then the
 * name it was made for at +0x28 and its cache at +0x30; not traced
 * further */
struct Item0138e140 : Object016b9108 { /* derived name */

    /* the type the cache makes it as (`mov rsi, [0x5938160]` at 0x138e1dd) */
    static Type00503fb0 *type() /* derived name */
    {
        return D_5938160;
    }

    int state; /* +0x24: 0 idle, 1 running, 2 and 3 the two ends (FUN_00bea1f0, FUN_00a84650) (derived name) */
    Name key;             /* +0x28 (derived name) */
    Cache0138e140 *cache; /* +0x30 (derived name) */
};

/* derived names: the cache: its objects as counted references at +0x28 and
 * the map from a name to an object's index at +0x40 */
class Cache0138e140 /* derived name */
{
  public:
    /* the object of a name, made as the item class's type when the map
     * has none (FUN_0138e140 over Item0138e140; in line in FUN_00a85200
     * over Item00a85200) */
    template <class Item> Item *get(Owner05943280 *heap, const Name &name); /* derived name */

    /* derived name: the object of a name's index, null when the map has
     * none (FUN_00bea1f0, in line) */
    Item0138e140 *find(unsigned key)
    {
        MapNode0138e140 *node = map.chains[key & 0xff];
        for (; node; node = node->next)
            if (node->key == key)
                break;
        if (!node)
            return 0;
        const int index = node->index;
        if (index < 0)
            return 0;
        return static_cast<Item0138e140 *>(objects.at(index).get());
    }

    /* derived name: the object of a name's index that the map is known to
     * hold, with no test (FUN_00c193c0, after the child has run) */
    Item0138e140 *known(unsigned key)
    {
        MapNode0138e140 *node = map.chains[key & 0xff];
        while (node->key != key)
            node = node->next;
        return static_cast<Item0138e140 *>(objects.at(node->index).get());
    }

    /* derived name: an object taken out of the cache: its node out of the map, the last object of
     * the array put in its place and that one's index set in the map (FUN_00c1be50,
     * leaf_00c1be50.cpp) */
    void FUN_00c1be50(Item0138e140 *item);

  private:
    u8 unknown0[0x28];
    Object0134f620 objects; /* +0x28 (derived name) */
    Map0138e140 map;        /* +0x40 (derived name) */
};

/* the cache's object for a name, made when the map has none,
 * with `heap` as the thread's heap meanwhile: an object of the item
 * class's type made under the empty name (FUN_00cbc5a0, mode 0), given the name
 * and the cache, a reference to it appended to the array at +0x28
 * (FUN_0138e360) and its index put in the map under the name
 * (FUN_00a84840) */
template <class Item> Item *Cache0138e140::get(Owner05943280 *heap, const Name &name)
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
        Item *item = static_cast<Item *>(FUN_00cbc5a0(D_5945a38, Item::type(), Name(), 0));
        item->key = name;
        item->cache = this;
        index = objects.add(Ref00503fb0<Object016b9108>(item));
        FUN_00a84840(&map, &name, key, index);
    }
    Item *found = 0;
    if (index >= 0)
        found = static_cast<Item *>(objects.at(index).get());
    return found;
}

/* compiled once, in leaf_0138e140.cpp (FUN_0138e140) */
extern template Item0138e140 *Cache0138e140::get(Owner05943280 *heap, const Name &name);

#endif
