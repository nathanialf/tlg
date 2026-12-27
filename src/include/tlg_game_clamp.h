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

/* derived name: a value kept between two bounds, by value: both choices are made without a branch
 * (FUN_00761f10: 0x761f75, 0x7626e8, 0x762776; Object00774560::advance in line in FUN_00719c40:
 * 0x71bf1a to 0x71bf27). Defined in func_00762e20.cpp (the
 * file is inferred) and brought in line at the link: FUN_00758e20 reads its step again behind it
 * (the product at 0x759201). */
float clampBetween(float value, float low, float high);

/* derived name: how far a value is from low to high, 0 to 1: the least of the value and high, less
 * low, scaled by 1 / (high - low), 0 below low (0x44744e, 0x4a557e, 0x100f214, 0x1457090; in
 * FUN_011e4080, FUN_01045f90, FUN_013f4950 and FUN_01485df0). The value is taken once, so that the
 * choice is one of values */
inline float partBetween(float value, float low, float high)
{
    return (clampTo(value, low, high) - low) / (high - low);
}

#endif
