/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_libc.h"
#include "tlg_game_object016ce240.h"
#include "tlg_game_object016ce208.h"

/* derived name: the game progress back to a new game's: the counters and
 * the clock cleared, "tatooLevelStock" made 32 floats, a twentieth of the
 * index each, the fifteen flags from "HaveTrigger" to "NightTime" cleared
 * as one block, the two arrays of ints zeroed over their counts, the table
 * at +0xa8 emptied, the breakable's records emptied and given the record
 * "dummySave" again (as its constructor gives it, FUN_00a17390), and the
 * condor's state emptied. Called by FUN_00a17930. */
void Object016ce240::FUN_00a17bb0() /* derived name */
{
    soldierKillByCondor = 0;
    condorPainCounter = 0.0f;
    playableSec = 0;
    playableSubSec = 0.0f;
    tatooLevel = 0.0f;
    tatooLevelStock.resize(32);
    for (unsigned i = 0; i < 32; ++i)
        tatooLevelStock[i] = float(i) * 0.05f;
    memset(&HaveTrigger, 0, 15 * sizeof(int));
    for (unsigned i = 0; i < condorEatenBarrels.size(); ++i)
        condorEatenBarrels[i] = 0;
    for (unsigned i = 0; i < hungryEvent.size(); ++i)
        hungryEvent[i] = 0;
    tablea8.clear();
    if (Object016ce208 *breakable = GameProgress_Breakable.get()) {
        breakable->array28.clear();
        static Name D_5826f00("dummySave", false);
        static Name D_5826f10("dummySave", false);
        breakable->FUN_00a174c0(D_5826f00, D_5826f10);
    }
    if (Table016ce240 *state = CondorState.get()) {
        state->table.clear();
        state->unknown148 = 0;
        state->unknown158 = 0;
        for (unsigned i = 0; i < 7; ++i)
            state->unknown168[i] = 0;
    }
}
