/* src/include/tlg_game_item011b62f0.h: the points of a path profile and the
 * three functions that work on an array of them (game region;
 * docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_ITEM011B62F0_H
#define TLG_GAME_ITEM011B62F0_H

#include "tlg_math.h"
#include "tlg_types.h"

/* derived names: a point with its state before it (0x20 bytes): 0 with no
 * height, 1 with its own, 2 with a neighbour's (FUN_011b8890); made a zero
 * point, its state not set (0x11b63a3) */
struct Item011b62f0 { /* derived name */

    Item011b62f0() : point(0.0f, 0.0f, 0.0f, 0.0f) {}

    u8 state;      /* +0x0 */
    Float4A point; /* +0x10 */
};

/* derived name: the heights classified along their order (leaf_011b62f0.cpp) */
int FUN_011b86b0(Item011b62f0 *items, int last, float unknown); /* derived name */

/* derived name: the points of 21 with no height given a neighbour's
 * (leaf_011b8890.cpp) */
void FUN_011b8890(Item011b62f0 *items); /* derived name */

#endif
