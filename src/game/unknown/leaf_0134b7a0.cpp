/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_name.h"
#include "tlg_game_nametable.h"

/* derived names: what an entry of FUN_0134b7a0's table owns: 8 bytes not
 * traced and two arrays of values with no destructor, given back last
 * first; the element types are not traced */
struct Lists0134b7a0 { /* derived name */
    u8 unknown0[0x8];
    Array05943280<u32> values8;  /* +0x8 */
    Array05943280<u32> values20; /* +0x20 */
};

/* derived names: an entry of a table of 512 buckets (FUN_002fed80,
 * FUN_005a74c0, FUN_00be79b0 and FUN_00be81e0 empty one): the hash, the
 * name, the lists it deletes, the next. The lists are deleted before the
 * name is released. */
struct Entry0134b7a0 { /* derived name */

    ~Entry0134b7a0()
    {
        delete lists;
    }

    u32 hash;             /* +0x0 */
    Name name;            /* +0x4 */
    Lists0134b7a0 *lists; /* +0x8 */
    Entry0134b7a0 *next;  /* +0x10 */
};

/* FUN_0134b7a0: every entry emptied, each entry's lists deleted */
template void NameTable<Entry0134b7a0, 512>::clear();
