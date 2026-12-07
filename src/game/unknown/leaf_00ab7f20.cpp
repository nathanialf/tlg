/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_command003e4440.h"
#include "tlg_game_object016ab1d8.h"
#include "tlg_hks.h"

/* derived name: a path rebuilt between two others (also called by FUN_003d9300,
 * FUN_0054de60 and FUN_010910c0): seven floats, a count and two ints by
 * reference (the caller's temporaries each in its own slot, 0xab8187) */
int FUN_00517c40(Object016ab1d8 *path, Object016ab1d8 *from, Object016ab1d8 *to, float unknown0,
                 float unknown1, float unknown2, float distance, float unknown4, float unknown5,
                 float unknown6, int count, const int &unknown7, const int &unknown8);

/* derived names: a script C function: three paths (the type D_57dad78 points
 * to) from its first three arguments, a distance (fourth) and, when there are
 * five, an integer (fifth); the first path is rebuilt from the second to the
 * third through FUN_00517c40, takes the third's start, directions and
 * settings, and is cut to its lengths (FUN_0051b380). Returns 0. */
int FUN_00ab7f20(lua_State *state) /* derived name */
{
    const int count = argumentCount(state);
    Object016b9108 *first = 0, *second = 0, *third = 0;
    ArgumentReader00c8c290 firstReader(state);
    FUN_00c8c290(&firstReader, &first);
    ArgumentReader00c8c290 secondReader(state, 1);
    FUN_00c8c290(&secondReader, &second);
    ArgumentReader00c8c290 thirdReader(state, 2);
    FUN_00c8c290(&thirdReader, &third);
    if (!first || !first->isKindOf(D_57dad78) || !second || !second->isKindOf(D_57dad78) ||
        !third || !third->isKindOf(D_57dad78))
        return 0;
    Object016ab1d8 *path = static_cast<Object016ab1d8 *>(first);
    Object016ab1d8 *from = static_cast<Object016ab1d8 *>(second);
    Object016ab1d8 *to = static_cast<Object016ab1d8 *>(third);
    float distance = 0.0f;
    ArgumentReader00c8c290 distanceReader(state, 3);
    FUN_00c8d380(&distanceReader, &distance);
    long value = 0;
    if (count >= 5) {
        ArgumentReader00c8c290 valueReader(state, 4);
        FUN_00c8d080(&valueReader, &value);
    }
    FUN_00517c40(path, from, to, 0.0f, 0.0f, 0.0f, distance, 0.0f, -1.0f, -1.0f, 8, 0, (int)value);
    path->FrontGoal = to->FrontGoal;
    path->BackGoal = to->BackGoal;
    path->FrontGoalTransitOffset = to->FrontGoalTransitOffset;
    path->BackGoalTransitOffset = to->BackGoalTransitOffset;
    path->FrontLen = to->FrontLen;
    path->BackLen = to->BackLen;
    path->TurnRadius = to->TurnRadius;
    path->Interval = to->Interval;
    path->WallSensorDivision = to->WallSensorDivision;
    path->WallSensorOffsetMul = to->WallSensorOffsetMul;
    path->WallSensorRadiusMul = to->WallSensorRadiusMul;
    path->WallSeparationForce = to->WallSeparationForce;
    FUN_0051b380(path);
    return 0;
}
