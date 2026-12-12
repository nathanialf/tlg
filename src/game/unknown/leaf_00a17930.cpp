/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_libc.h"
#include "tlg_game_object016ce240.h"
#include "tlg_game_object016ce208.h"

/* derived name: the game progress back to its first state, called by the
 * constructor: "Stage" and "Scene" made the empty name, the new game's
 * values (FUN_00a17bb0), then the breakable's records emptied and given
 * the record "dummySave" and the condor's state emptied once more, as
 * FUN_00a17bb0 has just done, each with this function's own pair of names
 * (0x5826f40, 0x5826f50), and the guide progress's ints emptied and made
 * their count again (0xa17b27: the count read, cleared and stored back
 * around the block's reallocation to it). */
void Object016ce240::FUN_00a17930() /* derived name */
{
    Stage = Name();
    Scene = Name();
    FUN_00a17bb0();
    if (Object016ce208 *breakable = GameProgress_Breakable.get()) {
        breakable->array28.clear();
        static Name D_5826f40("dummySave", false);
        static Name D_5826f50("dummySave", false);
        breakable->FUN_00a174c0(D_5826f40, D_5826f50);
    }
    if (Object016ce150 *state = CondorState.get()) {
        state->table28.clear();
        state->satiety = 0;
        state->spearInfo.removeAll();
        state->condorEatBarrelNum = 0;
        state->condorEatPotNum = 0;
        state->condorEatNum = 0;
        state->condorEatTotalNum = 0;
        state->condorEatBarrelTotalNum = 0;
        state->condorEatNum_careCH = 0;
        state->killingScoldedCount = 0;
    }
    if (Ints016ce240 *guide = unknown60.get())
        guide->values.resize(guide->values.size());
}
