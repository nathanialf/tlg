/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_argumentreader00c8c290.h"
#include "tlg_game_scriptcall00c89e80.h"
#include "tlg_game_scripteval00a2efa0.h"

/* derived names: what FUN_00a85560 (slot 3 of the class of
 * leaf_00311c20.cpp) hands FUN_00c89e80 with FUN_00a85720: the sender and
 * the owner, as FUN_00b75960's */
struct Call00a85720 : ScriptCall00c89e80 { /* derived name */
    Sender00b75960 *sender;                /* +0x10 */
    Owner00b75960 *owner;                  /* +0x18 */
    Event00b75960 *event;                  /* +0x20: not read by FUN_00a85720 */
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

void lua_settop(lua_State *L, int index); /* hks_lua_settop.cpp */

/* derived names: slot 3 of the class of leaf_00311c20.cpp (0x16b2898):
 * FUN_00b75960 for the owner's one script name: the script function of that
 * name run through FUN_00a85720 with the sender and the owner, under the
 * script functions' lock; the value it leaves on the stack's top read as an
 * int (3 when it gives 0) into the event's +0x24, and the stack's top put
 * back. An owner with no name gives 3. The first argument is not read. */
int FUN_00a85560(void *unknown, Sender00b75960 *sender, Owner00b75960 *owner,
                 Event00b75960 *event) /* derived name */
{
    if (owner->scriptName.index != 0) {
        D_5938c40->functions->mutex.lock();
        Call00a85720 call;
        call.state = D_5938c40->functions->state();
        call.arguments = 0;
        call.sender = sender;
        call.owner = owner;
        call.event = event;
        const int top = argumentCount(call.state);
        FUN_00c89e80(call.state, &owner->scriptName, FUN_00a85720, &call);
        ArgumentReader00c8c290 reader(call.state);
        reader.index = -1;
        int result = 0;
        FUN_00c8c570(&reader, &result, 0);
        if (result == 0)
            result = 3;
        event->index = result;
        lua_settop(call.state, top);
        D_5938c40->functions->mutex.unlock();
    } else {
        event->index = 3;
    }
    return 0;
}
