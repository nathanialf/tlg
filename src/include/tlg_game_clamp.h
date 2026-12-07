/* src/include/tlg_game_clamp.h: the game's clamp by reference (game region;
 * docs/TARGETS.md), used by tlg_game_speed.h's speeds and by FUN_00f53f00
 * (func_00f509e0.cpp). The name is derived. */
#ifndef TLG_GAME_CLAMP_H
#define TLG_GAME_CLAMP_H

/* derived name: a value kept between two bounds, by reference to one of
 * the three (each bound a temporary whose address the select takes; both
 * tests on the value: `v < 1` then `v >= 0`) */
template <class T> inline const T &clampTo(const T &value, const T &low, const T &high)
{
    return value < low ? low : value < high ? value : high;
}

#endif
