/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_log.h"
#include "tlg_game_node.h"
#include "tlg_game_scripteval00a2efa0.h"
#include "tlg_hks.h"
#include "tlg_hks_string.h"

/* derived names: a mission's procedure, an object of the type D_581f8c0
 * points to, found by its name; it runs its script's functions by the names
 * it holds (+0x48 to +0x54) through FUN_008ee400 while its script at +0x28
 * is ready (bit 0 at +0x24). The four names are those of the script C
 * functions FUN_001db8b0 registers (lea at 0x1dde57 to 0x1ddec6) under the
 * script names "MissionProc_Restart", "MissionProc_Enter", "MissionProc_Action"
 * and "MissionProc_Leave" (their descriptions "MissionProc_Restart(state)"
 * and so on), which run the one each names. The classes are not traced. */
struct Script008e0cb0 { /* derived name */
    u8 unknown0[0x24];
    u8 flags24; /* +0x24: bit 0, ready */
};

struct MissionProc008e0cb0 : Object016b9108 /* derived name */
{
    u8 unknown24[4];
    Script008e0cb0 *script; /* +0x28 */
    u8 unknown30[4];
    int state34;    /* +0x34 */
    int unknown38;  /* +0x38: slot 9 runs the leave functions only while it is 0 */
    int registered; /* +0x3c: as Object016b0468's (tlg_game_object016b0468.h) */
    int unknown40;  /* +0x40: the action runs only while it is 0 */
    Name name44;    /* +0x44: run by slot 9 when the procedure is registered */
    Name restart;   /* +0x48 */
    Name enter;     /* +0x4c */
    Name action;    /* +0x50 */
    Name leave;     /* +0x54 */
    int unknown58;  /* +0x58: set, slot 9 leaves the state 1 and clears it */
    int acted5c;    /* +0x5c: set to 1 once its action ran */
};

extern const Type00503fb0 *D_581f8c0; /* derived name: the procedure's type */

/* derived name: runs the script function of a name on the object (the three
 * ints not traced) */
void FUN_008ee400(MissionProc008e0cb0 *proc, const char *function, int unknown1, int unknown2,
                  int unknown3);

/* derived name: the procedure's script is ready */
static inline bool isReady(const MissionProc008e0cb0 *proc)
{
    return proc->script && (proc->script->flags24 & 1);
}

/* derived name: the procedure the name names runs its restart function */
void FUN_008e0cb0(const Name &name) /* derived name */
{
    MissionProc008e0cb0 *proc = findNamed<MissionProc008e0cb0>(name, D_581f8c0);
    if (proc && isReady(proc) && proc->restart.index != 0)
        FUN_008ee400(proc, D_17ac870[proc->restart.index].string0, 1, 0, 0);
}

/* derived name: the procedure the name names, in the state 1, runs its enter
 * function; returns whether it ran */
int FUN_008e0d70(const Name &name) /* derived name */
{
    MissionProc008e0cb0 *proc = findNamed<MissionProc008e0cb0>(name, D_581f8c0);
    int ran = 0;
    if (proc && proc->state34 == 1 && isReady(proc)) {
        ran = proc->enter.index != 0;
        if (ran) {
            FUN_008ee400(proc, D_17ac870[proc->enter.index].string0, 1, 0, 0);
            return 1;
        }
    }
    return ran;
}

/* derived name: the procedure the name names runs its action function and
 * marks it run */
void FUN_008e0e60(const Name &name) /* derived name */
{
    MissionProc008e0cb0 *proc = findNamed<MissionProc008e0cb0>(name, D_581f8c0);
    if (proc && proc->unknown40 == 0 && isReady(proc) && proc->action.index != 0) {
        FUN_008ee400(proc, D_17ac870[proc->action.index].string0, 1, 1, 0);
        proc->acted5c = 1;
    }
}

/* derived name: the same with the third int 1, not marked */
void FUN_008e0f40(const Name &name) /* derived name */
{
    MissionProc008e0cb0 *proc = findNamed<MissionProc008e0cb0>(name, D_581f8c0);
    if (proc && proc->unknown40 == 0 && isReady(proc) && proc->action.index != 0)
        FUN_008ee400(proc, D_17ac870[proc->action.index].string0, 1, 1, 1);
}

extern const char D_159d402[]; /* "RemoveMSExt" */

/* derived names: slot 9 of the vtable at 0x16b0468 (its pointer at
 * 0x16b04c0), the class Object016b0468's: with +0x58 set, a procedure in
 * the state 1 runs its leave function and "RemoveMSExt" (unless +0x38 is
 * set) and goes to the state 2, and +0x58 is cleared; then a registered
 * procedure not in the state 1 runs the function of the name at +0x44 and
 * goes to the state 1 */
void FUN_008ee350(MissionProc008e0cb0 *proc) /* derived name */
{
    if (proc->unknown58) {
        if (proc->state34 == 1) {
            if (proc->unknown38 == 0) {
                if (proc->leave.index != 0)
                    FUN_008ee400(proc, D_17ac870[proc->leave.index].string0, 1, 0, 0);
                FUN_008ee400(proc, D_159d402, 0, 0, 0);
            }
            proc->state34 = 2;
        }
        proc->unknown58 = 0;
    }
    if (proc->registered && proc->state34 != 1) {
        if (proc->name44.index != 0)
            FUN_008ee400(proc, D_17ac870[proc->name44.index].string0, 0, 0, 0);
        proc->state34 = 1;
    }
}

extern const char D_15b37e6[]; /* "\nLUAERR: %s\n" */
extern const char D_15b37d4[]; /* "Lua unknown error" */

/* derived name: Lua's lua_pcall (FUN_00d95600, its body not written) */
int FUN_00d95600(lua_State *s, int nargs, int nresults, int errfunc);

/* derived name: whether the stack's top value is a function (tags 9 and
 * 10; false for an empty frame), as leaf_008bffb0.cpp has it */
static inline bool topIsFunction(lua_State *state)
{
    const HksObject *value = state->top - 1;
    if (!(value >= state->base))
        return false;
    const int type = value->type & 0xf;
    return type == 9 || type == 10;
}

/* derived name: Lua's lua_settop, as leaf_008bffb0.cpp has it: nil pushed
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

/* derived name: a failed call's message taken off the stack and logged
 * ("Lua unknown error" when it reads as no string) */
static inline void logError(lua_State *state)
{
    HksObject *value = state->top - 1;
    const char *error = value < state->base ? 0 : FUN_00db6b20(state, value, 0);
    pop(state, 1);
    FUN_00c831d0(state, D_15b37e6, error ? error : D_15b37d4);
}

/* derived names: under the script functions' lock, the script's global
 * function "MissionScriptEvent_State" (with unknown1; else
 * "MissionScriptEvent") called with the procedure's name (nil for none),
 * the function's name, the game's value at +0x19c and its edt and the
 * truth of unknown3; with unknown1 and unknown2 for three results, a
 * boolean (Lua's type 1) then two nils marking the action run (+0x40);
 * a failed call's message logged; the stack's top put back. Nothing is
 * done for no function. The thread is read without a test for none. */
// NONMATCHING: 190/246, 893 bytes as the base in a mini with leaf_00c831d0.cpp (round 1805E, 3 compiles;
// 909 single-unit with the log's unused first argument). Register allocation only: the base spills the
// frame's count right after its `shr` (0x8ee479) and gives the globals' value r15 and its tag r13d; here the
// count is stored in each arm of the event name's test and the tag takes r15d, the value r13. Then the
// procedure reloaded into rsi and copied to r13 in the base (0x8ee4f4, 0x8ee502), straight into r13 here, and
// the number pushes' game/top in rcx/rax (here rax/rdx). The globals read after the count gives the same
// output. Lead: the allocation order of the count, the tag and the value (greedy's priorities), or the module.
void FUN_008ee400(MissionProc008e0cb0 *proc, const char *function, int unknown1, int unknown2,
                  int unknown3)
{
    if (!function)
        return;
    D_5938c40->functions->mutex.lock();
    lua_State *state = D_5938c40->functions->thread->state;
    const int top = argumentCount(state);
    const HksObject globals = state->globalTable;
    if (unknown1)
        pushString(state, "MissionScriptEvent_State");
    else
        pushString(state, "MissionScriptEvent");
    const HksObject handler = FUN_00db8210(state, globals, state->top[-1]);
    HksObject *slot = state->top - 1;
    *slot = handler;
    state->top = slot + 1;
    if (topIsFunction(state)) {
        pushString(state, proc->name.string());
        pushString(state, function);
        const Object013b3a80 *game = D_5938c40;
        pushNumber(state, game->unknown19c);
        pushNumber(state, game->edt);
        pushBoolean(state, unknown3 != 0);
        if (unknown1 && unknown2) {
            if (FUN_00d95600(state, 5, 3, 0)) {
                logError(state);
            } else {
                const int first = scriptKind(typeAtUnchecked(state, -1));
                const int second = scriptKind(typeAtUnchecked(state, -2));
                const int third = scriptKind(typeAtUnchecked(state, -3));
                if (first == 1 && second == 0 && third == 0)
                    proc->unknown40 = 1;
            }
        } else if (FUN_00d95600(state, 5, 0, 0)) {
            logError(state);
        }
    }
    setTopAt(state, top);
    D_5938c40->functions->mutex.unlock();
}

/* derived name: the Name its argument's string makes (interned), the
 * string read through FUN_00e81bd0 */
static inline Name argumentName(lua_State *state, int argument)
{
    HashedString string;
    FUN_00e81bd0(&string, state, argument);
    return Name(string);
}

int FUN_008d5820(lua_State *state) /* derived name: "MissionProc_Restart" */
{
    FUN_008e0cb0(argumentName(state, 1));
    return 0;
}

int FUN_008d5970(lua_State *state) /* derived name: "MissionProc_Enter" */
{
    FUN_008e0d70(argumentName(state, 1));
    return 0;
}

int FUN_008d5ad0(lua_State *state) /* derived name: "MissionProc_Action" */
{
    FUN_008e0e60(argumentName(state, 1));
    return 0;
}

int FUN_008d5c40(lua_State *state) /* derived name: "MissionProc_Leave" */
{
    Name name = argumentName(state, 1);
    MissionProc008e0cb0 *proc = findNamed<MissionProc008e0cb0>(name, D_581f8c0);
    if (proc && proc->leave.index != 0)
        FUN_008ee400(proc, D_17ac870[proc->leave.index].string0, 1, 0, 0);
    return 0;
}
