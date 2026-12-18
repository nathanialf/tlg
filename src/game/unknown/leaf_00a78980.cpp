/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_command003e4440.h"
#include "tlg_game_object016ab1d8.h"
#include "tlg_hks.h"
#include "tlg_hks_string.h"
#include "tlg_lua_bindings.h"
#include "tlg_math.h"

/* derived names: the script C function "Ai2CheckIntersectWithCircle"
 * (FUN_002212a0 registers it through FUN_00c89b70, 0x22244a): reads its
 * first argument as an object through FUN_00c8c290; when it is a path (the
 * type D_57dad78 points to), reads a position (FUN_00c8edb0), a radius
 * (FUN_00c8d380) and an index (FUN_00c8d080), has FUN_00a73680 cross the
 * path with the circle (as leaf_00a78640.cpp's "Ai2CheckIntersectWithAprVol"
 * does with the approach's volume) and pushes a table of "found",
 * "crossPos", "crossDir" and "crossLen"; returns 1, and 0 without a
 * path. */
int FUN_00a73680(Object016ab1d8 *path, int index, const Float4A *position, Float4A *crossPos,
                 Float4A *crossDir, float *crossLen, float distance);

int FUN_00a78980(lua_State *state) /* derived name */
{
    Object016b9108 *object = 0;
    ArgumentReader00c8c290 reader(state);
    FUN_00c8c290(&reader, &object);
    if (object && object->isKindOf(D_57dad78)) {
        Object016ab1d8 *path = static_cast<Object016ab1d8 *>(object);
        Float4A position;
        ArgumentReader00c8c290 second(state, 1);
        FUN_00c8edb0(&second, &position);
        float radius;
        ArgumentReader00c8c290 third(state, 2);
        FUN_00c8d380(&third, &radius);
        long index;
        ArgumentReader00c8c290 fourth(state, 3);
        FUN_00c8d080(&fourth, &index);
        Float4A crossPos;
        Float4A crossDir;
        float crossLen = 0.0f;
        const int found =
            FUN_00a73680(path, int(index), &position, &crossPos, &crossDir, &crossLen, radius);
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
    return 0;
}
