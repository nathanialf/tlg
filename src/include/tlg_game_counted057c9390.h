/* src/include/tlg_game_counted057c9390.h: the counted references appended
 * to the object at +0xc8 of the game's record (the pointer at 0x57c9390),
 * an SmallAnimalNaviPointManager (game region; docs/TARGETS.md). Every name here is
 * derived. */
#ifndef TLG_GAME_COUNTED057C9390_H
#define TLG_GAME_COUNTED057C9390_H

#include "tlg_types.h"
#include "tlg_game_array.h"
#include "tlg_game_creation.h"
#include "tlg_game_node.h"
#include "tlg_game_smallanimalnavipointmanager.h"
#include "tlg_game_object016b9108.h"

/* the reference appended under the lock (leaf_005082d0.cpp) */
void FUN_005082d0(SmallAnimalNaviPointManager *holder,
                  const Ref00503fb0<Counted00c14bc0> &value); /* derived name */

#endif
