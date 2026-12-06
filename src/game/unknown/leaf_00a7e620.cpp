/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b2468.h"

/* FUN_00a7e620, the complete destructor (tlg_game_object016b2468.h): the
 * entries and the block freed and their pointers cleared, the reference
 * arrays at +0x78 and +0x90 emptied (FUN_00a837b0) and the one at +0x138
 * emptied with no room kept; the members' destructors and the base's
 * follow */
// NONMATCHING: the base calls the three empties (0xa837b0 twice, 0x138c8d0 with 0); the module inlines all three
// (docs/NOTES.md, the clear(0) copies of round 236C): 2053 bytes against 1118
Object016b2468::~Object016b2468()
{
    delete[] entriesa8;
    entriesa8 = 0;
    delete[] blockb0;
    blockb0 = 0;
    references78.clear();
    references90.clear();
    references138.clear(0);
}
