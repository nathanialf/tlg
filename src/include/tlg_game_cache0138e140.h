/* src/include/tlg_game_cache0138e140.h: a cache of objects made by name
 * (game region; docs/TARGETS.md), moved out of leaf_0138e140.cpp. Every
 * name here is derived. */
#ifndef TLG_GAME_CACHE0138E140_H
#define TLG_GAME_CACHE0138E140_H

#include "tlg_game_block.h"
#include "tlg_game_object0134f620.h"
#include "tlg_game_object05945a38.h"

class Cache0138e140; /* derived name */

/* derived names: an object the cache makes: the root class's, then the
 * name it was made for at +0x28 and its cache at +0x30; not traced
 * further */
struct Item0138e140 : Object016b9108 { /* derived name */
    int state24;                       /* +0x24: 0 or 1, set by FUN_00bea1f0 (derived name) */
    Name key;                          /* +0x28 (derived name) */
    Cache0138e140 *cache;              /* +0x30 (derived name) */
};

/* derived name: the type of the objects the cache makes */
extern Type00503fb0 *D_5938160;

/* derived names: a node of the cache's map: a name's index, the index of
 * its object in the cache's array at +0x8 and the next node of its chain at
 * +0x10 */
struct MapNode0138e140 { /* derived name */
    unsigned key;        /* +0x0 */
    u8 unknown4[0x4];
    int index; /* +0x8 */
    u8 unknownc[0x4];
    MapNode0138e140 *next; /* +0x10 */
};

/* derived names: the map: 256 chains, chosen by the low byte of a name's
 * index; FUN_00a84840 adds a node */
struct Map0138e140 {                /* derived name */
    MapNode0138e140 *chains[0x100]; /* +0x0 */
};

void FUN_00a84840(Map0138e140 *map, const Name *name, unsigned key, int index); /* derived name */

/* derived names: the cache: its objects as counted references at +0x28 and
 * the map from a name to an object's index at +0x40 */
class Cache0138e140 /* derived name */
{
  public:
    Item0138e140 *get(Owner05943280 *heap, const Name &name); /* derived name: FUN_0138e140 */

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

  private:
    u8 unknown0[0x28];
    Object0134f620 objects; /* +0x28 (derived name) */
    Map0138e140 map;        /* +0x40 (derived name) */
};

#endif
