/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_block.h"
#include "tlg_game_node.h"
#include "tlg_game_node013aa2e0.h"
#include "tlg_game_object013d35e0.h"
#include "tlg_game_table00205f60.h"

/* the references' emptying is compiled once, in its own unit (leaf_0134f620.cpp) */
extern template void Array05943280<Ref00503fb0<Object016b9108>>::clear(unsigned);

/* the references' destructor likewise */
extern template Array05943280<Ref00503fb0<Object016b9108>>::~Array05943280();

/* the emptying of the table of numbers likewise (FUN_013a9fe0,
 * leaf_00206580.cpp) */
extern template void Table00205f60<u32, 4096>::clear();

/* derived names: a block and its size, given back and both cleared by its
 * release and its destructor (0xc6a697 to 0xc6a6dd: one 16-byte store) */
struct Block00c6a6f0 { /* derived name */

    ~Block00c6a6f0()
    {
        release();
    }

    void release()
    {
        releaseBlock(data);
        data = 0;
        size = 0;
    }

    void *data; /* +0x0 */
    u64 size;   /* +0x8 */
};

/* derived names: a link of the list an entry of the table holds at +0x10,
 * the next one at +0x8 */
struct Link00c6a6f0 { /* derived name */
    u8 unknown0[0x8];
    Link00c6a6f0 *next; /* +0x8 */
};

/* derived names: the object FUN_00c6a6f0 empties: a tree's root at +0x0,
 * a block at +0x8, a table of numbers under strings at +0x18, an array of references at +0x8048,
 * the table at +0x8078 whose entries hold lists, and three arrays */
struct Object00c6a6f0 {               /* derived name */
    Node013aa2e0 *root;               /* +0x0 */
    Block00c6a6f0 block;              /* +0x8 */
    Table00205f60<u32, 4096> numbers; /* +0x18 */
    void *unknown8038;                /* +0x8038 */
    u8 unknown8040[0x8];
    Array05943280<Ref00503fb0<Object016b9108>> references; /* +0x8048 */
    Array05943280<u32> unknown8060;                        /* +0x8060 */
    Table01343090 table;                                   /* +0x8078 */
    Array05943280<void *> unknown8498;                     /* +0x8498 */
    Array05943280<void *> unknown84b0;                     /* +0x84b0 */

    ~Object00c6a6f0();
};

/* derived name: everything the object holds emptied: the numbers, the block
 * given back, the tree deleted, the arrays emptied, and the lists of the
 * table's entries deleted before the table is emptied */
void FUN_00c6a6f0(Object00c6a6f0 *object)
{
    object->numbers.clear();
    object->block.release();
    delete object->root;
    object->root = 0;
    object->unknown8038 = 0;
    object->references.clear(0);
    object->unknown8060.clear();
    if (object->table.count) {
        for (unsigned long i = 0; i < 0x80; ++i) {
            for (Table01343090::Entry *entry = object->table.buckets[i]; entry;
                 entry = entry->next) {
                Link00c6a6f0 *link = static_cast<Link00c6a6f0 *>(entry->value);
                while (link) {
                    Link00c6a6f0 *next = link->next;
                    delete link;
                    link = next;
                }
            }
        }
        object->table.clear();
    }
    object->unknown8498.clear();
    object->unknown84b0.clear();
}

/* derived name: the destructor: everything emptied (FUN_00c6a6f0), then
 * the members destroyed, last first; the tree at +0x0 is not deleted
 * (called by FUN_00d44e50) */
Object00c6a6f0::~Object00c6a6f0()
{
    FUN_00c6a6f0(this);
}
