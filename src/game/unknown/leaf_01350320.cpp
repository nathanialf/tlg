/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016cac70.h"

/* derived name: the complete destructor: the body is empty and the names
 * are released from the last entry down. FUN_01350640, slot 1, is the
 * deleting one. The destructor is the class's key function, so this file
 * emits the vtable. */
// NONMATCHING: the build unrolls the ten entries where the base loops (D58's held unroll
// question: the base unrolls nine and loops at ten); unrolled, the list's destructor (0x204
// bytes) is not inlined and both destructors call it
Object016cac70::~Object016cac70() {}
