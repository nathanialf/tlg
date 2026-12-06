/* src/include/tlg_game_counted057c9390.h: the object at +0xc8 of the game's
 * record (the pointer at 0x57c9390) as the holders of counted references
 * see it (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_COUNTED057C9390_H
#define TLG_GAME_COUNTED057C9390_H

#include "tlg_types.h"
#include "tlg_game_array.h"
#include "tlg_game_creation.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b9108.h"

/* derived names: the lock at +0x130 (the creators' lock, `lock cmpxchg
 * dword [r15+0x130]` with the timer wait at 0x508301) guards the array of
 * counted references at +0x138 that FUN_005082d0 appends to; the rest is
 * not traced (tlg_game_object016c7d08.h's Manager057c9390 is the same
 * object: its mode at +0x184) */
struct Holder057c9390 { /* derived name */
    u8 unknown0[0x130];
    Lock059458a4 lock130;                                /* +0x130 */
    Array05943280<Ref00503fb0<Counted00c14bc0>> held138; /* +0x138 */
};

/* the reference appended to the array (leaf_00509d60.cpp) */
void FUN_00509d60(Array05943280<Ref00503fb0<Counted00c14bc0>> *array,
                  const Ref00503fb0<Counted00c14bc0> &value); /* derived name */

/* the reference appended under the lock (leaf_005082d0.cpp) */
void FUN_005082d0(Holder057c9390 *holder,
                  const Ref00503fb0<Counted00c14bc0> &value); /* derived name */

#endif
