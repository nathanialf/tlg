/* src/include/tlg_game_object013544e0.h: the holder of three arrays that
 * FUN_013544e0 empties and FUN_013cdc40 fills (game region;
 * docs/TARGETS.md), moved from leaf_013544e0.cpp. Every name here is
 * derived. */
#ifndef TLG_GAME_OBJECT013544E0_H
#define TLG_GAME_OBJECT013544E0_H

#include "tlg_types.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_node.h"
#include "tlg_game_object00c20c00.h"
#include "tlg_game_object016b9108.h"
#include "tlg_math.h"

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

/* derived names: a holder of three arrays emptied, FUN_01343a80's sibling
 * over a holder with a 16-byte aligned vector at +0x40: FUN_01354250 first,
 * then each array's count cleared (the counted references of the second
 * dropped, its block kept), each array's state put back to 0, the vector
 * zeroed (`vmovaps`) and the pointer at +0x50 cleared. The element class
 * of the third array is not traced. What a frame draws: FUN_013cdc40 hands
 * it to FUN_00c20a30, which counts it at +0x8 (0xc20b2d). */
struct Object013544e0 : Counted00c23800 {                 /* derived name */
    Array01343a80<Segment013cdc40> segments;              /* +0x10 */
    Array01343a80<Ref00503fb0<Object016b9108>> unknown28; /* +0x28 */
    Float4A unknown40;                                    /* +0x40 */
    void *unknown50;                                      /* +0x50 */
    Array01343a80<int> unknown58;                         /* +0x58 */
};

void FUN_013544e0(Object013544e0 *self); /* derived name */

#endif
