/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_name.h"
#include "tlg_game_object016b4ce0.h"
#include "tlg_hks.h"
#include "tlg_libc.h"

/* derived names: the body of the script function "Guide_SetButtonData"
 * (FUN_008759a0 hands it the guide and the state; its description
 * "Guide_SetButtonData(name,uv,uv,x,y)"): a record of the button the first
 * argument's string names (interned as a copy; a null or empty string names
 * nothing), the two pairs of texture coordinates and the place the next six
 * arguments give (0 for one past the frame's top) and the name's string,
 * appended to the guide's records at +0xa0 */
void FUN_00b15640(Object016b4ce0 *self, lua_State *state) /* derived name */
{
    RecordA0016b4ce0 record;
    const char *string = 0;
    if (state->base < state->top)
        string = FUN_00db6b20(state, state->base, 0);
    record.name = Name(Name::intern(string));
    record.uv0.x = toNumber(state, 2);
    record.uv0.y = toNumber(state, 3);
    record.uv1.x = toNumber(state, 4);
    record.uv1.y = toNumber(state, 5);
    record.place.x = toNumber(state, 6);
    record.place.y = toNumber(state, 7);
    record.string = record.name.string();
    self->recordsA0.pushOwned(record);
}
