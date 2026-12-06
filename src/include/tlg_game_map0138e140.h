/* src/include/tlg_game_map0138e140.h: a map from a name's index to an int,
 * its nodes taken from blocks of its own (game region; docs/TARGETS.md).
 * Every name here is derived. */
#ifndef TLG_GAME_MAP0138E140_H
#define TLG_GAME_MAP0138E140_H

#include "tlg_game_name.h"

/* derived names: a node of the map below: a name's index, the name, the
 * value (the index of the cache's object, FUN_0138e140) and the next node
 * of its chain at +0x10; 24 bytes (the last node of a new block is found
 * at 24 times its number, 0xa84924) */
struct MapNode0138e140 { /* derived name */

    MapNode0138e140() {}

    unsigned key; /* +0x0 */
    Name name;    /* +0x4 */
    int index;    /* +0x8 */
    u8 unknownc[0x4];
    MapNode0138e140 *next; /* +0x10 */
};

/* derived names: a block of nodes: its first node, the block made before
 * it, then the nodes */
struct MapBlock0138e140 {     /* derived name */
    MapNode0138e140 *first;   /* +0x0 */
    MapBlock0138e140 *older;  /* +0x8 */
    MapNode0138e140 nodes[1]; /* +0x10: `perBlock` of them */
};

/* derived names: the map: 256 chains, chosen by the low byte of a name's
 * index, the blocks the nodes come from, the free nodes chained at +0x10,
 * the nodes in a block and a node's size, and the count; FUN_00a84840 adds
 * a node */
struct Map0138e140 {                /* derived name */
    MapNode0138e140 *chains[0x100]; /* +0x0 */
    MapBlock0138e140 *blocks;       /* +0x800 */
    MapNode0138e140 *free;          /* +0x808 */
    unsigned perBlock;              /* +0x810 */
    unsigned nodeSize;              /* +0x814 */
    unsigned count;                 /* +0x818 */
};

void FUN_00a84840(Map0138e140 *map, const Name *name, unsigned key, int index); /* derived name */

#endif
