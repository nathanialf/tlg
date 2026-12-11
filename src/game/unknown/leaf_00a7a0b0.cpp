/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_command003e4440.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b2388.h"
#include "tlg_game_object016b2930.h"
#include "tlg_hks.h"

/* derived name: the reader of a list of floats (leaf_01348360.cpp) */
void FUN_013487c0(ArgumentReader00c8c290 *reader, lua_State *state, Array05943280<float> *values,
                  int index, int mode, int element);

/* FUN_00a7a0b0: the script function "Ai2ResetApproachData" (registered at
 * 0x222115): for an Ai2Ext (first argument) its approach data ("Ai2ApproachData" at +0x128) set
 * from a list of eight floats (second: radius, minRadius, maxRadius, centerAngle, reachedAngle,
 * outMinRadius, outMaxRadius, outCenterAngle), the partition number (third) and two names
 * (fourth and fifth), and the rest of it put back to its start. Returns 0. derived name */
int FUN_00a7a0b0(lua_State *state)
{
    Object016b9108 *object = 0;
    ArgumentReader00c8c290 reader(state);
    FUN_00c8c290(&reader, &object);
    if (!object || !object->isKindOf(D_5829020))
        return 0;
    Object016b2930 *holder = static_cast<Object016b2930 *>(object);
    Array01343a80<float> values;
    ArgumentReader00c8c290 second(state, 1, 2, 0);
    FUN_013487c0(&second, state, &values, second.index, second.unknown14, second.unknown18);
    long partitionNum = 0;
    ArgumentReader00c8c290 third(state, 2);
    FUN_00c8d080(&third, &partitionNum);
    Name name;
    ArgumentReader00c8c290 fourth(state, 3);
    FUN_00c91140(&fourth, &name);
    Name intrActName;
    ArgumentReader00c8c290 fifth(state, 4);
    FUN_00c91140(&fifth, &intrActName);
    Object016b2388 *data = holder->approachData128.get();
    data->radius = values[0];
    data->minRadius = values[1];
    data->maxRadius = values[2];
    data->centerAngle = values[3];
    data->reachedAngle = values[4];
    data->outMinRadius = values[5];
    data->outMaxRadius = values[6];
    data->outCenterAngle = values[7];
    data->partitionNum = partitionNum;
    data->name94 = name;
    data->name98 = intrActName;
    data->guideRadius = 0;
    data->localPositions.removeAll();
    data->localDirs.removeAll();
    data->isUnsafe = 0;
    data->isProxy = 0;
    data->isProxyOff = 0;
    data->isPredictProxy = 0;
    data->guideCirclePos.set(0.0f, 0.0f, 0.0f, 0.0f);
    data->guideTangentPos.set(0.0f, 0.0f, 0.0f, 0.0f);
    data->isOnNavmesh = 1;
    data->isRelay = 0;
    data->isOverwrite = 0;
    data->isDetour = 0;
    data->isExtBodyLength = 0;
    data->spRelayGoal.set(0.0f, 0.0f, 0.0f, 0.0f);
    return 0;
}
