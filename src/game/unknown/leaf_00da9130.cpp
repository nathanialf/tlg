/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_scriptcode.h"
#include "tlg_hks.h"

/* derived names: the index of a constant in the function's constants (Lua's
 * addk): found in the function's table of constants, else pushed on its
 * stack of constants (the value nil for the nil constant, keyed by the
 * table itself, type 5) and its index, a number, set under it */
// NONMATCHING: 91/96 (432 bytes for 433): the base increments the count once after the two pushes
// meet (`lea eax, [rbx + 1]`, the index the old count); here each push keeps its increment and the
// index is a phi less one (the found type's 32-bit test is the base's since the lookup is declared
// with its definition's HksObject, round 1232D)
int FUN_00da9130(CodeGen016bb0c0 *self, const Constant016bb0c0 *constant) /* derived name */
{
    ScriptFunction016bb0c0 *fs = self->functions.top;
    HksObject found = FUN_00d9bf30(static_cast<HksTable *>(fs->unknown10),
                                   reinterpret_cast<const HksObject *>(constant));
    if ((found.type & 0xf) == 3)
        return found.value.boolean;
    if ((constant->type & 0xf) == 5) {
        fs->constants.free->type = 0;
        fs->constants.push();
    } else {
        fs->constants.push(*constant);
    }
    int index = fs->constants.count - 1;
    Constant016bb0c0 value;
    value.type = 3;
    value.integer = (u32)index;
    FUN_00d9c0e0(static_cast<HksTable *>(self->functions.top->unknown10),
                 reinterpret_cast<lua_State *>(self->state),
                 reinterpret_cast<const HksObject *>(constant),
                 reinterpret_cast<const HksObject *>(&value));
    return index;
}
