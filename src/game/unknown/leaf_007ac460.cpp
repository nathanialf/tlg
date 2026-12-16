/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object007ac460.h"

/* derived names: the complete destructor of the class whose vtable is at
 * 0x16ade58 (config/vtables.derived.base.txt; stored also by FUN_007a6f20):
 * it stores the vtable, runs 0x134f620, the destructor of its member at
 * +0x58 (which frees the pointers in the array at +0x0 of that member counted
 * by the int at +0x8), and runs its base's destructor FUN_00d157e0 as a tail
 * call. FUN_007ac490, slot 1, is the deleting one. FUN_00d157e0 is
 * Object016ba058's destructor (tlg_game_object016ba058.h). The destructor is
 * the class's key function, so this file emits the vtable. */
Object007ac460::~Object007ac460() {}
