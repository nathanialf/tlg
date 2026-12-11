/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_command003e4440.h"
#include "tlg_game_physicsshape.h"
#include "tlg_hks.h"

/* derived names: reads the argument of a reader as a list of elements into
 * the array (the reader's index and its two words after it handed on as
 * well); its body is not written */
void FUN_013cb600(ArgumentReader00c8c290 *reader, lua_State *state,
                  Array05943280<Element00cfa640> *list, int index, int unknown14, int unknown18);

extern Type00503fb0 *D_5946cf8; /* "PhysicsShapeConvex"'s type (FUN_00cfa050 registers it) */

/* FUN_00e7c8e0: the script function "SetPhysicsShapeConvexVertexList"
 * (FUN_00e7ca40 registers it): the list its second argument holds (read
 * with 2 in the reader's word at +0x14) given to the object its first
 * argument names when that is of D_5946cf8's type (FUN_00cfa640); no
 * results. derived name */
/* The list is the array with the lock word at +0x14 (tlg_game_array01343a80.h): the word's
 * volatile store (`mov dword [rbp-0x6c], 0` at 0xe7c92d) keeps its place before the second reader's
 * stores; an address-taken local for the strong protector (reader -0x38, second -0x58, object
 * -0x60, list -0x80). The second reader's index and mode reach the call as one 8-byte load split
 * in two: its four-argument constructor is a call in this unit and inlined by the link. */
int FUN_00e7c8e0(lua_State *state)
{
    Object016b9108 *object = 0;
    Array01343a80<Element00cfa640> list;
    ArgumentReader00c8c290 reader(state);
    FUN_00c8c290(&reader, &object);
    ArgumentReader00c8c290 second(state, 1, 2, 0);
    FUN_013cb600(&second, state, &list, second.index, second.unknown14, second.unknown18);
    if (object && object->isKindOf(D_5946cf8))
        FUN_00cfa640(static_cast<PhysicsShapeConvex *>(object), list);
    return 0;
}
