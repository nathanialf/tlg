/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b67f0.h"

/* FUN_00b50cd0, the complete destructor (tlg_game_object016b67f0.h): the
 * array at +0x2d0 emptied by the assignment of an empty one; the members'
 * destructors and the base's follow. FUN_00b51360, slot 1, is the deleting
 * one. */
// NONMATCHING: in a probe module (c1052/pb50.sh) 1775 bytes against 1679: the array's clear(size) goes in line
// (the base calls 0x138c8d0) and the temporary's destructor stays a call (the base holds it in line), the
// wall of FUN_00e63200; the members' releases, the two arrays of their own in line, match the base's order
Object016b67f0::~Object016b67f0()
{
    Array01343a80<Ref00503fb0<Object016b9108>> empty;
    references2d0 = empty;
}
