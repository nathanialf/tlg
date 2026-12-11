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
// NONMATCHING: module check: 91/94, 352 bytes as the base, in a mini with argumentreader00c8c290.cpp,
// func_00503fb0.cpp, leaf_0139e0d0.cpp and leaf_00ebf3f0.cpp (round 1739E; the same with
// leaf_00c8c290.cpp and leaf_00cfa640.cpp added: both stay calls). The frame is the base's (reader
// -0x38, second -0x58, object -0x60, list -0x80): the list is the array with the int at +0x14, an
// address-taken local for the strong protector. The second reader's index and mode reach the call as
// one 8-byte load split in two, as the base's: its four-argument constructor is a call in this unit
// and inlined by the link (GVN widens the two adjacent int loads; the element is the constant 0).
// The one difference left: `mov dword [rbp-0x6c], 0` (0xe7c92d) stands after the second reader's first
// two stores here; the order at selection is the base's and the scheduler after allocation moves it.
int FUN_00e7c8e0(lua_State *state)
{
    Object016b9108 *object = 0;
    Array002e2940<Element00cfa640> list;
    ArgumentReader00c8c290 reader(state);
    FUN_00c8c290(&reader, &object);
    ArgumentReader00c8c290 second(state, 1, 2, 0);
    FUN_013cb600(&second, state, &list, second.index, second.unknown14, second.unknown18);
    if (object && object->isKindOf(D_5946cf8))
        FUN_00cfa640(reinterpret_cast<Object00cfa640 *>(object), list);
    return 0;
}
