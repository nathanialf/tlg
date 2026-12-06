/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_name.h"
#include "tlg_hks.h"
#include "tlg_hks_string.h"

/* derived names: a value and its name, an item of a group */
struct Item00afa170 { /* derived name */
    u32 value;        /* +0x0 */
    Name name;        /* +0x4 */
};

/* derived names: a named group of items; 40 bytes */
struct Group00afa170 {                 /* derived name */
    Name name;                         /* +0x0 */
    Array05943280<Item00afa170> items; /* +0x8 */
    u8 unknown20[0x8];
};

/* derived names: the groups */
struct Groups00afa170 { /* derived name */
    u8 unknown0[0x8];
    Array05943280<Group00afa170> groups; /* +0x8 */
};

extern Groups00afa170 *D_5830d18; /* derived name */

void FUN_00c89db0(lua_State *s, const char *k); /* derived name: lua_setfield(s, -2, k) */

/* derived name: a script function: a table of the groups, each a table of
 * its items' names by their values, under the group's name; one result */
int FUN_00afa170(lua_State *state)
{
    Array05943280<Group00afa170> &groups = D_5830d18->groups;
    FUN_00d91880(state, 0, groups.size());
    for (unsigned i = 0; i < groups.size(); ++i) {
        Group00afa170 &group = groups.at(i);
        FUN_00d91880(state, 0, group.items.size());
        for (unsigned j = 0; j < group.items.size(); ++j) {
            const Item00afa170 &item = group.items.at(j);
            pushNumber(state, static_cast<float>(item.value));
            pushString(state, item.name.string());
            setTable(state);
        }
        FUN_00c89db0(state, group.name.string());
    }
    return 1;
}
