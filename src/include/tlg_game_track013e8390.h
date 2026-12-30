/* src/include/tlg_game_track013e8390.h: the fields slot 0 of the track
 * classes writes and slot 0 itself (game region; docs/TARGETS.md). Every
 * name here is derived. */
#ifndef TLG_GAME_TRACK013E8390_H
#define TLG_GAME_TRACK013E8390_H

#include "tlg_math.h"
#include "tlg_simd.h"
#include "tlg_types.h"

struct FadeModelBase013d4610; /* tlg_game_fade013d2490.h */
struct FadeControl013e7030;   /* tlg_game_fade013e7030.h */

/* derived names: the fields slot 0 of the track classes (the vtables at
 * 0x16d4xxx to 0x16d7xxx, tlg_game_fade013e7030.h) writes, as slot 1's
 * (leaf_013e84b0.cpp) */
struct Track013e8390 { /* derived name */
    void *vptr;
    FadeModelBase013d4610 *model; /* +0x8 */
    FadeControl013e7030 *control; /* +0x10 */
    int joint;                    /* +0x18 */
    Float4A position;             /* +0x20 */
    Quaternion rotation;          /* +0x30 */
};

/* derived name: slot 0 (leaf_013e8390.cpp); the overriders
 * (leaf_0148a5e0.cpp, leaf_0148c5d0.cpp, leaf_01406e10.cpp) call it first
 * with their own three arguments, the model and the control still in rsi
 * and rdx */
void FUN_013e8390(Track013e8390 *self, FadeModelBase013d4610 *model, FadeControl013e7030 *control);

#endif
