/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_scriptcode.h"

/* derived names: the value of a key in a table (as Lua's luaH_get, the
 * value returned by value), and a key set to a value (as luaH_set and
 * setobj) */
Constant016bb0c0 FUN_00d9bf30(void *table, const Constant016bb0c0 *key);
void FUN_00d9c0e0(void *table, HksState00dd1740 *state, const Constant016bb0c0 *key,
                  const Constant016bb0c0 *value);

/* derived names: the index of a constant in the function's constants (Lua's
 * addk): found in the function's table of constants, else pushed on its
 * stack of constants (the value nil for the nil constant, keyed by the
 * table itself, type 5) and its index, a number, set under it */
// NONMATCHING: the base tests the found type in 32 bits (`cmp eax, 3`; here the and and compare widen
// to the returned word) and increments the count once after the two pushes meet (`lea eax, [rbx + 1]`,
// the index the old count); here each push keeps its increment and the index is a phi less one
int FUN_00da9130(CodeGen016bb0c0 *self, const Constant016bb0c0 *constant) /* derived name */
{
    ScriptFunction016bb0c0 *fs = self->functions.top;
    Constant016bb0c0 found = FUN_00d9bf30(fs->unknown10, constant);
    if ((found.type & 0xf) == 3)
        return (int)found.integer;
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
    FUN_00d9c0e0(self->functions.top->unknown10, self->state, constant, &value);
    return index;
}
