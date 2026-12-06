/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"

#include "tlg_game_name.h"
#include "tlg_libc.h"

#include <new>

/* derived names: an entry of the table, 24 bytes (the last of a new block
 * is reached as an element of that size, `lea rcx, [rcx+rcx*2]` at
 * 0xeab1d4): its key, its name, its value, and the next entry of its bucket
 * or of the free list */
struct Entry00eab120 /* derived name */
{
    unsigned key;        /* +0x0 */
    Name name;           /* +0x4 */
    void *value;         /* +0x8 */
    Entry00eab120 *next; /* +0x10 */
};

/* derived names: a block of entries malloc'd whole: its first entry, the
 * block made before it, then the entries */
struct Block00eab120 /* derived name */
{
    Entry00eab120 *first; /* +0x0 */
    Block00eab120 *next;  /* +0x8 */
};

/* derived names: a table of 512 buckets of entries by key, the entries
 * pooled: blocks of entriesPerBlock entries of entrySize bytes each, made
 * when the free list is empty */
struct Table00eab120 /* derived name */
{
    Entry00eab120 *buckets[512]; /* +0x0 */
    Block00eab120 *blocks;       /* +0x1000 */
    Entry00eab120 *free;         /* +0x1008 */
    unsigned entriesPerBlock;    /* +0x1010 */
    unsigned entrySize;          /* +0x1014 */
    unsigned count;              /* +0x1018 */
};

/* derived names: a new block of entries, linked one to the next: the
 * first is returned and the rest become the free list */
static Entry00eab120 *grow(Table00eab120 *table) /* derived name */
{
    unsigned entries = table->entriesPerBlock;
    unsigned size = table->entrySize;
    Block00eab120 *block =
        static_cast<Block00eab120 *>(malloc(entries * size + sizeof(Block00eab120)));
    char *first = reinterpret_cast<char *>(block + 1);
    block->next = table->blocks;
    table->blocks = block;
    block->first = reinterpret_cast<Entry00eab120 *>(first);
    if (entries != 0) {
        for (unsigned i = 0; i < entries - 1; ++i)
            reinterpret_cast<Entry00eab120 *>(first + i * size)->next =
                reinterpret_cast<Entry00eab120 *>(first + (i + 1) * size);
        reinterpret_cast<Entry00eab120 *>(first)[entries - 1].next = 0;
    }
    Entry00eab120 *entry = reinterpret_cast<Entry00eab120 *>(first);
    table->free = entry->next;
    return entry;
}

/* derived names: an entry of the given key, name and value taken from the
 * free list (a block made when it is empty) and put at the head of the
 * key's bucket */
// NONMATCHING: 330 bytes against 373, the arms' ends: the base clears the
// name in each arm (`mov [r12+4], 0` before the jump, `mov [rax+0x14], 0` in
// the block's arm) and carries the entry's link address as a value of its own
// (`lea r14, [r12+0x10]` and `add r14, 0x20`), the value in rbx from the
// entry; the unit clears the name once after the arms. The block's free list
// (read back undefined for an empty block, the load folded) matches.
void FUN_00eab120(Table00eab120 *table, const Name &name, unsigned key,
                  void *value) /* derived name */
{
    Entry00eab120 *entry = table->free;
    if (entry)
        table->free = entry->next;
    else
        entry = grow(table);
    new (&entry->name) Name();
    entry->key = key;
    entry->name = name;
    Entry00eab120 **bucket = &table->buckets[key & 511];
    entry->next = *bucket;
    *bucket = entry;
    ++table->count;
    entry->value = value;
}
