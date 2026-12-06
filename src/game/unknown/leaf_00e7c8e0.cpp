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
