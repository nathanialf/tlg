/* src/include/tlg_game_holder0139d9f0.h: what FUN_0139d9f0 hands an
 * object back into (game region; docs/TARGETS.md). Every name here is
 * derived. */
#ifndef TLG_GAME_HOLDER0139D9F0_H
#define TLG_GAME_HOLDER0139D9F0_H

#include "tlg_game_object00d30550.h"
#include "tlg_game_object01388080.h"
#include "tlg_game_array01343a80.h"

/* derived names: what the holder's +0x130 points at; only its int at +0x44
 * is traced (CascadeSettings' creator FUN_00c1f3b0 copies it to +0x110 of
 * the new object: `mov rax, [rax+0x130]; mov eax, [rax+0x44]` at 0xc1f55e) */
struct Member0139d9f0_130 { /* derived name */
    u8 unknown0[0x44];
    int unknown44; /* +0x44 */
};

/* derived names: what the game holds at +0x48 (tlg_game_object01388080.h,
 * where the class is declared): the objects handed back, appended under the
 * array's own lock (FUN_0139d9f0: `lock cmpxchg [r15+0x154]`, the count at
 * +0x148, the block at +0x140); the rest is not traced */
struct Holder0139d9f0 { /* derived name */
    u8 unknown0[0x130];
    Member0139d9f0_130 *unknown130; /* +0x130 */
    u8 unknown138[0x8];
    Array01343a80<void *> released; /* +0x140 */
};

/* the object handed back: appended to the array under its lock */
void FUN_0139d9f0(Holder0139d9f0 *holder, void *object); /* derived name */

inline void Object016ba268::releaseObject()
{
    if (unknown38 && D_5938c40->unknown48)
        FUN_0139d9f0(D_5938c40->unknown48, unknown38);
    unknown38 = 0;
}

#endif
