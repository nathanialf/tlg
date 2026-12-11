/* src/include/tlg_game_segment002a4840.h: the nearest point of a segment
 * (game region; docs/TARGETS.md). */
#ifndef TLG_GAME_SEGMENT002A4840_H
#define TLG_GAME_SEGMENT002A4840_H

#include "tlg_math.h"

/* derived name: the point of the segment from `start` to `end` nearest to
 * `point`, written to `nearest`, and its distance from the point
 * (leaf_002a4840.cpp). The four vectors are 16-byte aligned: the function
 * copies an end to `nearest` with aligned moves (0x2a48fc, 0x2a4931,
 * 0x2a4935). */
float FUN_002a4840(const Float4A &point, const Float4A &start, const Float4A &end,
                   Float4A *nearest); /* derived name */

#endif
