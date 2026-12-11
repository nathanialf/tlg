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

/* the script VM's thread the game's functions run on and the script
 * functions' registry (+0x40 of the game), as leaf_00ad11a0.cpp has them */
struct ScriptThread00ad4580 { /* derived name */
    u8 unknown0[0x8];
    lua_State *state; /* +0x8 */
};

struct ScriptFunctions05938c40 { /* derived name */
    u8 unknown0[0x8];
    Mutex013847e0 mutex;          /* +0x8 */
    ScriptThread00ad4580 *thread; /* +0x20 */

    lua_State *state() const /* derived name */
    {
        return thread ? thread->state : 0;
    }
};

int FUN_00b75ac0(ScriptCall00c89e80 *call); /* derived name */

/* derived name: Lua's lua_settop, as leaf_00ad11a0.cpp has it: nil pushed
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

struct Call00b75960 : ScriptCall00c89e80 { /* derived name */
    Sender00b75960 *sender;                /* +0x10 */
    Owner00b75960 *owner;                  /* +0x18 */
    Event00b75960 *event;                  /* +0x20 */
};

/* derived names: when the owner's name for the event is not the empty one,
 * the script function of that name is run through FUN_00b75ac0 with the
 * three arguments, under the script functions' lock, and the stack's top put
 * back to where it was. The first argument is not read. */
// NONMATCHING: 83/92 at 344/345 bytes in a mini with func_00503fb0.cpp and leaf_00c831d0.cpp (round 1096D,
// 3 compiles): FUN_00b75ac0 is now defined here (its address a direct lea, as the base). Left: the settop's
// store, which the base makes in each arm (0xb75a4f, 0xb75a69) with the top loaded once before the `js`
// (between the test and the branch: BranchFolder's common-code hoist of a load each arm begins with), where
// this build loads it once and stores a phi at the join. func_008ed750.cpp's form (the top read in each
// arm, the negative arm `state->top += index + 1`) keeps the two stores but loads in the positive arm only
// and folds the negative one into `add [rax+0x48], rcx`; reading the top first in the positive arm gives
// this form again. Lead: two arms that each begin with the same machine load of the top, not folded and
// not hoisted in IR (SimplifyCFG's HoistThenElseCodeToIf), so the stores' addresses stay two GEPs.
// Round 1101D (1 compile): each arm ending with its own store, unlock and return (the early test a
// `return 0` first) keeps a store in each arm with the top loaded once before the `js`, as the base, but
// the unlock's first three instructions stay in the positive arm (tail merged only from its `cmp`):
// 61/95, 359 bytes. InstCombine's SimplifyStoreAtEndOfBlock merges the stores only into a join of exactly
// two predecessors.
// Round 1715E (read, no compile): the lead above is refuted for BranchFolder: its hoist goes BEFORE a
// flag-setting instruction that precedes the branch (BranchFolding.cpp findHoistingInsertPosAndDeps,
// :1638-1672), and the base has the load between the `test` and the `js` (0xb75a29), which is the
// scheduler's order of an entry-block load. So the top's load is in the entry block in the IR and the
// two stores are unmerged there: the link's last SimplifyCFG (PassManagerBuilder.cpp
// addLateLTOOptimizationPasses) runs after the last InstCombine, so a load that both arms begin with
// only at the link stage would be hoisted there with the stores left apart; no source form that keeps
// the arms' first instructions different through the unit stage was found.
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
        setTopAt(call.state, top);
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
