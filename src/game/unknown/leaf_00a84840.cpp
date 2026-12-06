/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>
#include <stdlib.h>

#include "tlg_game_map0138e140.h"

/* derived names: the map's value for a name's index set: an existing node
 * takes the new value; else a node is taken from the free ones (a new block
 * of them made with malloc when there are none, its nodes chained in
 * order), given the index, the name and the value and put at the head of
 * its chain (FUN_0138e140) */
// NONMATCHING: 17/113, 380 bytes against 432 (2 compiles): the base takes the key's chain index into rbx
// and the key into r13 (0xa84851) and keeps the new block's arm apart to its end (the perBlock - 1 count
// in r8 for the last node, `lea rcx, [r8+r8*2]`, 0xa84924; the saved registers spilled around the
// malloc); the node's pop and construction in each arm is the base's (0xa84894, 0xa84959)
void FUN_00a84840(Map0138e140 *map, const Name *name, unsigned key, int index)
{
    MapNode0138e140 *&chain = map->chains[key & 0xff];
    for (MapNode0138e140 *found = chain; found; found = found->next)
        if (found->key == key) {
            found->index = index;
            return;
        }
    MapNode0138e140 *node = map->free;
    if (node) {
        map->free = node->next;
    } else {
        const unsigned perBlock = map->perBlock;
        const unsigned size = map->nodeSize;
        MapBlock0138e140 *block = static_cast<MapBlock0138e140 *>(
            malloc(perBlock * size + sizeof(MapNode0138e140 *) * 2));
        block->older = map->blocks;
        map->blocks = block;
        block->first = block->nodes;
        if (perBlock) {
            char *bytes = reinterpret_cast<char *>(block->nodes);
            unsigned offset = 0;
            for (unsigned i = 1; i < perBlock; ++i) {
                reinterpret_cast<MapNode0138e140 *>(bytes + offset)->next =
                    reinterpret_cast<MapNode0138e140 *>(bytes + offset + size);
                offset += size;
            }
            block->nodes[perBlock - 1].next = 0;
        }
        node = block->nodes;
        map->free = node->next;
    }
    new (node) MapNode0138e140;
    node->key = key;
    node->name = *name;
    node->index = index;
    node->next = chain;
    chain = node;
    ++map->count;
}
