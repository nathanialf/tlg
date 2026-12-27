/* src/include/tlg_game_hits013685a0.h: a set of hits (game region; docs/TARGETS.md), read by FUN_013685a0
 * and by FUN_01035ba0. */
#ifndef TLG_GAME_HITS013685A0_H
#define TLG_GAME_HITS013685A0_H

#include "tlg_game_array01343a80.h"
#include "tlg_game_counted00760920.h"
#include "tlg_game_node.h"
#include "tlg_game_object00c20c00.h"
#include "tlg_game_object016b9108.h"
#include "tlg_math.h"

/* derived names: one hit, 0x80 bytes: two vectors (the first's w the
 * distance along the ray), three ints, the object's and the ray's indices
 * and an int at +0x70 */
struct Entry013685a0 { /* derived name */
    Float4A unknown0;  /* +0x0 */
    Float4A unknown10; /* +0x10 */
    u8 unknown20[0x40];
    float unknown60; /* +0x60: goes where a query's first weight goes (Pair013685a0) */
    float unknown64; /* +0x64 */
    int object;      /* +0x68 */
    int ray;         /* +0x6c */
    int unknown70;   /* +0x70 */
    u8 unknown74[0xc];
};

/* derived names: an entry of the first array (32 bytes, FUN_013cdc40): a
 * point, the way from it to a second point, and that point's w (copied
 * whole, 0x13cdd6d: the w of the end a query starts with, 1 from the pool,
 * 0x2d9f94) */
struct Segment013cdc40 { /* derived name */
    Float4A start;       /* +0x0 */
    float dx;            /* +0x10 */
    float dy;            /* +0x14 */
    float dz;            /* +0x18 */
    float w;             /* +0x1c */
};

/* derived names: a set of hits: the segments asked for, the objects they were asked of and the hits.
 * FUN_013544e0 empties it, FUN_013cdc40 and the character's step fill its segments and its objects
 * and hand it to the view, which counts it at +0x8 (FUN_00c20a30 at 0xc20b2d) */
struct Hits013685a0 : Counted00c23800 {  /* derived name */
    Array01343a80<Segment013cdc40> rays; /* +0x10 */
    RefArray0134f620<Counted00760920>
        objects;       /* +0x28: the class FUN_0075de10 appends (0x760920) */
    Float4A unknown40; /* +0x40 */
    /* +0x50: what FUN_00b95110 asks of a hit's object with the lower half of the hit's word (0xb952fe,
     * 0xb95301; the answer an int, 0xb95305); FUN_00726050 is one (0x71fe84) */
    int (*unknown50)(Counted00760920 *object, unsigned index);
    Array01343a80<Entry013685a0> entries; /* +0x58 */
};

#endif
