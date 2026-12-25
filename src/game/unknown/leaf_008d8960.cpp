/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b02e0.h"
#include "tlg_hks.h"
#include "tlg_hks_string.h"
#include "tlg_libc.h"

/* derived name: the list a record's path names read in (not traced;
 * leaf_008e08e0.cpp) */
void FUN_008d8ed0(char *path, Object016b02e0::List *list);

/* the script C function "MSC_EG_Tick2" (FUN_001db8b0 registers it): the
 * objects of the group "G_EG", read in (FUN_008d8ed0), pushed as a new table
 * of their names' strings (nil for a name without one) from index 1 on;
 * returns 1 (the table). The index counts unsigned (`cmp r12d, ecx; jb`,
 * 0x8d8aa5) and at() takes it as an int (`movsxd rdx, ecx`, 0x8d8a17). The C
 * function's own name is unknown. */
// NONMATCHING: the base holds the list's destructor in line (0x8d8aae to 0x8d8b9f) where the build
// calls 0x134f620 (FUN_008e08e0's open class, the containers' members); the count kept in a register
// for it (0x8d8a9f) follows
int FUN_008d8960(lua_State *state) /* derived name */
{
    Object016b02e0::List list;
    char path[128];
    strcpy(path, "G_EG");
    FUN_008d8ed0(path, &list);
    FUN_00d91880(state, list.size(), 0);
    for (unsigned i = 0; i < list.size(); ++i) {
        pushInteger(state, i + 1);
        pushString(state, list.at(i).get()->name.string());
        setTable(state);
    }
    return 1;
}

/* the script C function "MSC_EG_Tick2_Reset" (FUN_001db8b0 registers it):
 * the same for the group "G_EG_RESET". The C function's own name is
 * unknown. */
// NONMATCHING: as FUN_008d8960 (the destructor from 0x8d8d2e on, the count at 0x8d8d1f)
int FUN_008d8bd0(lua_State *state) /* derived name */
{
    Object016b02e0::List list;
    char path[128];
    strcpy(path, "G_EG_RESET");
    FUN_008d8ed0(path, &list);
    FUN_00d91880(state, list.size(), 0);
    for (unsigned i = 0; i < list.size(); ++i) {
        pushInteger(state, i + 1);
        pushString(state, list.at(i).get()->name.string());
        setTable(state);
    }
    return 1;
}
