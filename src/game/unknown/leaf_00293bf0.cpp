/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016a79b0.h"

/* derived name: the complete destructor: the body is empty; the tables are
 * emptied and their blocks freed, the last first, then the root's
 * destructor in line (its two names). FUN_00293f10, slot 1, is the deleting
 * one. The destructor is the class's key function, so this file emits the
 * vtable. */
// NONMATCHING: 0.056 in the module: the base calls NameTable<Entry01347f20, 256>::clear (FUN_01347f20) out of line
// and holds the five ~NameTable<Entry013481a0, 256> in line around calls of their clear (FUN_013481a0); here the
// first clear is held in line and the five destructors are called. Same members and order.
Object016a79b0::~Object016a79b0() {}
