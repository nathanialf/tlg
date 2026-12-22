/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016aa320.h"

/* FUN_004b8390, the complete destructor (tlg_game_object016aa320.h): with
 * an object held, its links under the two names taken out through the
 * world's links and the reference emptied; the members' destructors and
 * the base's follow */
// NONMATCHING: 465/469 instructions in a mini module: the reference's address (`lea r15, [r14+0x5c8]`) is formed
// inside the arm in the base, before the test in the build (the get()'s load bitcasts the member's GEP, which then
// serves the arm's calls and the member's own destructor: one more callee-saved register, r13)
SoldierTargetPlayer::~SoldierTargetPlayer()
{
    if (linked5c8.get()) {
        FUN_00c63970(D_5938c40->links, D_57d84f4, D_57d84f8, linked5c8);
        FUN_00c63970(D_5938c40->links, D_57d84fc, D_57d84f8, linked5c8);
        linked5c8.clear();
    }
}
