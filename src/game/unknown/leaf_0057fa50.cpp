/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_nametable.h"

/* derived names: an entry of the table of 32 buckets FUN_0057f6b0 makes and
 * fills, 0x18 bytes: the hash (the name's index) at +0x0, the name at +0x4,
 * a 32-bit value at +0x8 (`mov [rax+8], ecx`), the next entry at +0x10 */
struct Entry0057fa50 { /* derived name */
    u32 hash;          /* +0x0 */
    Name name;         /* +0x4 */
    u32 value;         /* +0x8 */
    u8 unknownc[0x4];
    Entry0057fa50 *next; /* +0x10 */
};

/* FUN_0057fa50 */
template void NameTable<Entry0057fa50, 32>::set<u32>(const Name &name, unsigned hash, u32 value);
