/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_scriptcode.h"
#include "tlg_hks.h"

/* derived names: the index of a constant in the function's constants (Lua's
 * addk): found in the function's table of constants, else pushed on its
 * stack of constants (the value nil for the nil constant, keyed by the
 * table itself, type 5) and its index, a number, set under it */
// NONMATCHING: 91/96 (432 bytes for 433): the base's index is the count read before its increment
// (`mov ebx, [count]; lea eax, [rbx + 1]; mov [count], eax; mov eax, ebx` 0xda9287, one copy after the
// two pushes meet); here the index is a phi of the two new counts less one (`inc; store; dec`): each
// inlined push keeps its increment and the adds have two uses (the store and the phi), so instcombine
// does not fold them through the phi. Round 1776S (2 compiles): `count - 1` written in each arm is sunk
// to the join by the first SimplifyCFG, before the pushes are inlined (the same code); one push after
// the two stores is not inlined at all (349 bytes; the base has the push's start in each arm, 0xda9180
// and 0xda91da). Lead: the fold happens inside each arm before the join, so `count - 1` is inside an
// inlined callee called in both arms (a push that returns the index of what it pushed: (old + 1) - 1
// folds there, the join is a phi of the two old counts and the tails merge). A model question for the
// stack (a method returning the index); and the unit casts Constant016bb0c0 to HksObject (two models of
// the value), so it is not a row as it stands (the found type's 32-bit test is the base's since the
// lookup is declared with its definition's HksObject, round 1232D)
int FUN_00da9130(Object016bb0c0 *self, const Constant016bb0c0 *constant) /* derived name */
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
    FUN_00d9c0e0(static_cast<HksTable *>(self->functions.top->unknown10), self->state,
                 reinterpret_cast<const HksObject *>(constant),
                 reinterpret_cast<const HksObject *>(&value));
    return index;
}
