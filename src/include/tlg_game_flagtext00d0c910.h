/* src/include/tlg_game_flagtext00d0c910.h: the names of a set of flags as
 * one text (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_FLAGTEXT00D0C910_H
#define TLG_GAME_FLAGTEXT00D0C910_H

#include "tlg_game_property00e78f90.h"
#include "tlg_game_string01331840.h"

/* derived name: the names of the flags set, from bit 0, joined by '|' into
 * the text, as many characters as it holds (leaf_00d0c910.cpp) */
void FUN_00d0c910(const Enumeration00e78f90 *names, unsigned flags, String01331840 *text);

#endif
