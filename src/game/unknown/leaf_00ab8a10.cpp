/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016ab1d8.h"
#include "tlg_hks.h"
#include "tlg_hks_string.h"
#include "tlg_lua_bindings.h"

/* derived names: the script C function "Ai2DetailPathGetPoint" (FUN_002212a0
 * registers it through FUN_00c89b70, 0x2223b0): reads its first argument as
 * an object through FUN_00c8c290; when it is of the type D_57dad78 points to
 * (a path), reads the second as a distance (FUN_00c8d380), takes the pose of
 * the path at the point that distance from the current one (FUN_0051e210)
 * and pushes a table of "pos", "dir" and "interval" (the pose's +0x10);
 * returns 1, and 0 without a path. */
struct ArgumentReader00c8c290 { /* derived name */

    /* a reader at an argument of the frame (0 the first), its index taken
     * from the top: the argument less the count of arguments */
    explicit ArgumentReader00c8c290(lua_State *state_, int argument = 0)
        : state(state_), unknown8(0), unknown14(0), unknown18(0)
    {
        index = argument - (int)((unsigned long)((char *)state_->top - (char *)state_->base) /
                                 sizeof(HksObject));
    }

    lua_State *state; /* +0x0 */
    void *unknown8;   /* +0x8 */
    int index;        /* +0x10 */
    int unknown14;    /* +0x14 */
    int unknown18;    /* +0x18 */
};

void FUN_00c8c290(ArgumentReader00c8c290 *reader, Object016b9108 **object); /* derived name */
void FUN_00c8d380(ArgumentReader00c8c290 *reader, float *value);            /* derived name */

int FUN_00ab8a10(lua_State *state) /* derived name */
{
    Object016b9108 *object = 0;
    ArgumentReader00c8c290 reader(state);
    FUN_00c8c290(&reader, &object);
    if (object && object->isKindOf(D_57dad78)) {
        Object016ab1d8 *path = static_cast<Object016ab1d8 *>(object);
        float distance = 0.0f;
        ArgumentReader00c8c290 second(state, 1);
        FUN_00c8d380(&second, &distance);
        const bool ahead = distance >= 0.0f;
        float offset;
        PathPoint0051b980 *point = path->pointAtLength(distance, offset);
        const PathPose0051e210 pose = FUN_0051e210(path, point, offset, ahead);
        FUN_00d91880(state, 0, 0);
        pushString(state, "pos");
        FUN_00c8aa70(state, &pose.position.value);
        setTable(state);
        pushString(state, "dir");
        FUN_00c8aa70(state, &pose.direction);
        setTable(state);
        pushString(state, "interval");
        pushNumber(state, pose.unknown10);
        setTable(state);
        return 1;
    }
    return 0;
}
