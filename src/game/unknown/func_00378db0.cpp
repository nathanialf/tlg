/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_name.h"
#include "tlg_game_vector.h"
#include "tlg_game_creation.h"
#include "tlg_game_object016a8c38.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_rotation.h"

/* derived names: FUN_00378db0 is this file's static initializer. It builds
 * the vector constants of tlg_game_vector.h into the file's own copies
 * (config/header_statics.base.txt), then 3 names from strings, in this order,
 * each registered with Name's destructor (0x1331800). */

extern const char D_15ca420[7];
extern const char D_15cb5dd[9];
extern const char D_15cb5e6[13];

Name D_57d0440(D_15cb5dd, false);
Name D_57d0444(D_15cb5e6, false);
Name D_57d0448(D_15ca420, false);

/* the records of the five gaze objects (registered as
 * "CondorAi2AssumedGaze_Jump", "_Narrow", "_Forward", "_SpEdge" and
 * "CondorAi2DestinationGazePoint", FUN_002370b0) */
extern Type059458a8 *D_57d0598;
extern Type059458a8 *D_57d06e0;
extern Type059458a8 *D_57d0450;
extern Type059458a8 *D_57d0828;
extern Type059458a8 *D_57d0970;

void FUN_003726a0(Object016a8c38 *gaze);

/* CondorAi2AssumedGaze's constructor (FUN_003720d0): the fields cleared in
 * their order, the front direction this unit's VECTOR_Z (cookbook 18022),
 * the four ceiling ray parameters, then the five gaze objects made and
 * FUN_003726a0 run */
Object016a8c38::Object016a8c38(const Name &name)
    : Object016b9108(name), active(0), prevActive(0), gazePos(0.0f, 0.0f, 0.0f, 0.0f),
      prevGazePos(0.0f, 0.0f, 0.0f, 0.0f), isOverwrite(0), playingAnimFlags(0),
      moveElapsedTime(0.0f), gazeNeckSideId(0), activeElapsedTime(0.0f), inactiveElapsedTime(0.0f),
      viewRayHitElapsedTime(0.0f), ceilingRayHitElapsedTime(0.0f), jumpFinishedElapsedTime(0.0f),
      bhvPathStabilityElapsedTime(0.0f), prevBhvPathFrontPos(0.0f, 0.0f, 0.0f, 0.0f),
      prevBhvPathFrontDir(lanes(VECTOR_Z)), prevInterestPos(0.0f, 0.0f, 0.0f, 0.0f),
      param_ceilingRayYOffset(3.5f), param_ceilingRayLength(4.5f),
      param_ceilingRayStartDistance(2.5f), param_ceilingRayEndDistance(10.0f)
{
    CondorAi2AssumedGaze_Jump.set(FUN_00cbc5a0(D_5945a38, D_57d0598, Name(), 0));
    CondorAi2AssumedGaze_Narrow.set(FUN_00cbc5a0(D_5945a38, D_57d06e0, Name(), 0));
    CondorAi2AssumedGaze_Forward.set(FUN_00cbc5a0(D_5945a38, D_57d0450, Name(), 0));
    CondorAi2AssumedGaze_SpEdge.set(FUN_00cbc5a0(D_5945a38, D_57d0828, Name(), 0));
    CondorAi2DestinationGazePoint.set(FUN_00cbc5a0(D_5945a38, D_57d0970, Name(), 0));
    FUN_003726a0(this);
}
