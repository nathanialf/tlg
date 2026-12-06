/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016cb1a0.h"

/* FUN_005b14b0, the complete destructor (tlg_game_object016cb1a0.h): the
 * references at +0x1df8 and +0x1e00 emptied by exchange; the members'
 * destructors, the second base's (in line) and the first base's
 * (0x1358d70, a tail call) follow. FUN_005b1ff0, slot 1, is the deleting
 * one. */
// NONMATCHING: written once from the base's order, its residual not worked: single-unit 1823 bytes against 2879, the arrays'
// blocks go back through calls of FUN_00ebf3f0 single-unit (tlg_game_array.h); not compared
Object016abb00::~Object016abb00()
{
    held1df8.clear();
    held1e00.clear();
}
