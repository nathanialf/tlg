#ifndef TLG_GAME_CONDORPAVARIABLEEXT_H
#define TLG_GAME_CONDORPAVARIABLEEXT_H

#include "tlg_game_object01343880.h"

/* the condor's component of animation variables: registered by FUN_00537dd0
 * (0x546e6a) as "CondorPaVariableExt", 0x5f0 bytes, derived from
 * "PaVariableExt" (0x188 bytes), of which nothing is typed here */
struct CondorPaVariableExt : Object01343880 {
    u8 unknown34[0x4b0 - 0x34];
    int GazeNeckSide; /* +0x4b0: "GazeNeckSide": -1 or 1 with a side */
    u8 unknown4b4[0x5f0 - 0x4b4];
};

static_assert(sizeof(CondorPaVariableExt) == 0x5f0, "CondorPaVariableExt");

extern const Type00503fb0 *D_57db6d8; /* derived name: CondorPaVariableExt's type */

#endif
