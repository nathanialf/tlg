/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_scriptcode.h"
#include "tlg_hks.h"

/* derived names: the index of a constant in the function's constants (Lua's
 * addk): found in the function's table of constants, else pushed on its
 * stack of constants (the value nil for the nil constant, keyed by the
 * table itself, type 5) and its index, a number, set under it */
int FUN_00da9130(Object016bb0c0 *self, const HksObject *constant) /* derived name */
{
    ScriptFunction016bb0c0 *fs = self->functions.top;
    HksObject found = FUN_00d9bf30(static_cast<HksTable *>(fs->unknown10), constant);
    if ((found.type & 0xf) == 3)
        return found.value.boolean;
    int index;
    if ((constant->type & 0xf) == 5) {
        HksObject nil;
        nil.type = 0;
        index = fs->constants.push(nil);
    } else {
        index = fs->constants.push(*constant);
    }
    HksObject value;
    value.type = 3;
    value.value.integer = (u32)index;
    FUN_00d9c0e0(static_cast<HksTable *>(self->functions.top->unknown10), self->state, constant,
                 &value);
    return index;
}
