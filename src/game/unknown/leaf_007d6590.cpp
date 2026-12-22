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
 * lock (FUN_00725050), each node's kind kept from its own test and its
 * choice made for the call (0x7d68d2 to 0x7d68e1); returns 1. */
int FUN_007d6590(lua_State *state) /* derived name */
{
    Object016b9108 *object = 0;
    ArgumentReader00c8c290 reader(state);
    FUN_00c8c290(&reader, &object);
    if (!object || !isA(object, D_5814e08))
        return 0;
    Character00724ca0 *character = castCharacter(object);

    Object016b9108 *firstArgument = 0;
    ArgumentReader00c8c290 firstReader(state, 1);
    FUN_00c8c290(&firstReader, &firstArgument);
    Object016b9108 *first = firstArgument;
    if (!first || !isA(first, D_5939080))
        return 0;
    const bool isFirstNode = isA(first, D_5939080);

    Object016b9108 *secondArgument = 0;
    ArgumentReader00c8c290 secondReader(state, 2);
    FUN_00c8c290(&secondReader, &secondArgument);
    Object016b9108 *second = secondArgument;
    if (!second || !isA(second, D_5939080))
        return 0;
    const bool isSecondNode = isA(second, D_5939080);

    character->lockad0.lock();
    FUN_00725050(character, isFirstNode ? static_cast<Object016b85e0 *>(first) : 0,
                 isSecondNode ? static_cast<Object016b85e0 *>(second) : 0);
    character->lockad0.unlock();
    return 1;
}
