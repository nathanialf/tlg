/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_block.h"
#include "tlg_game_node.h"
#include "tlg_game_node013aa2e0.h"
#include "tlg_game_object013d35e0.h"

/* the references' emptying is compiled once, in its own unit (leaf_0134f620.cpp) */
extern template void Array05943280<Ref00503fb0<Object016b9108>>::clear(unsigned);

/* the references' destructor likewise */
extern template Array05943280<Ref00503fb0<Object016b9108>>::~Array05943280();

struct Part00c6a6f0;
void FUN_013a9fe0(Part00c6a6f0 *part); /* derived name; not traced */

/* derived names: a block of the chain at +0x8010 of the part below, the
 * next one at +0x18008 (0xc6a640) */
struct Chunk013a9fe0 { /* derived name */
    u8 unknown0[0x18008];
    Chunk013a9fe0 *next; /* +0x18008 */
};

/* derived names: the part at +0x18 of the object below, emptied by
 * FUN_013a9fe0 (not traced); its destructor empties it and gives its
 * chain of blocks back first to last, the head stored after each
 * (0xc6a628 to 0xc6a695) */
struct Part00c6a6f0 { /* derived name */

    ~Part00c6a6f0()
    {
        FUN_013a9fe0(this);
        while (chunks) {
            Chunk013a9fe0 *next = chunks->next;
            FUN_00ebf3f0(chunks);
            chunks = next;
        }
    }

    u8 unknown0[0x8010];
    Chunk013a9fe0 *chunks; /* +0x8010 */
    u8 unknown8018[0x8];
};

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
 * a block at +0x8, the part at +0x18, an array of references at +0x8048,
 * the table at +0x8078 whose entries hold lists, and three arrays */
struct Object00c6a6f0 {  /* derived name */
    Node013aa2e0 *root;  /* +0x0 */
    Block00c6a6f0 block; /* +0x8 */
    Part00c6a6f0 part;   /* +0x18 */
    void *unknown8038;   /* +0x8038 */
    u8 unknown8040[0x8];
    Array05943280<Ref00503fb0<Object016b9108>> references; /* +0x8048 */
    Array05943280<u32> unknown8060;                        /* +0x8060 */
    Table01343090 table;                                   /* +0x8078 */
    Array05943280<void *> unknown8498;                     /* +0x8498 */
    Array05943280<void *> unknown84b0;                     /* +0x84b0 */

    ~Object00c6a6f0();
};

/* derived name: everything the object holds emptied: the part, the block
 * given back, the tree deleted, the arrays emptied, and the lists of the
 * table's entries deleted before the table is emptied */
void FUN_00c6a6f0(Object00c6a6f0 *object)
{
    FUN_013a9fe0(&object->part);
    object->block.release();
    delete object->root;
    object->root = 0;
    object->unknown8038 = 0;
    object->references.clear(0);
    object->unknown8060.clear();
    if (object->table.count) {
        for (unsigned long i = 0; i < 0x80; ++i) {
            for (Entry01343090 *entry = object->table.buckets[i]; entry; entry = entry->next) {
                Link00c6a6f0 *link = static_cast<Link00c6a6f0 *>(entry->unknown10);
                while (link) {
                    Link00c6a6f0 *next = link->next;
                    delete link;
                    link = next;
                }
            }
        }
        object->table.FUN_01343090();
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
