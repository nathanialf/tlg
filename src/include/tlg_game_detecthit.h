/* src/include/tlg_game_detecthit.h: what a sensor's detection hit (game
 * region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_DETECTHIT_H
#define TLG_GAME_DETECTHIT_H

#include "tlg_game_pair01364660.h"
#include "tlg_types.h"

/* derived name: what a detection hit: at +0x90 and +0x160 of Record01364830
 * (0x136125e to 0x136129c and 0x13612c8 to 0x13612fd in FUN_01360fd0) and
 * six more in Object016ac670 (0x6d2df2, 0x6d2e58, 0x6d2ebd, 0x6d3e0c): eight
 * floats, an int, an index, a pair and a float, stored alike at each */
struct DetectHit { /* derived name */

    DetectHit() : unknown0(), unknown20(0), index24(-1), pair60(-1, 0), unknown68(0.0f) {}

    float unknown0[8]; /* +0x0 */
    int unknown20;     /* +0x20 */
    int index24;       /* +0x24 */
    u8 unknown28[0x38];
    Pair01364660 pair60; /* +0x60 */
    float unknown68;     /* +0x68 */
};

#endif
