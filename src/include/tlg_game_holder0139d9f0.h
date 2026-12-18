/* src/include/tlg_game_holder0139d9f0.h: what FUN_0139d9f0 hands an
 * object back into (game region; docs/TARGETS.md). Every name here is
 * derived. */
#ifndef TLG_GAME_HOLDER0139D9F0_H
#define TLG_GAME_HOLDER0139D9F0_H

#include "tlg_game_array01343a80.h"

/* derived names: what the game holds at +0x48 (tlg_game_object01388080.h,
 * where the class is declared): the objects handed back, appended under the
 * array's own lock (FUN_0139d9f0: `lock cmpxchg [r15+0x154]`, the count at
 * +0x148, the block at +0x140); the rest is not traced */
struct Holder0139d9f0 { /* derived name */
    u8 unknown0[0x140];
    Array01343a80<void *> released; /* +0x140 */
};

/* the object handed back: appended to the array under its lock */
void FUN_0139d9f0(Holder0139d9f0 *holder, void *object); /* derived name */

#endif
