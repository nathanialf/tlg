/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_command003e4440.h"
#include "tlg_game_links00aabe40.h"
#include "tlg_game_name.h"
#include "tlg_hks.h"

void FUN_00c91140(ArgumentReader00c8c290 *reader, Name *name); /* derived name */

/* derived names: a script function: for a holder of D_5829020's type and
 * two names that are not empty, links the first name to the second in the
 * holder's third table (+0x1160 of its links) and pushes 1; else 0 */
// NONMATCHING: 545 bytes for 545, 112/121 (round 2170S, FUN_00ab2b50 a call now that FUN_00aaba60 is written): left,
// the value's release (`mov rax, r15; shl rax, 5` at 0xaad028) after pushNumber's stores, here before them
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
    holder->links->table1160.setCopy<const Name &>(key, key.index, value);
    pushNumber(state, 1.0f);
    return 1;
}
