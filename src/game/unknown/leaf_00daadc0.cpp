/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_scriptcode.h"

/* derived name: the index of the nil constant, keyed by the function's
 * table (Lua's nilK, as sethvalue) */
static int nilConstant(CodeGen016bb0c0 *self)
{
    Constant016bb0c0 constant;
    constant.object = self->functions.top->unknown10;
    constant.type = 5;
    return FUN_00da9130(self, &constant);
}

/* derived name: the index of a boolean constant (Lua's boolK, as setbvalue) */
static int boolConstant(CodeGen016bb0c0 *self, int b)
{
    Constant016bb0c0 constant;
    constant.boolean = b;
    constant.type = 1;
    return FUN_00da9130(self, &constant);
}

/* derived names: an expression as an RK operand (Lua's luaK_exp2RK): nil,
 * true, false and numbers made constants while there are 256 or fewer, a
 * constant of an index that fits kept as one (the index with 0x100), else
 * the expression put in a register */
int FUN_00daadc0(CodeGen016bb0c0 *self, Expression016bb0c0 *e) /* derived name */
{
    if (e->trueJumps != e->falseJumps)
        FUN_00da8700(self, e);
    else
        FUN_00da7fc0(self, e);
    switch (e->kind) {
    case 1:
    case 2:
    case 3:
    case 5:
        if (self->functions.top->constants.count <= 0xff) {
            e->info = e->kind == 1   ? nilConstant(self)
                      : e->kind == 5 ? numberConstant(self, e->number)
                                     : boolConstant(self, e->kind == 2);
            e->kind = 4;
            return e->info | 0x100;
        }
        break;
    case 4:
        if (e->info <= 0xff)
            return e->info | 0x100;
        break;
    }
    return FUN_00da8700(self, e);
}
