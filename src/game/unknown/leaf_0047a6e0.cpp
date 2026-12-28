/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object0047dd90.h"
#include "tlg_game_scripteval00a2efa0.h"
#include "tlg_hks.h"
#include "tlg_hks_gc.h"
#include "tlg_hks_string.h"

int FUN_0047cbc0(lua_State *state); /* derived name: the script C function "compare" */

/* derived name: the table at the index written through the printer, its keys
 * put in order by the sort and the compare function at the two indices (not
 * written) */
void FUN_0047ce30(lua_State *state, int index, Object0047dd70 *printer, int keys, int sort,
                  int compare);

/* the script C function "Soldier_DebugLuaTableToString" (FUN_002212a0
 * registers it): the table that is its first argument written out as text,
 * its keys sorted by the script library's table.sort with the C function
 * "compare" (FUN_0047cbc0). One result, the text. */
int FUN_0047a6e0(lua_State *state) /* derived name */
{
    Object0047dd70 printer;
    const int top = argumentCount(state);
    getField(state, state->globalTable, "table");
    getField(state, state->top[-1], "sort");
    const int sort = argumentCount(state);
    hksi_hks_pushnamedcclosure(state, FUN_0047cbc0, "compare");
    const int compare = argumentCount(state);
    FUN_00d91880(state, 0, 0);
    FUN_0047ce30(state, 1, &printer, argumentCount(state), sort, compare);
    if (top >= 0)
        setTop(state, top);
    else
        state->top += top + 1;
    pushString(state, printer.buffer->FUN_0047ddb0());
    return 1;
}
