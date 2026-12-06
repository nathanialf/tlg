/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>
#include <stdlib.h>

#include "tlg_game_name.h"

/* derived names throughout: a map of 256 buckets keyed by a number (its low
 * byte the bucket), each node holding a name and an entry, the nodes taken
 * from a pool of malloc'd blocks chained through their next pointers. */
struct Entry013c9740 {
    u16 kind : 8;  /* +0x0 */
    u16 flag8 : 1; /* +0x1, bit 0 */
    u16 flag9 : 1; /* +0x1, bit 1 */
    u8 value2;     /* +0x2 */
    u8 value3;     /* +0x3 */
    u32 value4;    /* +0x4 */
    Name name;     /* +0x8 */

    /* field by field (the base writes each bit-field into the word in turn,
     * 0x13c978f to 0x13c97bf); the copy constructor is the compiler's */
    Entry013c9740 &operator=(const Entry013c9740 &other)
    {
        kind = other.kind;
        flag8 = other.flag8;
        flag9 = other.flag9;
        value2 = other.value2;
        value3 = other.value3;
        value4 = other.value4;
        name = other.name;
        return *this;
    }
};

struct Node013c9740 {
    u32 key;             /* +0x0 */
    Name name;           /* +0x4 */
    Entry013c9740 entry; /* +0x8 */
    Node013c9740 *next;  /* +0x18 */
};

struct Block013c9740 {
    u8 *data;            /* +0x0, the nodes, after this header */
    Block013c9740 *next; /* +0x8 */
};

template <class T> struct Pool013c9740 {
    Block013c9740 *blocks; /* +0x0 */
    T *free;               /* +0x8 */
    u32 perBlock;          /* +0x10 */
    u32 size;              /* +0x14 */

    T *allocate()
    {
        if (!free) {
            const u32 count = perBlock;
            const u32 stride = size;
            Block013c9740 *block =
                static_cast<Block013c9740 *>(malloc(stride * count + sizeof(Block013c9740)));
            u8 *data = reinterpret_cast<u8 *>(block + 1);
            block->next = blocks;
            blocks = block;
            block->data = data;
            if (count) {
                u32 i = 0;
                for (; i < count - 1; ++i)
                    reinterpret_cast<T *>(data + i * stride)->next =
                        reinterpret_cast<T *>(data + (i + 1) * stride);
                reinterpret_cast<T *>(data)[i].next = 0;
            }
            free = reinterpret_cast<T *>(data);
        }
        T *object = free;
        free = object->next;
        return new (object) T;
    }
};

struct Map013c9740 {
    Node013c9740 *buckets[256];       /* +0x0 */
    Pool013c9740<Node013c9740> nodes; /* +0x800 */
    u32 count;                        /* +0x818 */
};

// NONMATCHING: 70/160 at 623 bytes against 619 after 4 compiles: the pool's chaining loop counts
// down in 32 bits (the base's counter is 64-bit, `dec rbx`), the three argument spills are put back
// on each path out of the refill (the base's once at the join), the multiply's operands and the
// bucket index (r8 for rdi) are the register allocator's other choice.
/* the entry of a key set, a node made for a new key; 1 when set, 0 when no
 * node can be had */
int FUN_013c9740(Map013c9740 *map, const Name &name, u32 key, const Entry013c9740 &entry)
{
    const u8 bucket = key;
    for (Node013c9740 *node = map->buckets[bucket]; node; node = node->next) {
        if (node->key == key) {
            node->entry = entry;
            return 1;
        }
    }
    Node013c9740 *node = map->nodes.allocate();
    if (!node)
        return 0;
    node->key = key;
    node->name = name;
    new (&node->entry) Entry013c9740(entry);
    node->next = map->buckets[bucket];
    map->buckets[bucket] = node;
    ++map->count;
    return 1;
}
