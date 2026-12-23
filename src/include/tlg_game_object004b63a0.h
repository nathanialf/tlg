/* src/include/tlg_game_object004b63a0.h: slot 9 of SoldierTargetItem
 * (tlg_game_object016aa290.h, a registered name) and its check (game region;
 * docs/TARGETS.md). Every name here is derived. The soldier tests its target
 * for that class (its type 0x57d8258, which FUN_004b60b0 leaves for the
 * constructor) and asks the check (0xac7e40 to 0xac7e5f). */
#ifndef TLG_GAME_OBJECT004B63A0_H
#define TLG_GAME_OBJECT004B63A0_H

#include "tlg_types.h"
#include "tlg_game_simplesoldierai2ext.h"
#include "tlg_game_object016aa290.h"
#include "tlg_math.h"
#include "tlg_game_object016b85e0.h"

/* derived name: slot 9 of the vtable at 0x16aa290 (its pointer at 0x16aa2e8),
 * written as a free function (leaf_004b63a0.cpp): copies the vector at +0x40
 * to +0x60, calls the object's own slot 11 with the vectors at +0x40 and
 * +0x50, then stores in the flag at +0x3c whether the check FUN_004b63e0
 * fails when asked for (true when not asked) */
void FUN_004b63a0(SoldierTargetItem *self, int check);

/* derived name: the check (leaf_004b63e0.cpp) */
bool FUN_004b63e0(SoldierTargetItem *self);

/* derived names: the two halves of the check around its turn test: the
 * node's rigid body at rest (leaf_004b65c0.cpp), its record of the key at
 * 0x57d826c live and unflagged (leaf_004b67d0.cpp) */
bool FUN_004b65c0(SoldierTargetItem *self);
bool FUN_004b67d0(SoldierTargetItem *self);

#endif
