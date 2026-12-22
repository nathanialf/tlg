/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"

#include "tlg_game_log.h"
#include "tlg_game_mutex.h"
#include "tlg_game_name.h"
#include "tlg_game_object01388080.h"
#include "tlg_game_object016b9108.h"
#include "tlg_hks.h"
#include "tlg_hks_string.h"
#include "tlg_game_scriptcall00c89e80.h"

int FUN_00b75ac0(ScriptCall00c89e80 *call); /* derived name */

void lua_settop(lua_State *L, int index); /* hks_lua_settop.cpp */

struct Call00b75960 : ScriptCall00c89e80 { /* derived name */
    Sender00b75960 *sender;                /* +0x10 */
    Owner00b75960 *owner;                  /* +0x18 */
    Event00b75960 *event;                  /* +0x20 */
};

/* derived names: when the owner's name for the event is not the empty one,
 * the script function of that name is run through FUN_00b75ac0 with the
 * three arguments, under the script functions' lock, and the stack's top put
 * back to where it was. The first argument is not read. */
int FUN_00b75960(void *unknown, Sender00b75960 *sender, Owner00b75960 *owner,
                 Event00b75960 *event) /* derived name */
{
    if (owner->names[event->index].index != 0) {
        D_5938c40->functions->mutex.lock();
        Call00b75960 call;
        call.state = D_5938c40->functions->state();
        call.arguments = 0;
        call.sender = sender;
        call.owner = owner;
        call.event = event;
        const int top = argumentCount(call.state);
        FUN_00c89e80(call.state, &owner->names[event->index], FUN_00b75ac0, &call);
        lua_settop(call.state, top);
        D_5938c40->functions->mutex.unlock();
    }
    return 0;
}

extern Type00503fb0
    *D_5828f68; /* derived name: the type whose owners hand the script "execScriptArg" */

extern const char D_15ae1da[14]; /* "execScriptArg" */

/* derived names: what FUN_00b75960 has FUN_00c89e80 run: when the value
 * below the arguments already pushed is a function, a table of the sender's
 * "entity", "ai2Ext" and "dt", the owner's "userData" when it has one, and
 * its "execScriptArg" name when it is of the type at 0x5828f68 and the name
 * is not the empty one, is pushed and the function called with it; 1 when
 * the call succeeds, else its message logged (twice: the second pop takes
 * the value under it) and 0 */
int FUN_00b75ac0(ScriptCall00c89e80 *base) /* derived name */
{
    Call00b75960 *call = static_cast<Call00b75960 *>(base);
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
    Owner00b75960 *owner = call->owner;
    if (owner->isKindOf(D_5828f68) && owner->scriptArgument().index != 0) {
        FUN_013aacc0(state, D_15ae1da, sizeof D_15ae1da - 1);
        pushString(state, owner->scriptArgument().string());
        setTable(state);
    }
    if (FUN_00d95600(state, call->arguments + 1, -1, 0) == 0)
        return 1;
    logScriptError(state);
    logScriptError(state);
    return 0;
}
