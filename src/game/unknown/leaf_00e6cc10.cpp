/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_command003e4440.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_property00e78f90.h"
#include "tlg_lua_bindings.h"

void FUN_00c8edb0(ArgumentReader00c91760 *reader, Float4A *vector); /* derived name */

/* derived names: the script C function "ObjectToWorld" (FUN_00e6e060
 * registers it): with two to nine arguments, the first a node, the points
 * of the others (read through FUN_00c8edb0 with a reader counted from 1, as
 * FUN_00e66e40's) are taken through the node's rows at +0x70 (x, y and z,
 * then the translation) with w 1 and pushed (FUN_00c8aa70); returns their
 * count, 0 for any other count or an argument that is not a node. */
// NONMATCHING: 119/136 aligned, 672 bytes for 652, in a mini with leaf_00c91760.cpp (the reader's
// constructor) and every callee's unit (round 2218C, two compiles): the frame, the registers and the first and
// third loops are the base's. Left: (1) the second loop walks from the point's start with a count from 1 - count
// up to 0 (0xe6cd78, 0xe6ce3e), this build from the point's w with a count down; (2) the failures' `xor eax, eax;
// jmp` stands after the walk in the base (0xe6cccd), here at the end.
int FUN_00e6cc10(lua_State *state) /* derived name */
{
    const int count = argumentCount(state);
    if (count < 2 || count > 9)
        return 0;
    Object016b9108 *object = 0;
    ArgumentReader00c8c290 reader(state);
    FUN_00c8c290(&reader, &object);
    if (!object || !object->isKindOf(D_5939080))
        return 0;
    const Float4A *m = static_cast<Object016b85e0 *>(object)->localMatrix.rows;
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
