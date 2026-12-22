/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_name.h"
#include "tlg_game_vector.h"
#include "tlg_game_command003e4440.h"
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
