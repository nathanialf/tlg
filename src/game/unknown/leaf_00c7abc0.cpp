/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_nametable.h"

/* derived names: an entry of a table of 128 buckets FUN_00c74fd0 and
 * FUN_00c781c0 fill, 0x18 bytes: the hash (the name's index) at +0x0, the
 * name at +0x4, a pointer at +0x8 (`mov [rax+8], rcx`), the next entry at
 * +0x10. What the pointer holds is not traced. */
struct Entry00c7abc0 {   /* derived name */
    u32 hash;            /* +0x0 */
    Name name;           /* +0x4 */
    void *value;         /* +0x8 */
    Entry00c7abc0 *next; /* +0x10 */
};

/* FUN_00c7abc0 */
template void NameTable<Entry00c7abc0, 128>::set<void *>(const Name &name, unsigned hash,
                                                         void *value);
