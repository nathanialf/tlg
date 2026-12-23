/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016ab1d8.h"

/* derived names: an object of the functions that call FUN_003c8010
 * (FUN_0039de50 and others, not traced): the navigation mesh at +0x118 a
 * path's empty "Navmesh" takes. The rest is not traced. */
struct Owner003c8010 { /* derived name */
    u8 unknown0[0x118];
    Object016b9108 *navmesh118; /* +0x118 */
};

/* derived names: a path made a copy of another: its points and lengths
 * (FUN_005155c0), then its goals and settings, the wall sensor's only when
 * `partial` is zero; a copy left without a navigation mesh takes the
 * owner's */
void FUN_003c8010(Owner003c8010 *self, Object016ab1d8 *source, Object016ab1d8 *path,
                  int partial) /* derived name */
{
    FUN_005155c0(path, source, source->pointsMode, 0);
    path->FrontGoal = source->FrontGoal;
    path->BackGoal = source->BackGoal;
    path->FrontGoalTransitOffset = source->FrontGoalTransitOffset;
    path->BackGoalTransitOffset = source->BackGoalTransitOffset;
    path->FrontLen = source->FrontLen;
    path->BackLen = source->BackLen;
    path->TurnRadius = source->TurnRadius;
    path->Interval = source->Interval;
    if (!partial) {
        path->WallSensorDivision = source->WallSensorDivision;
        path->WallSensorOffsetMul = source->WallSensorOffsetMul;
        path->WallSensorRadiusMul = source->WallSensorRadiusMul;
        path->WallSeparationForce = source->WallSeparationForce;
        path->WallBreakThreshold = source->WallBreakThreshold;
        path->unknown3b4 = source->unknown3b4;
        path->vector3c0 = source->vector3c0;
    }
    if (!path->Navmesh.get())
        path->Navmesh.set(self->navmesh118);
}
