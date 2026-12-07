/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_table00ca41c0.h"

/* the node taken from the free list, a new block of bucketCount nodes of
 * entrySize bytes made first when it is empty (each linked to the one after
 * it, the last to none), then made a node of the id and the name, put at
 * the head of its bucket and counted; the object goes in by exchange */
// NONMATCHING: 1 compile (round 1249C), 10/145 single-unit, 509 bytes against 541 (aligned, most of
// it equal past registers). Left: the base tests the node for null AFTER the constructor's two
// stores (`test rbx, rbx; ...; mov dword [rbx+4], 0; mov qword [rbx+8], 0; je` at 0x9008d4, the
// return skipping the rest), stores the reference's 0 a second time after the name's assignment
// (0x900941) and counts the block's link loop down from n-1 in a 64-bit register (`dec r12`)
void Table00ca41c0::add(const Name &name, unsigned id,
                        const AtomicRef0045c470<Object016b9108> &value)
{
    if (!freeList) {
        unsigned n = bucketCount;
        unsigned size = entrySize;
        NameTableBlock *block = (NameTableBlock *)malloc(n * size + sizeof(NameTableBlock));
        Node00ca41c0 *first = (Node00ca41c0 *)(block + 1);
        block->next = blocks;
        blocks = block;
        block->first = first;
        if (n) {
            u8 *bytes = (u8 *)first;
            for (unsigned i = 0; i < n - 1; ++i)
                ((Node00ca41c0 *)(bytes + i * size))->next10 =
                    (Node00ca41c0 *)(bytes + (i + 1) * size);
            first[n - 1].next10 = 0;
        }
        freeList = first;
    }
    Node00ca41c0 *node = freeList;
    freeList = node->next10;
    node = new (node) Node00ca41c0;
    node->id0 = id;
    node->name = name;
    node->next10 = buckets[id & 31];
    buckets[id & 31] = node;
    ++count;
    node->value8 = value;
}
