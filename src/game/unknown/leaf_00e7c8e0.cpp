/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_command003e4440.h"
#include "tlg_game_object00cfa640.h"
#include "tlg_hks.h"

/* derived names: reads the argument of a reader as a list of elements into
 * the array (the reader's index and its two words after it handed on as
 * well); its body is not written */
void FUN_013cb600(ArgumentReader00c8c290 *reader, lua_State *state,
                  Array05943280<Element00cfa640> *list, int index, int unknown14, int unknown18);

extern Type00503fb0 *D_5946cf8; /* derived name: the shape's type */

/* FUN_00e7c8e0: the script function "SetPhysicsShapeConvexVertexList"
 * (FUN_00e7ca40 registers it): the list its second argument holds (read
 * with 2 in the reader's word at +0x14) given to the object its first
 * argument names when that is of D_5946cf8's type (FUN_00cfa640); no
 * results. derived name */
// NONMATCHING: a one-compile draft (round 1080D): 10/94 single-unit, 253 vs 352 bytes: the heap index read
// and the block release are calls here (currentHeapIndex, FUN_00ebf3f0), in line in the base (the link inlines them)
// Round 1093D: in a mini with func_00503fb0.cpp, leaf_0139e0d0.cpp and leaf_00ebf3f0.cpp (both inlined) 18/94,
// 352 bytes as the base: the frame's order. The base has the reader at -0x38, the second reader at -0x58, the
// object at -0x60 and the list at -0x80 (the reader next to the canary); here the list at -0x30, the readers at
// -0x50 and -0x70, the object at -0x78. objectArgument (tlg_game_command003e4440.h) makes the object a register
// value (357 bytes; the base reloads it from the frame), so the object's address is this function's own.
// Round 1219B (one compile, same mini): declared in their order of use (reader, object, second, list) the
// readers take the base's order but the list goes above the object (reader -0x40, second -0x60, list -0x80,
// object -0x88; 370 bytes): the object's slot is placed last in both declaration orders compiled, where the
// base has it between the second reader and the list.
int FUN_00e7c8e0(lua_State *state)
{
    Array05943280<Element00cfa640> list;
    Object016b9108 *object = 0;
    ArgumentReader00c8c290 reader(state);
    FUN_00c8c290(&reader, &object);
    ArgumentReader00c8c290 second(state, 1);
    second.unknown14 = 2;
    FUN_013cb600(&second, state, &list, second.index, second.unknown14, second.unknown18);
    if (object && object->isKindOf(D_5946cf8))
        FUN_00cfa640(reinterpret_cast<Object00cfa640 *>(object), list);
    return 0;
}
