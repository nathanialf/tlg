/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_command003e4440.h"
#include "tlg_game_links00aabe40.h"
#include "tlg_game_name.h"
#include "tlg_hks.h"

void FUN_00c91140(ArgumentReader00c8c290 *reader, Name *name); /* derived name */

/* derived names: a script function: for a holder of D_5829020's type and
 * two names that are not empty, links the first name to the second in the
 * holder's third table (+0x1160 of its links) and pushes 1; else 0 */
// NONMATCHING: 1 compile (round 1249C), in a mini with func_00503fb0.cpp and leaf_00c91140.cpp
// the frame and the code are the base's but for the names: the base keeps both indexes in registers
// across FUN_00ab2b50 (the table's set, by const reference). Round 1255C: the call is now the
// table's set<const Name &> (func_00ab2b50.cpp's instantiation); with that body in the module
// (c1255/pace90.sh) it is the only caller and is inlined (1075 bytes against 545): the base keeps it
// out of line, which needs its second caller, FUN_00aaba60 (977 bytes, a `pushfq` lock wait), in
// the module: waits on it.
int FUN_00aace90(lua_State *state)
{
    Object016b9108 *object = 0;
    ArgumentReader00c8c290 reader(state);
    FUN_00c8c290(&reader, &object);
    if (!object || !object->isKindOf(D_5829020))
        return 0;
    Holder00aabe40 *holder = static_cast<Holder00aabe40 *>(object);
    Name key;
    ArgumentReader00c8c290 second(state, 1);
    FUN_00c91140(&second, &key);
    if (!key.index)
        return 0;
    Name value;
    ArgumentReader00c8c290 third(state, 2);
    FUN_00c91140(&third, &value);
    if (!value.index)
        return 0;
    holder->links->table1160.set<const Name &>(key, key.index, value);
    pushNumber(state, 1.0f);
    return 1;
}
