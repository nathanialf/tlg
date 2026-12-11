/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_treasure.h"

/* derived names: the script C function "Treasure_DbgFullOpen" (registered by
 * FUN_00a27090): the treasure state takes the system's count of treasures,
 * then the boy's six treasure names and Trico's one are added to the opened
 * names unless already there (each searched in line, then FUN_004cd930,
 * which searches again). Returns 0. */
static void open(Object016ce308 *state, const Name &name) /* derived name */
{
    if (state->treasures.indexOf(name) < 0)
        state->treasures.addUnique(name);
}

// NONMATCHING: 298/303 at 1099 bytes (single unit, round 798C): the base loads both globals first and walks the two
// chains interleaved (`mov rcx, [D_57c9390]; mov rax, [D_5827190]; mov rcx, [rcx+0x108]; mov eax, [rax+0x40]`), the
// build walks the state's chain whole first
int FUN_00a27400(lua_State *) /* derived name */
{
    Object016ce308 *state = D_57c9390->unknown108->PerpetualData.get();
    state->treasurePoint = D_5827190->treasures.size();
    open(state, Name("treasureId_boy00"));
    open(state, Name("treasureId_boy01"));
    open(state, Name("treasureId_boy02"));
    open(state, Name("treasureId_boy03"));
    open(state, Name("treasureId_boy04"));
    open(state, Name("treasureId_boy05"));
    open(state, Name("treasureId_trico00"));
    return 0;
}
