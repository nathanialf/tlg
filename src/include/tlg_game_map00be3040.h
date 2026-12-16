/* src/include/tlg_game_map00be3040.h: the records FUN_00be3040 makes for an
 * animation clip's data bind (Object016c7fb0, held at the clip's +0x60),
 * kept in a table of 512 buckets by the index of its name at +0x24 (game region; docs/TARGETS.md). Every name here is derived. The
 * table is AnimationExt's at +0x2a08 (FUN_004c0160 passes `add r13,
 * 0x2a08` to FUN_00be3040 and looks the record up there itself). */
#ifndef TLG_GAME_MAP00BE3040_H
#define TLG_GAME_MAP00BE3040_H

#include "tlg_types.h"
#include "tlg_game_array.h"
#include "tlg_game_name.h"
#include "tlg_game_nametable.h"
#include "tlg_game_object016c7fb0.h"

/* derived names: an array with a word of its own after it (stored 0 by the
 * constructor, in the array's tail) */
struct List00be3040 : Array05943280<void *> { /* derived name */

    List00be3040() : unknown14(0) {}

    unsigned unknown14; /* +0x14 */
};

/* derived names: the record made for a key: a word and two lists, 0x38
 * bytes */
struct Record00be3040 { /* derived name */

    Record00be3040() : unknown0(0) {}

    int unknown0;        /* +0x0 */
    List00be3040 list8;  /* +0x8 */
    List00be3040 list20; /* +0x20 */
};

/* derived names: an entry of the map: the key's name index as its hash,
 * the key's name held, the record and the next entry of the bucket */
struct Entry00be3040 {     /* derived name */
    u32 hash;              /* +0x0 */
    Name name;             /* +0x4 */
    Record00be3040 *value; /* +0x8 */
    Entry00be3040 *next;   /* +0x10 */
};

typedef NameTable<Entry00be3040, 512> Map00be3040; /* derived name */

/* derived name: a key's record made once (leaf_00be3040.cpp) */
void FUN_00be3040(Object016c7fb0 *key, Map00be3040 *map, void *argument);

#endif
