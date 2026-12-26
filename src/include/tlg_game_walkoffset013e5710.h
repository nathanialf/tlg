/* src/include/tlg_game_walkoffset013e5710.h: the function that gives an instance its walk's offset,
 * from its sensor (Object013cd320's +0xc8) or, in a demo, from its proxy (+0xd0) (game region;
 * docs/TARGETS.md). */
#ifndef TLG_GAME_WALKOFFSET013E5710_H
#define TLG_GAME_WALKOFFSET013E5710_H

#include "tlg_game_object00c1b7f0.h"
#include "tlg_game_owner00f707b0.h"

/* derived name: leaf_013e5710.cpp */
void FUN_013e5710(Float4A &out, const Object013cd320 *instance);

#endif
