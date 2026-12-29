/* src/include/tlg_game_rayhit013455b0.h: whether a segment's query hit something that counts (game
 * region; docs/TARGETS.md). */
#ifndef TLG_GAME_RAYHIT013455B0_H
#define TLG_GAME_RAYHIT013455B0_H

#include "tlg_game_part0134af20.h"

/* derived name: whether a segment's query hit something that counts: a fraction within [0, 1] and
 * an object with its int at +0x30 set (0x72227c to 0x7222a6), as leaf_002e9a20.cpp asks it */
static inline bool isHit(const Member013455b0 &segment)
{
    const float fraction = segment.record20.unknown10;
    if (fraction < 0.0f || fraction > 1.0f)
        return false;
    const Holder0134af20 *holder =
        static_cast<const Holder0134af20 *>(segment.record20.unknown78.get());
    return holder && holder->unknown30 != 0;
}

#endif
