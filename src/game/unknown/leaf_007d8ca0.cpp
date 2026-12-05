/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_command003e4440.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b9108.h"
#include "tlg_hks.h"

void FUN_00c91140(ArgumentReader00c8c290 *reader, Name *name);               /* derived name */
void FUN_00b00a70(const Name &name, Array01343a80<Object016b9108 *> *found); /* derived name */

/* derived name: a script C function (its name not traced): every
 * Object016ceb40 named by its first argument (FUN_00b00a70), pushed as a
 * list, a table from 1; one result */
// NONMATCHING: 115/117, 437 bytes as the base (round 618D): the loop's preheader loads the list's block before
// the stack top in the base, the top first here (both hoisted); the TLS read is the linker's relaxation
// Tried (666C): the element read into a local before pushInteger (43/117, registers moved).
int FUN_007d8ca0(lua_State *state)
{
    Name name;
    ArgumentReader00c8c290 reader(state);
    FUN_00c91140(&reader, &name);
    Array01343a80<Object016b9108 *> objects;
    FUN_00b00a70(name, &objects);
    FUN_00d91880(state, 0, 0);
    for (unsigned i = 0; i < objects.size(); ++i) {
        pushInteger(state, i + 1);
        FUN_00c89360(state, objects.at(i));
        setTable(state);
    }
    return 1;
}
