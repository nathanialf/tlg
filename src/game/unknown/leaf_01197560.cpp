/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016c1948.h"

/* derived names: the complete destructor of Object016c1948
 * (tlg_game_object016c1948.h): the members released, last first, then the
 * two bases' destructors. FUN_01197ff0, slot 1, is the deleting one (it
 * calls this one). The destructor is the class's key function, so this file
 * emits the vtable. */
// NONMATCHING: the body is not written: the base leaves the registry at
// +0x2d8 (FUN_00d66e30 under its lock), drops a reference, then frees the
// untraced members of +0x1c0 to +0x2d8 (FUN_014591d0, FUN_01459400 and the
// owned blocks released through their allocators' slot 6) before the
// members typed here.
Object016c1948::~Object016c1948() {}
