/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"

#include "tlg_game_log.h"
#include "tlg_game_mutex.h"
#include "tlg_game_name.h"
#include "tlg_game_object01388080.h"
#include "tlg_game_object016b9108.h"
#include "tlg_hks.h"
#include "tlg_hks_string.h"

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

/* derived names: what FUN_00c89e80 hands the function it is given: the
 * state it runs on and an int FUN_00c89e80 sets to 1 before the call
 * (0xc8a52b); the callers' own arguments follow (here, and FUN_00a85560's) */
struct ScriptCall00c89e80 { /* derived name */
    lua_State *state;       /* +0x0 */
    /* +0x8: the arguments already pushed over the function (FUN_00b75ac0
     * finds the function below them and calls it with one more) */
    int arguments; /* derived name */
};

/* derived name: the script function a name stands for, looked up on the
 * state, and the given function run with the call's record */
void FUN_00c89e80(lua_State *state, const Name *name, int (*function)(ScriptCall00c89e80 *),
                  ScriptCall00c89e80 *call);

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

/* derived names: the second argument: the time step and the two objects
 * FUN_00b75ac0 hands the script as "dt", "entity" and "ai2Ext" */
struct Sender00b75960 { /* derived name */
    u8 unknown0[0xc];
    float dt; /* +0xc */
    u8 unknown10[0xe0];
    Object016b9108 *entity; /* +0xf0 */
    Object016b9108 *ai2Ext; /* +0xf8 */
};

/* derived names: the third argument, an object of the root class: the name
 * handed to the script as "userData" (+0x2c), the names one of which the
 * event picks (+0x44) and the "execScriptArg" one (+0x54, read through a
 * copy); and the fourth, as far as the index at +0x24 of the name it picks */
struct Owner00b75960 : Object016b9108 { /* derived name */
    u8 unknown24[0x8];
    Name userData; /* +0x2c */
    u8 unknown30[0x14];
    Name names[4];     /* +0x44; its extent not traced past the "execScriptArg" name */
    Name argumentName; /* +0x54 */

    Name scriptArgument() const /* derived name */
    {
        return argumentName;
    }
};

struct Event00b75960 { /* derived name */
    u8 unknown0[0x24];
    int index; /* +0x24 */
};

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

extern const char D_15b8a71[7];  /* "entity" */
extern const char D_15ae1d3[7];  /* "ai2Ext" */
extern const char D_15b3726[3];  /* "dt" */
extern const char D_14b310d[9];  /* "userData" */
extern const char D_15ae1da[14]; /* "execScriptArg" */
extern const char D_15b37e6[];   /* "\nLUAERR: %s\n" */
extern const char D_15b37d4[];   /* "Lua unknown error" */

/* derived name: Lua's lua_pcall (FUN_00d95600, its body not written) */
int FUN_00d95600(lua_State *s, int nargs, int nresults, int errfunc);

/* derived name: a failed call's message taken off the stack and logged as
 * the script's ("Lua unknown error" when it reads as no string) */
static inline void logScriptError(lua_State *state)
{
    const char *error = stringAtUnchecked(state, -1);
    pop(state, 1);
    FUN_00c831d0(state, D_15b37e6, error ? error : D_15b37d4);
}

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
