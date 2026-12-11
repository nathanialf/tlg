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
// NONMATCHING: 106/213 at 778 bytes against 793 (round 1718E, 2 compiles, 2 diagnostics): every
// instruction to the seventh argument is the base's (the place's two floats travel as integers
// through Place016b4ce0's assignment, `vmovd edx, xmm0`). Left, from 0xb157d3: the base forms the
// name's entry offset twice from one zero-extended index (`mov r14, r12; shl r14, 5` for the string
// and the last release, `shl r12, 5` after the growth for the copy's `lock inc`) and spills the
// index around the growth as a qword (`mov [rbp-0x40], r14`); here one `shl` serves all three
// (Machine CSE merges the copy's with the string's, and GVN has made the release's address the
// copy's) and the index stays in r14d. Read: the base's release address is formed in its own block
// (`lock xadd [r14+rbx+0x10]`, folded), so it was not the copy's address in the IR: the copy
// constructor's increment was not in the function when the release's address was numbered. Next
// read: where the append is inlined (unit or link) for an array whose push is instantiated out of
// the unit.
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
