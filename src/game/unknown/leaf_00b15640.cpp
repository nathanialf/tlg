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
// NONMATCHING: 753 bytes of 793, 115 of 213 instructions aligned (a mini of 821 units, round 2428E). The append is
// a call at the unit stage and comes in line at the link, as the release's address of its own shows (0xb1592b,
// `lock xadd [r14+rbx+0x10]` beside the copy's `lock inc [r12+rbx+0x10]` at 0xb158db). Left: the base copies the
// record a member at a time (0xb158ea to 0xb1591f: each coordinate alone, the padding at +0x1c never) and has no
// stack guard; here the plain members go over as one block of 36 bytes, which keeps the record in the frame. With
// Place016b4ce0 copied a coordinate at a time by a constructor of its own the block and the guard are gone (764
// bytes, 124 of 213), but the first two pairs travel as integers, where the base keeps them in xmm registers and
// the frame (0xb156e8 to 0xb1577f) and only the place as integers (0xb157b3, 0xb157ce)
void FUN_00b15640(Object016b4ce0 *self, lua_State *state) /* derived name */
{
    const char *string = 0;
    if (state->base < state->top)
        string = FUN_00db6b20(state, state->base, 0);
    RecordA0016b4ce0 record;
    record.name = Name(Name::intern(string));
    record.uv0.x = toNumber(state, 2);
    record.uv0.y = toNumber(state, 3);
    record.uv1.x = toNumber(state, 4);
    record.uv1.y = toNumber(state, 5);
    const Place016b4ce0 place = {toNumber(state, 6), toNumber(state, 7)};
    record.place = place;
    record.string = record.name.string();
    self->recordsA0.pushOwned(record);
}
