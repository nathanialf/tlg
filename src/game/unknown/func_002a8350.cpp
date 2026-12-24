/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_name.h"
#include "tlg_game_vector.h"
#include "tlg_game_command003e4440.h"
#include "tlg_game_mover0059d4e0.h"
#include "tlg_game_pointrotation.h"
#include "tlg_libc.h"
#include "tlg_lua_bindings.h"

/* derived names: FUN_002a8350 is this file's static initializer. It builds
 * the vector constants of tlg_game_vector.h into the file's own copies
 * (config/header_statics.base.txt), then 2 names from strings, in this order,
 * each registered with Name's destructor (0x1331800). */

extern const char D_15cb5dd[9];
extern const char D_15cb5e6[13];

Name D_57cb0d8(D_15cb5dd, false);
Name D_57cb220(D_15cb5e6, false);

/* the script C function "Ai2GetNormalize3" (FUN_002212a0 registers it):
 * reads its first argument as a vector and pushes it made unit in x, y and
 * z, then its length; returns 2 */
int FUN_002a4cd0(lua_State *state) /* derived name */
{
    Float4A vector;
    ArgumentReader00c8c290 reader(state);
    FUN_00c8edb0(&reader, &vector);
    const Float4A unit = normalized(vector);
    const float length = sqrtf(vector.x * vector.x + vector.y * vector.y + vector.z * vector.z);
    vector.x = unit.x;
    vector.y = unit.y;
    vector.z = unit.z;
    if (length == 0.0f)
        vector = Float4A(0.0f, 0.0f, 0.0f, 0.0f);
    FUN_00c8aa70(state, &vector);
    pushNumber(state, length);
    return 2;
}

/* the script C function "Ai2GetNormalizeXZ" (FUN_002212a0 registers it): as
 * Ai2GetNormalize3 with y taken as zero */
int FUN_002a4ed0(lua_State *state) /* derived name */
{
    Float4A vector;
    ArgumentReader00c8c290 reader(state);
    FUN_00c8edb0(&reader, &vector);
    vector.y = 0.0f;
    const Float4A unit = normalized(vector);
    const float length = sqrtf(vector.x * vector.x + vector.z * vector.z);
    vector.x = unit.x;
    vector.y = unit.y;
    vector.z = unit.z;
    if (length == 0.0f)
        vector = Float4A(0.0f, 0.0f, 0.0f, 0.0f);
    FUN_00c8aa70(state, &vector);
    pushNumber(state, length);
    return 2;
}

/* the script C function "Ai2Slerp" (FUN_002212a0 registers it, lea at
 * 0x22220e): reads two directions and a weight, and pushes the direction the
 * weight of the way from the first to the second: the z axis turned by the
 * blend of the two rotations that take it to each (slerp() in line, 0x2a5333
 * to 0x2a55b7; its value joined in xmm0 and copied whole into the rotation's
 * slot at 0x2a55cc); returns 1 */
int FUN_002a51b0(lua_State *state) /* derived name */
{
    Float4A from;
    ArgumentReader00c8c290 first(state);
    FUN_00c8edb0(&first, &from);
    Float4A to;
    ArgumentReader00c8c290 second(state, 1);
    FUN_00c8edb0(&second, &to);
    float weight = 0.0f;
    ArgumentReader00c8c290 third(state, 2);
    FUN_00c8d380(&third, &weight);
    const Float4A start(Object0020d4b0(VECTOR_Z.floats(), from).rotation.xyzw);
    const Float4A end(Object0020d4b0(VECTOR_Z.floats(), to).rotation.xyzw);
    const Float4A direction =
        turnedPoint(Float4A(VECTOR_Z), Quaternion(slerp(start, end, weight)).xyzw);
    FUN_00c8aa70(state, &direction);
    return 1;
}
