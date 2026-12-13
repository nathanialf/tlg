/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016ab1d8.h"
#include "tlg_game_object016b2388.h"
#include "tlg_game_object016b2930.h"
#include "tlg_hks.h"
#include "tlg_hks_string.h"
#include "tlg_lua_bindings.h"
#include "tlg_math.h"

/* derived names: the script C function "Ai2CheckIntersectWithAprVol"
 * (FUN_002212a0 registers it through FUN_00c89b70, 0x222430): reads its
 * first argument as an object (a path, the type D_57dad78 points to) and
 * its second (an "Ai2ApproachData", the type D_5828c68 points to) through
 * FUN_00c8c290, then its third as an integer (FUN_00c8c990); FUN_00a73680
 * crosses the path with the approach's volume (the approach's position and
 * its distance from the destination in x and z) and gives a count, a
 * point, a direction and a length; pushes a table of "found", "crossPos",
 * "crossDir" and "crossLen" and returns 1, and 0 without the two objects. */
/* derived name: the crossing of the path with the approach's volume (not
 * written) */
int FUN_00a73680(Object016ab1d8 *path, int index, const Float4A *position, Float4A *crossPos,
                 Float4A *crossDir, float *crossLen, float distance);

int FUN_00a78640(lua_State *state) /* derived name */
{
    Object016b9108 *object = 0;
    Object016b9108 *other = 0;
    ArgumentReader00c8c290 reader(state);
    FUN_00c8c290(&reader, &object);
    ArgumentReader00c8c290 second(state, 1);
    FUN_00c8c290(&second, &other);
    if (!object || !object->isKindOf(D_57dad78) || !other || !other->isKindOf(D_5828c68))
        return 0;
    Object016ab1d8 *path = static_cast<Object016ab1d8 *>(object);
    Object016b2388 *approach = static_cast<Object016b2388 *>(other);
    s64 index = 0;
    ArgumentReader00c8c290 third(state, 2);
    FUN_00c8c990(&third, &index);
    const float dx = approach->pos.x - approach->destination.x;
    const float dz = approach->pos.z - approach->destination.z;
    Float4A crossPos;
    Float4A crossDir;
    float crossLen = 0.0f;
    const int found = FUN_00a73680(path, int(index), &approach->pos, &crossPos, &crossDir,
                                   &crossLen, sqrtf(dx * dx + dz * dz));
    FUN_00d91880(state, 0, 0);
    pushString(state, "found");
    pushNumber(state, float(found));
    setTable(state);
    pushString(state, "crossPos");
    FUN_00c8aa70(state, &crossPos);
    setTable(state);
    pushString(state, "crossDir");
    FUN_00c8aa70(state, &crossDir);
    setTable(state);
    pushString(state, "crossLen");
    pushNumber(state, crossLen);
    setTable(state);
    return 1;
}
