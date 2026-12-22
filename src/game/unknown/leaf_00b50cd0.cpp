/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_soundsourceliner.h"

/* the references' emptying is compiled once, in its own unit (leaf_0134f620.cpp) */
extern template void Array05943280<Ref00503fb0<Object016b9108>>::clear(unsigned);

/* FUN_00b50cd0, the complete destructor (tlg_game_soundsourceliner.h): the
 * array at +0x2d0 emptied by the assignment of an empty one; the members'
 * destructors and the base's follow. FUN_00b51360, slot 1, is the deleting
 * one. */
// NONMATCHING: with the references' clear(unsigned) declared an extern instantiation (round 1326D, 1
// compile) the array's clear(size) is a call as in the base (0x138c8d0): 1391 bytes against 1679
// single-unit (10/386; the probe module of c1052/pb50.sh, 1775 bytes, not re-run). Left: the
// temporary's destructor stays a call (the base holds it in line), the wall of FUN_00e63200; the
// members' releases, the two arrays of their own in line, match the base's order
SoundSourceLiner::~SoundSourceLiner()
{
    Array01343a80<Ref00503fb0<Object016b9108>> empty;
    SoundEntity = empty;
}
