/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"

/* derived names: an open list of a search, a binary heap of node pointers
 * ordered by the float at +0x10 of each node, the least first. */
struct HeapNode009088a0 { /* derived name */
    u8 unknown0[0x10];
    float cost; /* +0x10 */
};

struct Heap009088a0 {         /* derived name */
    HeapNode009088a0 **nodes; /* +0x0 */
    u32 capacity;             /* +0x8 */
    int count;                /* +0xc */
};

/* derived name: the heap's top taken: the hole left at the root moved down to
 * a leaf along the lesser children, then `node` (the last node, the count
 * already decremented by the caller) put in it and moved up while its parent
 * costs more; called from 0x916742, 0x917f2e and 0x918ed3. */
/* The module dropped the index argument, always 0: the hole starts at the
 * root (round 805C). The heap is the search's open list (the nodes, the
 * capacity, the count), the cost a node's total. */
/* derived name: the hole moved up while its parent costs more than the node,
 * the parent computed before the test and again after each move */
static void siftUp(Heap009088a0 *heap, int hole, HeapNode009088a0 *node)
{
    int parent = (hole - 1) / 2;
    while (hole > 0 && heap->nodes[parent]->cost > node->cost) {
        heap->nodes[hole] = heap->nodes[parent];
        hole = parent;
        parent = (hole - 1) / 2;
    }
    heap->nodes[hole] = node;
}

void FUN_009088a0(Heap009088a0 *heap, HeapNode009088a0 *node)
{
    int hole = 0;
    int child = hole * 2 + 1;
    while (child < heap->count) {
        if (child + 1 < heap->count && heap->nodes[child]->cost > heap->nodes[child + 1]->cost)
            child++;
        heap->nodes[hole] = heap->nodes[child];
        hole = child;
        child = hole * 2 + 1;
    }
    siftUp(heap, hole, node);
}
