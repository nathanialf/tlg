/* src/include/tlg_game_hits013685a0.h: a set of hits (game region; docs/TARGETS.md), read by FUN_013685a0
 * and by FUN_01035ba0. */
#ifndef TLG_GAME_HITS013685A0_H
#define TLG_GAME_HITS013685A0_H

#include "tlg_game_array.h"
#include "tlg_game_object016b9108.h"
#include "tlg_math.h"

/* derived names: a ray of the hits: its origin and its direction, the hit's
 * point the origin plus the direction scaled by the hit's distance */
struct Ray013685a0 {  /* derived name */
    Float4 origin;    /* +0x0 */
    Float4 direction; /* +0x10 */
};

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

/* derived names: a set of hits: the rays at +0x10, the objects at +0x28 and
 * the hits at +0x58 (arrays of 0x18 bytes) */
struct Hits013685a0 { /* derived name */
    u8 unknown0[0x10];
    Array05943280<Ray013685a0> rays;         /* +0x10 */
    Array05943280<Object016b9108 *> objects; /* +0x28 */
    u8 unknown40[0x18];
    Array05943280<Entry013685a0> entries; /* +0x58 */
};

#endif
