/* src/include/tlg_game_table01343090.h: the table of pointers under strings
 * (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_TABLE01343090_H
#define TLG_GAME_TABLE01343090_H

#include "tlg_game_table00205f60.h"

/* derived names: the locked table of 128 buckets with a pointer kept under
 * each string: a debug geometry's traces (+0x108 of Object016a76f8: found
 * by FUN_01343380 at 0x63a972, added by FUN_00205f60 at 0x6373b8, emptied by
 * FUN_01343090), the hooks of a phase, a mesh's pieces and more. One type:
 * the base folds no identical functions and has one clear, one add, one
 * find and one remove (FUN_00206580) for them all */
typedef Table00205f60<void *, 128> Table01343090;

static_assert(sizeof(Table01343090) == 0x420, "Table01343090 size");

#endif
