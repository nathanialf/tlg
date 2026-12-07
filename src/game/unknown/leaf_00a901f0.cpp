/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_command003e4440.h"
#include "tlg_game_named008eba90.h"
#include "tlg_game_object016b9108.h"
#include "tlg_hks.h"
#include "tlg_hks_string.h"

/* each name of the list pushed as a key (nil for a name with no string)
 * set to 1 in the table under them */
static inline void setNames(lua_State *state, const Array05943280<Name> &names) /* derived name */
{
    for (unsigned i = 0; i < names.size(); ++i) {
        pushString(state, names.at(i).string());
        pushNumber(state, 1.0f);
        setTable(state);
    }
}

/* derived name: a script C function: for an object of the type D_5814678
 * points to (first argument), a table pushed with room for the names of
 * its four lists, each name a key set to 1; 1 returned, 0 without the
 * object */
int FUN_00a901f0(lua_State *state)
{
    Object016b9108 *argument = 0;
    ArgumentReader00c8c290 reader(state);
    FUN_00c8c290(&reader, &argument);
    if (!argument || !argument->isKindOf(D_5814678))
        return 0;
    Named008eba90 *object = static_cast<Named008eba90 *>(argument);
    FUN_00d91880(state, 0,
                 object->names28f8.size() + object->names2910.size() + object->names2928.size() +
                     object->names2940.size());
    setNames(state, object->names28f8);
    setNames(state, object->names2910);
    setNames(state, object->names2928);
    setNames(state, object->names2940);
    return 1;
}
