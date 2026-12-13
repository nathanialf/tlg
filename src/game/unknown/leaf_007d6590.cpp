/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_argumentreader00c8c290.h"
#include "tlg_game_character00724ca0.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_hks.h"

extern Type00503fb0 *D_5939080; /* derived name: the node's type */

void FUN_00c8c290(ArgumentReader00c8c290 *reader, Object016b9108 **object); /* derived name */
void FUN_00725050(Character00724ca0 *self, Object016b85e0 *first,
                  Object016b85e0 *second); /* derived name; leaf_00725050.cpp */

/* derived names: a script C function: a character and two nodes from its
 * three arguments, each tested for its type before it is converted (0 when
 * one is missing or of another type); the pair set under the character's
 * lock (FUN_00725050); returns 1. */
// NONMATCHING: 35/222 in a mini with func_00503fb0.cpp and leaf_00725050.cpp, 892 bytes for 913 (round
// 1858E, 6 compiles). Each conversion's walk here starts again at the type's own compare (`cmp rdx, rcx;
// je` before `mov rdx, [rdx]`); the base enters it at the parent load on the test's hit and skips it where
// the type itself matched (0x7d6650, 0x7d6710), and selects the two nodes after the third argument
// (`cmovne` at 0x7d68db, 0x7d68e1) where the character's is selected and spilled at once (0x7d6694).
// Tried: isA for both (18/209), the in-line walk for the conversion (24/209) or for both (21/209), isA
// for the conversion (24/209).
int FUN_007d6590(lua_State *state) /* derived name */
{
    Object016b9108 *object = 0;
    ArgumentReader00c8c290 reader(state);
    FUN_00c8c290(&reader, &object);
    if (!object || !object->isKindOf(D_5814e08))
        return 0;
    Character00724ca0 *character =
        object->isKindOf(D_5814e08) ? static_cast<Character00724ca0 *>(object) : 0;

    Object016b9108 *firstObject = 0;
    ArgumentReader00c8c290 firstReader(state, 1);
    FUN_00c8c290(&firstReader, &firstObject);
    if (!firstObject || !firstObject->isKindOf(D_5939080))
        return 0;
    Object016b85e0 *first =
        firstObject->isKindOf(D_5939080) ? static_cast<Object016b85e0 *>(firstObject) : 0;

    Object016b9108 *secondObject = 0;
    ArgumentReader00c8c290 secondReader(state, 2);
    FUN_00c8c290(&secondReader, &secondObject);
    if (!secondObject || !secondObject->isKindOf(D_5939080))
        return 0;
    Object016b85e0 *second =
        secondObject->isKindOf(D_5939080) ? static_cast<Object016b85e0 *>(secondObject) : 0;

    character->lockad0.lock();
    FUN_00725050(character, first, second);
    character->lockad0.unlock();
    return 1;
}
