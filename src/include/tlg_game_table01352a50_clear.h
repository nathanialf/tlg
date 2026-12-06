/* src/include/tlg_game_table01352a50_clear.h: Table01352a50's clear()
 * (tlg_game_table01352a50.h), for the units that make its instances
 * (game region; docs/TARGETS.md). Every name here is derived. The body is
 * not in the class's header: the base calls the 1,024 buckets' instance
 * (0x135fae0) from three functions (0x6350f3, 0x640c69, a tail jump at
 * 0x6364d6), where a body the caller's unit sees is inlined (its cost is
 * under the threshold: GameCamera's destructor holds it whole). The
 * other instances: 0x1352a50 for 64 buckets, 0x13aca00 for 32. */
#ifndef TLG_GAME_TABLE01352A50_CLEAR_H
#define TLG_GAME_TABLE01352A50_CLEAR_H

#include "tlg_game_table01352a50.h"

template <size_t N> void Table01352a50<N>::clear()
{
    for (size_t i = 0; i < N; ++i) {
        TableEntry01352a50 *entry = buckets[i];
        while (entry) {
            TableEntry01352a50 *next = entry->next;
            release(entry);
            entry = next;
        }
        buckets[i] = 0;
    }
    count = 0;
}

#endif
