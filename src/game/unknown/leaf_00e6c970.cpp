/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_command003e4440.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_property00e78f90.h"
#include "tlg_lua_bindings.h"

void FUN_00c8edb0(ArgumentReader00c91760 *reader, Float4A *vector); /* derived name */

/* derived names: the script C function "WorldToObject" (FUN_00e6e060
 * registers it): with two to nine arguments, the first a node, the points
 * of the others (read through FUN_00c8edb0 with a reader counted from 1, as
 * FUN_00e66e40's) are taken through the node's transform at +0xb0 (rows
 * of x, y and z, then the translation; FUN_00e6cc10's form) with w 1 and pushed (FUN_00c8aa70); returns their
 * count, 0 for any other count or an argument that is not a node. */
// NONMATCHING: 35/136 in a mini with leaf_00c91760.cpp and func_00503fb0.cpp, 640 bytes for 668
// (round 1267B, 1 compile): FUN_00e6cc10's residual, the same bytes but the rows' offsets.
int FUN_00e6c970(lua_State *state) /* derived name */
{
    const int count = argumentCount(state);
    if (count < 2 || count > 9)
        return 0;
    Object016b9108 *object = 0;
    ArgumentReader00c8c290 reader(state);
    FUN_00c8c290(&reader, &object);
    if (!object || !object->isKindOf(D_5939080))
        return 0;
    const Row016b85e0 *m = static_cast<Object016b85e0 *>(object)->transformB0;
    const unsigned points = count - 1;
    Float4A vectors[8];
    for (unsigned i = 0; i < points; ++i) {
        ArgumentReader00c91760 pointReader(state, 0, i + 2, 0, 0);
        FUN_00c8edb0(&pointReader, &vectors[i]);
    }
    for (unsigned i = 0; i < points; ++i) {
        const Float4A &v = vectors[i];
        vectors[i] = Float4A(v.x * m[0].x + v.y * m[1].x + v.z * m[2].x + m[3].x,
                             v.x * m[0].y + v.y * m[1].y + v.z * m[2].y + m[3].y,
                             v.x * m[0].z + v.y * m[1].z + v.z * m[2].z + m[3].z, 1.0f);
    }
    for (unsigned i = 0; i < points; ++i)
        FUN_00c8aa70(state, &vectors[i]);
    return points;
}
