/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_command003e4440.h"
#include "tlg_game_name.h"
#include "tlg_game_object016a88c8.h"
#include "tlg_game_registry00cb8240.h"

extern Type00503fb0 *D_57ce900; /* derived name: the type registered as "CondorCmnPath" */

/* derived names: reads the argument of a reader as a list of Names into the
 * array (leaf_00a9a4b0.cpp); its body is a draft (leaf_01348360.cpp) */
void FUN_01348360(ArgumentReader00c8c290 *reader, lua_State *state, Array05943280<Name> *names,
                  int index, int unknown14, int unknown18);

/* derived name: a script C function: the first "CondorCmnPathTool" there is
 * takes the list of names the first argument holds: when its selected path
 * (+0x3c) names a "CondorCmnPath" and its flag 2 at +0x28 is clear, its two
 * blocks of records are made again (64 and 2 for each name), the names
 * copied to +0x78, the flag set and +0x90 cleared; no results. */
int FUN_00358220(lua_State *state) /* derived name */
{
    Array01343a80<Object016b9108 *> objects(2);
    if (FUN_00cb8240(D_57cebe8, &objects)) {
        Array01343a80<Name> names(0x40);
        ArgumentReader00c8c290 reader(state, 0, 2, 0);
        FUN_01348360(&reader, state, &names, reader.index, reader.unknown14, 0);
        Object016b9108 *first = objects.at(0);
        Object016a88c8 *tool = first ? Object016a88c8::cast(first) : 0;
        if (findNamedOf<Object016b9108>(tool->name3c, D_57ce900) && !(tool->unknown28 & 2)) {
            tool->releaseEntries();
            tool->entries68 = new Member013455b0[names.size() * 64];
            tool->entries70 = new Member013455b0[names.size() * 2];
            tool->names78 = names;
            tool->unknown28 |= 2;
            tool->unknown90 = 0;
        }
    }
    return 0;
}
