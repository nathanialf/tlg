/* src/include/tlg_game_markerhit00f53bc0.h: the search for a marker in a list of clips
 * (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_MARKERHIT00F53BC0_H
#define TLG_GAME_MARKERHIT00F53BC0_H

#include "tlg_game_array.h"
#include "tlg_game_bhvnode.h"
#include "tlg_game_entry00588100.h"
#include "tlg_game_name.h"
#include "tlg_game_object01367090.h"
#include "tlg_game_object016b7c98.h"

/* `hit`: the marker (an Object016b7c98) and the clip it stands in (an AnimationClip), both references
 * exchanged in (0xf53d96, 0xf53e46); the callers empty the pair in one store (0xf375a2) and end it
 * with FUN_01367090 (0xf37601) */
int FUN_00f53bc0(Object01367090 &hit, const Array05943280<Entry00588100> &entries,
                 const Name &name);

#endif
