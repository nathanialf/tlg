/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b8c00.h"

/* derived names: the complete destructor of the heap whose vtable is at
 * 0x16b8c00 (slot 0, FUN_00ca24c0; slot 1, FUN_00ca24e0, the deleting one),
 * Object016b8c00 (tlg_game_object016b8c00.h), over Object00c9cf90
 * (tlg_game_block.h, its destructor in leaf_00c9cf90.cpp): its own body is
 * empty, so its vtable store is skipped, and the base destructor, defined in
 * the other file, is inlined in the game module: the base's vtable stored and
 * the pointer at +0x10 freed, the bytes of FUN_00c9cf90. */
Object016b8c00::~Object016b8c00() {}
