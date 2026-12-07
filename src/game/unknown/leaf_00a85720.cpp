/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_scriptcall00c89e80.h"

/* derived names: what FUN_00a85560 (slot 3 of the class of
 * leaf_00311c20.cpp) hands FUN_00c89e80 with FUN_00a85720: the sender and
 * the owner, as FUN_00b75960's */
struct Call00a85720 : ScriptCall00c89e80 { /* derived name */
    Sender00b75960 *sender;                /* +0x10 */
    Owner00b75960 *owner;                  /* +0x18 */
};

/* derived names: FUN_00b75ac0 without the "execScriptArg" name: when the
 * value below the arguments already pushed is a function, a table of the
 * sender's "entity", "ai2Ext" and "dt" and the owner's "userData" when it
 * has one is pushed and the function called with it; 1 when the call
 * succeeds, else its message logged twice and 0 */
int FUN_00a85720(ScriptCall00c89e80 *base) /* derived name */
{
    Call00a85720 *call = static_cast<Call00a85720 *>(base);
    lua_State *state = call->state;
    HksObject *function;
    if (indexToHksObjectUnchecked(state, -1 - call->arguments, &function))
        return 0;
    const int type = function->type & 0xf;
    if (type != 9 && type != 10)
        return 0;
    FUN_00d91880(state, 0, 0);
    FUN_013aacc0(state, D_15b8a71, sizeof D_15b8a71 - 1);
    FUN_00c89360(state, call->sender->entity);
    setTable(state);
    FUN_013aacc0(state, D_15ae1d3, sizeof D_15ae1d3 - 1);
    FUN_00c89360(state, call->sender->ai2Ext);
    setTable(state);
    FUN_013aacc0(state, D_15b3726, sizeof D_15b3726 - 1);
    pushNumber(state, call->sender->dt);
    setTable(state);
    if (call->owner->userData.index != 0) {
        FUN_013aacc0(state, D_14b310d, sizeof D_14b310d - 1);
        pushString(state, call->owner->userData.string());
        setTable(state);
    }
    if (FUN_00d95600(state, call->arguments + 1, -1, 0) == 0)
        return 1;
    logScriptError(state);
    logScriptError(state);
    return 0;
}
