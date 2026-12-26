#ifndef TLG_GAME_CONDORPAVARIABLEEXT_H
#define TLG_GAME_CONDORPAVARIABLEEXT_H

#include "tlg_game_object01343880.h"

/* the condor's component of animation variables: registered by FUN_00537dd0
 * (0x546e6a) as "CondorPaVariableExt", 0x5f0 bytes, derived from
 * "PaVariableExt" (0x188 bytes), of which nothing is typed here. The
 * bird's command holds it at +0x458 (FUN_0112a9b0, FUN_01114f30) */
struct CondorPaVariableExt : Object01343880 {
    /* derived names: FUN_01114f30 leaves the four through members: the object is loaded ahead of each value (0x1124943,
     * 0x1124957, 0x112496b, 0x1124988), where a plain assignment loads the value first (0x112492f) */
    void setGazeIsRoughComplete(int value)
    {
        GazeIsRoughComplete = value;
    }

    void setGazeIsComplete(int value)
    {
        GazeIsComplete = value;
    }

    void setGazeNeckSide(int value)
    {
        GazeNeckSide = value;
    }

    void setSignal_isAvoiding(int value)
    {
        Signal_isAvoiding = value;
    }

    u8 unknown34[0x1e0 - 0x34];
    AtomicRef0045c470<Object016b9108>
        ref1e0; /* +0x1e0: emptied by the command's destructor (FUN_0112a9b0) */
    u8 unknown1e8[0x4a8 - 0x1e8];
    int GazeIsRoughComplete; /* +0x4a8: "GazeIsRoughComplete" */
    int GazeIsComplete;      /* +0x4ac: "GazeIsComplete" */
    int GazeNeckSide;        /* +0x4b0: "GazeNeckSide": -1 or 1 with a side */
    u8 unknown4b4[0x504 - 0x4b4];
    int Signal_isAvoiding; /* +0x504: "Signal_isAvoiding": 0 or 1 (0x1124994) */
    u8 unknown508[0x5f0 - 0x508];
};

static_assert(sizeof(CondorPaVariableExt) == 0x5f0, "CondorPaVariableExt");

extern const Type00503fb0 *D_57db6d8; /* derived name: CondorPaVariableExt's type */

#endif
