/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"

#include "tlg_game_name.h"
#include "tlg_game_nametable.h"

/* derived names: an entry of a table of 512 buckets (NameTable's layout:
 * the buckets at +0x0, the blocks at +0x1000, the free list at +0x1008, 512
 * and the entry's size at +0x1010 and +0x1014, the count at +0x1018), 24
 * bytes (the last of a new block is reached as an element of that size,
 * `lea rcx, [rcx+rcx*2]` at 0xeab1d4): its hash, its name, its value, and
 * the next entry of its bucket or of the free list */
struct Entry00eab120 /* derived name */
{
    unsigned hash;       /* +0x0 */
    Name name;           /* +0x4 */
    void *value;         /* +0x8 */
    Entry00eab120 *next; /* +0x10 */
};

/* derived names: a new entry of the given name and hash (NameTable::add:
 * taken from the free list, a block made when it is empty, and put at the
 * head of its bucket), its value stored last (`mov [r12+8], rbx` after the
 * count is raised, 0xeab281) */
void FUN_00eab120(NameTable<Entry00eab120, 512> *table, const Name &name, unsigned hash,
                  void *value) /* derived name */
{
    table->add(name, hash)->value = value;
}
