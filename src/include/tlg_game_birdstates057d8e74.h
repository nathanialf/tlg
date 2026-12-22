/* src/include/tlg_game_birdstates057d8e74.h: the bird's animation states
 * (game region; docs/TARGETS.md) as its slots test them. func_004dc9e0.cpp
 * makes the names; each is named here by what its text says. */
#ifndef TLG_GAME_BIRDSTATES057D8E74_H
#define TLG_GAME_BIRDSTATES057D8E74_H

#include "tlg_game_name.h"

extern Name D_57d8e74; /* BRD_stand */
extern Name D_57d8e78; /* BRD_stand_L */
extern Name D_57d8e7c; /* BRD_stand_R */
extern Name D_57d8e80; /* BRD_stand_eat */
extern Name D_57d8e84; /* BRD_stand_hoverring */
extern Name D_57d8e88; /* BRD_move */
extern Name D_57d8e8c; /* BRD_move_L */
extern Name D_57d8e90; /* BRD_move_R */

/* whether the state is one of the five the bird stands in, and one of the
 * three it walks in: the slots ask both in turn (0x4d1c0a, 0x4d2051,
 * 0x4d22b9, and 0x4da71d over the name at +0x11c), the first five compares
 * with the global on the left of each (`cmp [D], eax`), the last three with
 * the state (`cmp eax, [D]`) */
inline bool isStandState(const Name &state) /* derived name */
{
    return D_57d8e74 == state || D_57d8e78 == state || D_57d8e7c == state || D_57d8e80 == state ||
           D_57d8e84 == state;
}

inline bool isMoveState(const Name &state) /* derived name */
{
    return state == D_57d8e88 || state == D_57d8e8c || state == D_57d8e90;
}

#endif
