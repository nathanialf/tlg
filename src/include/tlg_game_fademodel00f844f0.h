/* src/include/tlg_game_fademodel00f844f0.h: the model of the fading states of
 * boyA_hangEdge_Instance, as they see it (game region; docs/TARGETS.md).
 * Every name here is derived but the table's. */
#ifndef TLG_GAME_FADEMODEL00F844F0_H
#define TLG_GAME_FADEMODEL00F844F0_H

#include "tlg_types.h"
#include "tlg_math.h"
#include "tlg_game_fade013d2490.h"

class HomingHandTarget; /* tlg_game_object016b9108_inline.h */

/* derived names: an edge of the model, 0xe0 bytes: its position first (FUN_00f844f0
 * reads x, y and z and copies w), a counted reference to its target at +0x88, made
 * the first time it is asked for (FUN_00f7c7a0). The rest is not traced. */
struct Edge00f7c7a0 {    /* derived name */
    Float4Data position; /* +0x0 */
    u8 unknown10[0x78];
    AtomicRef0045c470<HomingHandTarget> target; /* +0x88 */
    int targetPlaced; /* +0x90: set when the hand has its target (0xf84948, 0xf84b04) */
    u8 unknown94[0x4c];
};

/* derived names: what the model holds at +0x270; the two fields' names are the
 * variable table's (func_005b2010.cpp: "hangEdge.influenceLf" 0x1740,
 * "hangEdge.influenceRt" 0x1778). The rest is not traced. */
struct FadeVariable00f844f0 { /* derived name */
    u8 unknown0[0x1740];
    float influenceLf; /* +0x1740 */
    u8 unknown1744[0x34];
    float influenceRt; /* +0x1778 */
};

/* derived names: the model of the fading states over Object016d3d88: with its
 * two edges it ends at 0x6b0, the registered size of boyA_hangEdge_Instance */
struct FadeModel00f844f0 : FadeModelBase013d4610 { /* derived name */
    u8 unknown1c0[0x20];
    /* +0x1e0 to +0x1f0: one word per fading state, each keeping its word's address
     * at its +0x50 (0xf74e52: +0x1e0, 0x13d6faa: +0x1e4, 0xf750d4: +0x1e8,
     * 0xf752c1: +0x1f0) */
    u32 unknown1e0;
    u32 unknown1e4;
    u32 unknown1e8;
    u8 unknown1ec[0x4];
    u32 unknown1f0;
    u8 unknown1f4[0x7c];
    const FadeVariable00f844f0 *variable; /* +0x270 */
    u8 unknown278[0x278];
    /* +0x4f0: the right hand's edge, then the left's (FUN_00f846e0 takes side 0
     * with influenceRt, side 1 with influenceLf) */
    Edge00f7c7a0 edges[2];
};

struct FadeOwner00f844f0 : FadeOwnerOf<FadeModel00f844f0> { /* derived name */
};

#endif
