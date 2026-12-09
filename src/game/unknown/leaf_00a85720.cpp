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

/* derived name: Lua's lua_settop, as leaf_00b75960.cpp has it: nil pushed
 * up to the frame's base plus the index, which becomes the top; a negative
 * index counts from the top */
static inline void setTopAt(lua_State *state, int index)
{
    HksObject *top = state->top;
    if (index >= 0) {
        HksObject *newTop = state->base + index;
        for (; top < newTop; ++top)
            top->type = 0;
        state->top = newTop;
    } else {
        state->top = top + (index + 1);
    }
}

/* derived names: slot 3 of the class of leaf_00311c20.cpp (0x16b2898):
 * FUN_00b75960 for the owner's one script name: the script function of that
 * name run through FUN_00a85720 with the sender and the owner, under the
 * script functions' lock; the value it leaves on the stack's top read as an
 * int (3 when it gives 0) into the event's +0x24, and the stack's top put
 * back. An owner with no name gives 3. The first argument is not read. */
// NONMATCHING: 98/109, 418 bytes for 419 single-unit (round 1585C, 2 compiles): every instruction the
// base's to the settop's arms; the base stores the new top in each arm (0xa8568f, 0xa856b3) and joins at
// the unlock, this build moves the negative arm's value into the positive's register and stores once at
// the join: FUN_00b75960's residual (leaf_00b75960.cpp). The top read in each arm instead of before the
// test gives the same bytes.
// Round 1684E (1 compile, taken back): the settop as a member of the call record in Lua's own form
// (`while (state->top < state->base + index) (state->top++)->type = 0;`, the state read through the
// record in each arm) keeps a store in each arm, as the base, but the loop then reloads the record's
// state after every nil (a pointer store may alias it): 65/119 at 455 bytes. Reading for the next
// attempt: the base's negative arm is `add rcx, rdx; mov [rax+0x48], rcx`, not the folded
// `add [rax+0x48], rcx` of func_008ed750.cpp's form, so at selection the top's LOAD stood before the
// branch while the two stores still had two addresses (two GEPs neither dominating the other; one
// GEP and InstCombine merges the stores, as here). So the state and the top were read in each arm in
// the unit's IR and hoisted late (SimplifyCFG's HoistThenElseCodeToIf needs both arms with a single
// predecessor: not while the positive arm begins at an unrotated loop's header), after the last
// InstCombine that could merge. The source that delays that hoist is not found.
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
        setTopAt(call.state, top);
        D_5938c40->functions->mutex.unlock();
    } else {
        event->index = 3;
    }
    return 0;
}
