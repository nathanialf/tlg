/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_command003e4440.h"

/* derived names: the records in the array of pointers at +0x98 of the
 * object the pointer at 0x5938c40 holds (the pad records of
 * leaf_00c87690.cpp, by the same index), as this unit reaches them: a view
 * of that object, to be named in its header */
struct Member05938c40_98; /* derived name */

struct Members00c87390 { /* derived name */
    u8 unknown0[0x98];
    Member05938c40_98 *members[1]; /* +0x98 */
};

extern Type00503fb0 *D_58b6fc8; /* derived name: the type of the two objects handed on */

void FUN_00c66b10(Member05938c40_98 *member, Object016b9108 *first, Object016b9108 *second,
                  float value); /* derived name */

/* derived names: a script C function of exactly four arguments: the
 * first's number as an int selects the record, the second and the third
 * are read as objects (FUN_00c8c290) and handed on when they are of the
 * type at 0x58b6fc8 (null otherwise), with the fourth's number; it returns
 * 0 */
int FUN_00c87390(lua_State *state) /* derived name */
{
    if (argumentCount(state) == 4) {
        int index = toNumber(state, 1);
        Object016b9108 *first = 0;
        Object016b9108 *second = 0;
        ArgumentReader00c8c290 firstReader(state, 1);
        FUN_00c8c290(&firstReader, &first);
        ArgumentReader00c8c290 secondReader(state, 2);
        FUN_00c8c290(&secondReader, &second);
        float value = toNumber(state, 4);
        FUN_00c66b10(reinterpret_cast<Members00c87390 *>(D_5938c40)->members[index],
                     first && first->isKindOf(D_58b6fc8) ? first : 0,
                     second && second->isKindOf(D_58b6fc8) ? second : 0, value);
    }
    return 0;
}
