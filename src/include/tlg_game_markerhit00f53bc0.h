/* src/include/tlg_game_markerhit00f53bc0.h: a marker found in a clip and the search for it
 * (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_MARKERHIT00F53BC0_H
#define TLG_GAME_MARKERHIT00F53BC0_H

#include "tlg_game_array.h"
#include "tlg_game_bhvnode.h"
#include "tlg_game_entry00588100.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b7c98.h"

/* derived name: a marker and the clip it stands in: 16 bytes the callers empty in one store
 * (0xf375a2), both references exchanged in (0xf53d96, 0xf53e46) */
struct MarkerHit00f53bc0 {
    ~MarkerHit00f53bc0(); /* FUN_01367090 */

    AtomicRef0045c470<Object016b7c98> marker; /* +0x0 */
    AtomicRef0045c470<AnimationClip> clip;    /* +0x8 */
};

int FUN_00f53bc0(MarkerHit00f53bc0 &hit, const Array05943280<Entry00588100> &entries,
                 const Name &name);

#endif
