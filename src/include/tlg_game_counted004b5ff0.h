/* src/include/tlg_game_counted004b5ff0.h: the class of the objects the
 * append FUN_004b5ff0 takes references to, and the holder of the array
 * (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_COUNTED004B5FF0_H
#define TLG_GAME_COUNTED004B5FF0_H

#include "tlg_game_array.h"
#include "tlg_game_gameobjectext.h"
#include "tlg_game_node.h"
#include "tlg_game_object016aa220.h"
#include "tlg_game_object05945a38.h"

/* derived name: the type of the object FUN_004b5760 makes
 * (`mov rsi, [0x57d7ea8]` before FUN_00cbc5a0) */
extern Type00503fb0 *D_57d7ea8;

/* The array of references to a holder's targets' infos has its append as a
 * function of its own in the executable, FUN_004b5ff0 (leaf_004b5ff0.cpp),
 * called from 2 sites in FUN_004b5760, which makes each one of the type at
 * 0x57d7ea8 under the empty name (mode 1). */
typedef Array05943280<Ref00503fb0<SoldierTargetInfo>> Array004b5ff0; /* derived name */

/* derived names: the object that holds the array at +0x28 and one of its
 * objects at +0x50 (FUN_004b5960 moves that one's place by 1000 on both
 * axes); the rest of it is not traced */
struct Holder004b5760 { /* derived name */
    u8 unknown0[0x28];
    Array004b5ff0 objects28; /* +0x28 */
    u8 unknown40[0x10];
    Ref00503fb0<SoldierTargetInfo> current50; /* +0x50 */
};

/* derived names: what FUN_004b5960 makes of one of the holder's objects
 * (24 bytes: the two names, five flags, the place), read back by the
 * script function FUN_0046e0f0 */
struct Entry0046e0f0 {     /* derived name */
    Name name0;            /* +0x0: the name of the source's object at +0x28 */
    Name name4;            /* +0x4: the second name of the source's component */
    bool made8;            /* +0x8: always set */
    bool flag9;            /* +0x9 */
    bool flaga;            /* +0xa */
    bool flagb;            /* +0xb */
    bool flagc;            /* +0xc */
    Point004b5960 place10; /* +0x10: the object's place */
};

/* the holder's objects whose source answers its slot 5 and that are shown,
 * as entries (leaf_004b5960.cpp) */
void FUN_004b5960(Holder004b5760 *holder, Array05943280<Entry0046e0f0> *entries); /* derived name */

#endif
