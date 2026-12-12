/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_game_log.h"
#include "tlg_game_mutex.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b0448.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_vector.h"
#include "tlg_hks.h"
#include "tlg_hks_string.h"
#include "tlg_libc.h"

/* derived names: one unit: the class whose vtable is at 0x16b0448 (its constructor FUN_008e45b0 and
 * destructor FUN_008e4880) and its script C functions, from 0x8e45b0 to its static initializer
 * FUN_008ed750 (round 605E). The pointer at 0x581f740 to the one object is this unit's own static:
 * the constructor sets it and the destructor clears it, and every function of the executable that
 * reads it lies in this range (44, 0x8e45b0 to 0x8ec4e0); the unit's .bss holds it next to
 * D_581f748. */
static Object016b0448 *D_581f740;

extern Name D_581f748; /* defined with the static initializer, below */

/* FUN_008e45b0 (called by FUN_008d19c0): the object made the one the
 * pointer at 0x581f740 holds, then its settings given their first values.
 * NONMATCHING: 142/154, 708 bytes as the base. (a) The four names' zero is
 * stored after the first array's (`vmovups [rbx+0x68]` before `[rbx+0x10]`):
 * MemCpyOpt merges the names' four stores into a memset placed where its scan
 * stops, past the array constructor's own memset (MemCpyOptimizer.cpp,
 * tryMergingIntoMemset, IRBuilder at BI). (b) fadeIn and fadeOut are stored
 * as one 64-bit constant where the base stores the three fades apart. */
Object016b0448::Object016b0448()
{
    D_581f740 = this;
    unknown8 = 0;
    callTop = 0;
    callArguments = 0;
    unknownd0 = 0;
    gameDelta = 0.0f;
    gameSpeedFade[0] = 0.0f;
    gameSpeedFade[1] = 0.0f;
    patSpeedFade[0] = 0.0f;
    patSpeedFade[1] = 0.0f;
    fadeIn = 3.0f;
    fadeOut = 1.5f;
    fadeStay = 0.2f;
    previousStage = D_581f748;
    currentStage = D_581f748;
    previousState = D_581f748;
    currentState = D_581f748;
    contEnable = 1;
    unknown24 = 0;
    needStageChangeProc = 0;
    flagGameover = 0;
    stepRestart = 0;
    unknown34 = -1;
    unknown38 = -1;
    skipMS = 0;
    propsMode = 0;
    unknown64 = 5;
    unknownd4 = 1;
}

/* FUN_008e4880 (slot 0; FUN_008e4cb0, slot 1, the deleting one): the pointer
 * at 0x581f740 cleared, then the members destroyed last first */
Object016b0448::~Object016b0448()
{
    D_581f740 = 0;
}

/* derived names: the script C function named "MSC_SetFadeIn" by its
 * parameter-count message (with the wrong count it formats that message into
 * a local buffer that nothing reads): stores its first argument's number (0
 * without one) in fadeIn of the object the pointer at 0x581f740 holds;
 * returns 0 (no results). The C function's own name is unknown. */
int FUN_008e52d0(lua_State *state) /* derived name */
{
    int count = ((char *)state->top - (char *)state->base) / sizeof(HksObject);
    if (count != 1) {
        char message[128];
        sprintf(message, "%s needs %d parameters", "MSC_SetFadeIn", 1);
    }
    D_581f740->fadeIn = toNumber(state, 1);
    return 0;
}

/* derived names: the script C function registered under "MSC_GetFadeIn" (through
 * FUN_00c87e30 with the description "MSC_GetFadeIn()"): with any argument it formats
 * the parameter-count message into a local buffer that nothing reads, then
 * pushes the float at +0x44 of the object the pointer at 0x581f740 holds as a number and returns 1 (one result). The C function's own
 * name is unknown. */
int FUN_008e5370(lua_State *state) /* derived name */
{
    int count = ((char *)state->top - (char *)state->base) / sizeof(HksObject);
    if (count != 0) {
        char message[128];
        sprintf(message, "%s needs %d parameters", "MSC_GetFadeIn", 0);
    }
    HksObject *top = state->top;
    top->value.number = D_581f740->fadeIn;
    top->type = 3;
    state->top = top + 1;
    return 1;
}

/* derived names: the script C function named "MSC_SetFadeOut" by its
 * parameter-count message (with the wrong count it formats that message into
 * a local buffer that nothing reads): stores its first argument's number (0
 * without one) in fadeOut of the object the pointer at 0x581f740 holds;
 * returns 0 (no results). The C function's own name is unknown. */
int FUN_008e5400(lua_State *state) /* derived name */
{
    int count = ((char *)state->top - (char *)state->base) / sizeof(HksObject);
    if (count != 1) {
        char message[128];
        sprintf(message, "%s needs %d parameters", "MSC_SetFadeOut", 1);
    }
    D_581f740->fadeOut = toNumber(state, 1);
    return 0;
}

/* derived names: the script C function registered under "MSC_GetFadeOut" (through
 * FUN_00c87e30 with the description "MSC_GetFadeOut()"): with any argument it formats
 * the parameter-count message into a local buffer that nothing reads, then
 * pushes the float at +0x48 of the object the pointer at 0x581f740 holds as a number and returns 1 (one result). The C function's own
 * name is unknown. */
int FUN_008e54a0(lua_State *state) /* derived name */
{
    int count = ((char *)state->top - (char *)state->base) / sizeof(HksObject);
    if (count != 0) {
        char message[128];
        sprintf(message, "%s needs %d parameters", "MSC_GetFadeOut", 0);
    }
    HksObject *top = state->top;
    top->value.number = D_581f740->fadeOut;
    top->type = 3;
    state->top = top + 1;
    return 1;
}

/* derived names: the script C function named "MSC_SetFadeStay" by its
 * parameter-count message (with the wrong count it formats that message into
 * a local buffer that nothing reads): stores its first argument's number (0
 * without one) in fadeStay of the object the pointer at 0x581f740 holds;
 * returns 0 (no results). The C function's own name is unknown. */
int FUN_008e5530(lua_State *state) /* derived name */
{
    int count = ((char *)state->top - (char *)state->base) / sizeof(HksObject);
    if (count != 1) {
        char message[128];
        sprintf(message, "%s needs %d parameters", "MSC_SetFadeStay", 1);
    }
    D_581f740->fadeStay = toNumber(state, 1);
    return 0;
}

/* derived names: the script C function registered under "MSC_GetFadeStay" (through
 * FUN_00c87e30 with the description "MSC_GetFadeStay()"): with any argument it formats
 * the parameter-count message into a local buffer that nothing reads, then
 * pushes the float at +0x4c of the object the pointer at 0x581f740 holds as a number and returns 1 (one result). The C function's own
 * name is unknown. */
int FUN_008e55d0(lua_State *state) /* derived name */
{
    int count = ((char *)state->top - (char *)state->base) / sizeof(HksObject);
    if (count != 0) {
        char message[128];
        sprintf(message, "%s needs %d parameters", "MSC_GetFadeStay", 0);
    }
    HksObject *top = state->top;
    top->value.number = D_581f740->fadeStay;
    top->type = 3;
    state->top = top + 1;
    return 1;
}

/* derived names: the script C function named "MSC_SetContEnable" by its
 * parameter-count message (with the wrong count it formats that message into
 * a local buffer that nothing reads): stores its first argument's truth
 * (false without one) in the int contEnable of the object the pointer at
 * 0x581f740 holds; returns 0 (no results). The C function's own name is
 * unknown. */
int FUN_008e5660(lua_State *state) /* derived name */
{
    int count = ((char *)state->top - (char *)state->base) / sizeof(HksObject);
    if (count != 1) {
        char message[128];
        sprintf(message, "%s needs %d parameters", "MSC_SetContEnable", 1);
    }
    const HksObject *value = state->base < state->top ? state->base : 0;
    int type = state->base < state->top ? value->type & 0xf : 0;
    bool enable = false;
    if (type != 0) {
        enable = true;
        if (type == 1)
            enable = value->value.boolean != 0;
    }
    D_581f740->contEnable = enable;
    return 0;
}

/* derived names: the script C function named "MSC_GetContEnable" by its
 * parameter-count message (with the wrong count it formats that message into
 * a local buffer that nothing reads): pushes whether the int contEnable of
 * the object the pointer at 0x581f740 holds is not 0, as a boolean, and
 * returns 1 (one result). The C function's own name is unknown. */
int FUN_008e5710(lua_State *state) /* derived name */
{
    int count = ((char *)state->top - (char *)state->base) / sizeof(HksObject);
    if (count != 0) {
        char message[128];
        sprintf(message, "%s needs %d parameters", "MSC_GetContEnable", 0);
    }
    pushBoolean(state, D_581f740->contEnable != 0);
    return 1;
}

/* derived name: the Name its argument's string makes (interned), the
 * string read through FUN_00e81bd0 */
static inline Name argumentName(lua_State *state, int argument)
{
    HashedString string;
    FUN_00e81bd0(&string, state, argument);
    return Name(string);
}

/* derived names: the script C function named "MSC_SetCurrentStage" by its
 * parameter-count message (with the wrong count it formats that message into
 * a local buffer that nothing reads): the current stage's Name of the object
 * the pointer at 0x581f740 holds becomes the previous one, and its first
 * argument's string becomes the current one; returns 0 (no results). The C
 * function's own name is unknown. */
// NONMATCHING: greedy's assignment: the state in rbx and the pointer read from 0x581f740 in r15,
// the base the other way round (from 0x8e57b0+0x17); the rest the same two registers (whole module too)
int FUN_008e57b0(lua_State *state) /* derived name */
{
    int count = ((char *)state->top - (char *)state->base) / sizeof(HksObject);
    if (count != 1) {
        char message[128];
        sprintf(message, "%s needs %d parameters", "MSC_SetCurrentStage", 1);
    }
    D_581f740->previousStage = D_581f740->currentStage;
    D_581f740->currentStage = argumentName(state, 1);
    return 0;
}

/* derived name: the Name its argument's string makes (interned), the
 * string read through FUN_00e81bd0 */

/* derived names: the script C function named "MSC_SetCurrentState" by its
 * parameter-count message (with the wrong count it formats that message into
 * a local buffer that nothing reads): the current state's Name of the object
 * the pointer at 0x581f740 holds becomes the previous one, and its first
 * argument's string becomes the current one; returns 0 (no results). The C
 * function's own name is unknown. */
// NONMATCHING: greedy's assignment: the state in rbx and the pointer read from 0x581f740 in r15,
// the base the other way round (from 0x8e5930+0x17); the rest the same two registers (whole module too)
int FUN_008e5930(lua_State *state) /* derived name */
{
    int count = ((char *)state->top - (char *)state->base) / sizeof(HksObject);
    if (count != 1) {
        char message[128];
        sprintf(message, "%s needs %d parameters", "MSC_SetCurrentState", 1);
    }
    D_581f740->previousState = D_581f740->currentState;
    D_581f740->currentState = argumentName(state, 1);
    return 0;
}

/* derived names: the script C function named "MSC_GetCurrentStage" by its
 * parameter-count message: with any argument it formats that message into a
 * local buffer that nothing reads, then pushes the string of the Name at
 * +0x14 of the object the pointer at 0x581f740 holds (nil when the name has
 * no string) and returns 1 (one result). The C function's own name is
 * unknown. */
int FUN_008e5ab0(lua_State *state) /* derived name */
{
    int count = ((char *)state->top - (char *)state->base) / sizeof(HksObject);
    if (count != 0) {
        char message[128];
        sprintf(message, "%s needs %d parameters", "MSC_GetCurrentStage", 0);
    }
    pushString(state, D_17ac870[D_581f740->currentStage.index].string0);
    return 1;
}

/* derived names: the script C function named "MSC_GetCurrentState" by its
 * parameter-count message: with any argument it formats that message into a
 * local buffer that nothing reads, then pushes the string of the Name at
 * +0x1c of the object the pointer at 0x581f740 holds (nil when the name has
 * no string) and returns 1 (one result). The C function's own name is
 * unknown. */
int FUN_008e5b70(lua_State *state) /* derived name */
{
    int count = ((char *)state->top - (char *)state->base) / sizeof(HksObject);
    if (count != 0) {
        char message[128];
        sprintf(message, "%s needs %d parameters", "MSC_GetCurrentState", 0);
    }
    pushString(state, D_17ac870[D_581f740->currentState.index].string0);
    return 1;
}

/* derived names: the script C function named "MSC_GetPreviousStage" by its
 * parameter-count message: with any argument it formats that message into a
 * local buffer that nothing reads, then pushes the string of the Name at
 * +0x10 of the object the pointer at 0x581f740 holds (nil when the name has
 * no string) and returns 1 (one result). The C function's own name is
 * unknown. */
int FUN_008e5c30(lua_State *state) /* derived name */
{
    int count = ((char *)state->top - (char *)state->base) / sizeof(HksObject);
    if (count != 0) {
        char message[128];
        sprintf(message, "%s needs %d parameters", "MSC_GetPreviousStage", 0);
    }
    pushString(state, D_17ac870[D_581f740->previousStage.index].string0);
    return 1;
}

/* derived names: the script C function named "MSC_GetPreviousState" by its
 * parameter-count message: with any argument it formats that message into a
 * local buffer that nothing reads, then pushes the string of the Name at
 * +0x18 of the object the pointer at 0x581f740 holds (nil when the name has
 * no string) and returns 1 (one result). The C function's own name is
 * unknown. */
int FUN_008e5cf0(lua_State *state) /* derived name */
{
    int count = ((char *)state->top - (char *)state->base) / sizeof(HksObject);
    if (count != 0) {
        char message[128];
        sprintf(message, "%s needs %d parameters", "MSC_GetPreviousState", 0);
    }
    pushString(state, D_17ac870[D_581f740->previousState.index].string0);
    return 1;
}

/* derived names: the script C function named "MSC_SetPropsMode" by its
 * parameter-count message (with the wrong count it formats that message into
 * a local buffer that nothing reads): stores its first argument's truth
 * (false without one) in the int propsMode of the object the pointer at
 * 0x581f740 holds; returns 0 (no results). The C function's own name is
 * unknown. */
int FUN_008e5db0(lua_State *state) /* derived name */
{
    int count = ((char *)state->top - (char *)state->base) / sizeof(HksObject);
    if (count != 1) {
        char message[128];
        sprintf(message, "%s needs %d parameters", "MSC_SetPropsMode", 1);
    }
    const HksObject *value = state->base < state->top ? state->base : 0;
    int type = state->base < state->top ? value->type & 0xf : 0;
    bool mode = false;
    if (type != 0) {
        mode = true;
        if (type == 1)
            mode = value->value.boolean != 0;
    }
    D_581f740->propsMode = mode;
    return 0;
}

/* derived names: the script C function named "MSC_GetPropsMode" by its
 * parameter-count message (with the wrong count it formats that message into
 * a local buffer that nothing reads): pushes whether the int propsMode of the
 * object the pointer at 0x581f740 holds is not 0, as a boolean, and returns 1
 * (one result). The C function's own name is unknown. */
int FUN_008e5e60(lua_State *state) /* derived name */
{
    int count = ((char *)state->top - (char *)state->base) / sizeof(HksObject);
    if (count != 0) {
        char message[128];
        sprintf(message, "%s needs %d parameters", "MSC_GetPropsMode", 0);
    }
    pushBoolean(state, D_581f740->propsMode != 0);
    return 1;
}

/* derived names: the script C function named "MSC_SetSkipMS" by its
 * parameter-count message (with the wrong count it formats that message into
 * a local buffer that nothing reads): stores its first argument's number (0
 * without one), truncated to an int, in skipMS of the object the pointer at
 * 0x581f740 holds; returns 0 (no results). The C function's own name is
 * unknown. */
int FUN_008e5f00(lua_State *state) /* derived name */
{
    int count = ((char *)state->top - (char *)state->base) / sizeof(HksObject);
    if (count != 1) {
        char message[128];
        sprintf(message, "%s needs %d parameters", "MSC_SetSkipMS", 1);
    }
    D_581f740->skipMS = toNumber(state, 1);
    return 0;
}

/* derived names: the script C function registered under "MSC_GetVersion" (through
 * FUN_00c87e30 with the description "MSC_GetVersion()"): with any argument it formats
 * the parameter-count message into a local buffer that nothing reads, then
 * pushes the number 101 as a number and returns 1 (one result). The C function's own
 * name is unknown. */
int FUN_008e5fa0(lua_State *state) /* derived name */
{
    int count = ((char *)state->top - (char *)state->base) / sizeof(HksObject);
    if (count != 0) {
        char message[128];
        sprintf(message, "%s needs %d parameters", "MSC_GetVersion", 0);
    }
    HksObject *top = state->top;
    top->value.number = 101.0f;
    top->type = 3;
    state->top = top + 1;
    return 1;
}

/* derived names: the script C function registered under "MSC_GetGameDelta" (through
 * FUN_00c87e30 with the description "MSC_GetGameDelta()"): with any argument it formats
 * the parameter-count message into a local buffer that nothing reads, then
 * pushes the float at +0x50 of the object the pointer at 0x581f740 holds as a number and returns 1 (one result). The C function's own
 * name is unknown. */
int FUN_008e6030(lua_State *state) /* derived name */
{
    int count = ((char *)state->top - (char *)state->base) / sizeof(HksObject);
    if (count != 0) {
        char message[128];
        sprintf(message, "%s needs %d parameters", "MSC_GetGameDelta", 0);
    }
    HksObject *top = state->top;
    top->value.number = D_581f740->gameDelta;
    top->type = 3;
    state->top = top + 1;
    return 1;
}

/* derived names: the script C function named "MSC_SetGameSpeedFade" by its
 * parameter-count message (with the wrong count it formats that message into
 * a local buffer that nothing reads): stores its first two arguments' numbers
 * (0 for one it is not given) in gameSpeedFade[0] and [1] of the object the
 * pointer at 0x581f740 holds; returns 0 (no results). The C function's own
 * name is unknown. */
int FUN_008e60c0(lua_State *state) /* derived name */
{
    int count = ((char *)state->top - (char *)state->base) / sizeof(HksObject);
    if (count != 2) {
        char message[128];
        sprintf(message, "%s needs %d parameters", "MSC_SetGameSpeedFade", 2);
    }
    D_581f740->gameSpeedFade[0] = toNumber(state, 1);
    D_581f740->gameSpeedFade[1] = toNumber(state, 2);
    return 0;
}

/* derived names: the script C function named "MSC_SetPatSpeedFade" by its
 * parameter-count message (with the wrong count it formats that message into
 * a local buffer that nothing reads): stores its first two arguments' numbers
 * (0 for one it is not given) in patSpeedFade[0] and [1] of the object the
 * pointer at 0x581f740 holds; returns 0 (no results). The C function's own
 * name is unknown. */
int FUN_008e6190(lua_State *state) /* derived name */
{
    int count = ((char *)state->top - (char *)state->base) / sizeof(HksObject);
    if (count != 2) {
        char message[128];
        sprintf(message, "%s needs %d parameters", "MSC_SetPatSpeedFade", 2);
    }
    D_581f740->patSpeedFade[0] = toNumber(state, 1);
    D_581f740->patSpeedFade[1] = toNumber(state, 2);
    return 0;
}

/* derived names: the script C function named "MSC_SetStepRestart" by its
 * parameter-count message (with the wrong count it formats that message into
 * a local buffer that nothing reads): stores its first argument's number (0
 * without one), truncated to an int, in stepRestart of the object the pointer
 * at 0x581f740 holds; returns 0 (no results). The C function's own name is
 * unknown. */
int FUN_008e6260(lua_State *state) /* derived name */
{
    int count = ((char *)state->top - (char *)state->base) / sizeof(HksObject);
    if (count != 1) {
        char message[128];
        sprintf(message, "%s needs %d parameters", "MSC_SetStepRestart", 1);
    }
    D_581f740->stepRestart = toNumber(state, 1);
    return 0;
}

/* derived names: the script C function named "MSC_GetStepRestart" by its
 * parameter-count message (with the wrong count it formats that message into
 * a local buffer that nothing reads): pushes the int stepRestart of the
 * object the pointer at 0x581f740 holds, as a number, and returns 1 (one
 * result). The C function's own name is unknown. */
int FUN_008e6300(lua_State *state) /* derived name */
{
    int count = ((char *)state->top - (char *)state->base) / sizeof(HksObject);
    if (count != 0) {
        char message[128];
        sprintf(message, "%s needs %d parameters", "MSC_GetStepRestart", 0);
    }
    pushNumber(state, D_581f740->stepRestart);
    return 1;
}

void FUN_008db510(Object016b02e0 *object); /* derived name */

/* derived names: the script C function named "MSC_SetFlagGameover" by its
 * parameter-count message (with the wrong count it formats that message into
 * a local buffer that nothing reads): stores its first argument's truth
 * (false without one) in flagGameover of the object the pointer at 0x581f740
 * holds and, when it is set, hands the object at +0x8 to FUN_008db510 (as
 * the script "ResetCheckList" does its own, leaf_008d5e20.cpp); returns 0 (no
 * results). The C function's own name is unknown. */
int FUN_008e63a0(lua_State *state) /* derived name */
{
    int count = ((char *)state->top - (char *)state->base) / sizeof(HksObject);
    if (count != 1) {
        char message[128];
        sprintf(message, "%s needs %d parameters", "MSC_SetFlagGameover", 1);
    }
    const HksObject *value = state->base < state->top ? state->base : 0;
    int type = state->base < state->top ? value->type & 0xf : 0;
    bool gameover = false;
    if (type != 0) {
        gameover = true;
        if (type == 1)
            gameover = value->value.boolean != 0;
    }
    D_581f740->flagGameover = gameover;
    if (gameover)
        FUN_008db510(D_581f740->unknown8);
    return 0;
}

/* derived names: the script C function named "MSC_GetFlagGameover" by its
 * parameter-count message (with the wrong count it formats that message into
 * a local buffer that nothing reads): pushes whether the int flagGameover of
 * the object the pointer at 0x581f740 holds is not 0, as a boolean, and
 * returns 1 (one result). The C function's own name is unknown. */
int FUN_008e6480(lua_State *state) /* derived name */
{
    int count = ((char *)state->top - (char *)state->base) / sizeof(HksObject);
    if (count != 0) {
        char message[128];
        sprintf(message, "%s needs %d parameters", "MSC_GetFlagGameover", 0);
    }
    pushBoolean(state, D_581f740->flagGameover != 0);
    return 1;
}

/* derived names: the script C function named "MSC_SetCondorStart" by its
 * parameter-count message (with the wrong count it formats that message into
 * a local buffer that nothing reads): stores 10 in the int at +0x34 of the
 * object the pointer at 0x581f740 holds when its first argument is true,
 * else in the one at +0x38; returns 0 (no results). The C function's own
 * name is unknown. */
int FUN_008e6800(lua_State *state) /* derived name */
{
    int count = ((char *)state->top - (char *)state->base) / sizeof(HksObject);
    if (count != 1) {
        char message[128];
        sprintf(message, "%s needs %d parameters", "MSC_SetCondorStart", 1);
    }
    const HksObject *value = state->base < state->top ? state->base : 0;
    int type = state->base < state->top ? value->type & 0xf : 0;
    bool start = false;
    if (type != 0) {
        start = true;
        if (type == 1)
            start = value->value.boolean != 0;
    }
    if (start)
        D_581f740->unknown34 = 10;
    else
        D_581f740->unknown38 = 10;
    return 0;
}

/* derived names: the sub-state recorded under a stage and a state (the
 * script C function "MSC_SetupSubStates", FUN_008e68d0): each record at
 * +0x68 named `stage` appends `subState` to its lists named `state`, the
 * entry made before the list is looked up again (0x8ed1cb: the Name's
 * raise, then the record's block read again); a record with no such list
 * first appends a new one of that name (its int at +0x4 zero; the list
 * copied by FUN_008edca0), then appends to it by the same search.
 * The new list is appended through pushOwned(): the record's block grows
 * through the owner its header names, a null owner unless the header's kind
 * byte is 0xa (`movzx ecx, byte [rsi-0x10]; cmp ecx, 0xa` at 0x8ed40c).
 * NONMATCHING: 366/407, 1573 bytes as the base, in a mini with
 * leaf_0139e0d0.cpp and leaf_008edca0.cpp (round 1274C): one block-layout
 * class at the local list's names-block release: the build keeps the copy
 * back `mov r8, rbx` after each of the two release calls (slot 6 and free),
 * the base has one shared copy at 0x8ed6d0 that both calls reach (`call
 * [rax+0x30]; jmp 0x8ed6d0`) and the null block's branch skips (`je
 * 0x8ed6d3`); offsets after it */
void FUN_008ed120(Object016b0448 *object, const Name &stage, const Name &state,
                  const Name &subState)
{
    for (unsigned i = 0; i < object->records.size(); ++i) {
        if (!(object->records.at(i).name == stage))
            continue;
        int found = 0;
        for (unsigned j = 0; j < object->records.at(i).elements.size(); ++j) {
            if (object->records.at(i).elements.at(j).name == state) {
                Entry008edca0 entry(subState);
                object->records.at(i).elements.at(j).names.push(entry);
                found = 1;
            }
        }
        if (found)
            continue;
        Element01373de0 element;
        element.name = state;
        element.unknown4 = 0;
        object->records.at(i).elements.pushOwned(element);
        for (unsigned j = 0; j < object->records.at(i).elements.size(); ++j) {
            if (object->records.at(i).elements.at(j).name == state) {
                Entry008edca0 entry(subState);
                object->records.at(i).elements.at(j).names.push(entry);
            }
        }
    }
}

/* derived names: the script C function named "MSC_SetupSubStates" by its
 * parameter-count message (with the wrong count it formats that message into
 * a local buffer that nothing reads): the Names its three arguments' strings
 * make handed to FUN_008ed120 with the object the pointer at 0x581f740
 * holds; returns 0 (no results). The C function's own name is unknown. */
// NONMATCHING: 735 bytes against 782 in a mini with leaf_0139e0d0.cpp and leaf_008edca0.cpp now that
// FUN_008ed120's body is in the unit (877 single-unit before, round 1260C): the indexes are kept past
// its calls as the base's, but the base carries each Name's `index == 0` as a flag (`mov r14b, 1;
// mov r13b, 1` at the entry, cleared on assignment, `test r14b, r14b` before each release) with the
// index in a spill slot (`mov [rbp-0xd0], ebx`), where this build tests the index kept in r14d/r15d
int FUN_008e68d0(lua_State *state) /* derived name */
{
    int count = ((char *)state->top - (char *)state->base) / sizeof(HksObject);
    if (count != 3) {
        char message[128];
        sprintf(message, "%s needs %d parameters", "MSC_SetupSubStates", 3);
    }
    Name stage;
    stage = argumentName(state, 1);
    Name name;
    name = argumentName(state, 2);
    Name subState;
    subState = argumentName(state, 3);
    FUN_008ed120(D_581f740, stage, name, subState);
    return 0;
}

/* derived names: the script C function named "MSC_HasState" by its
 * parameter-count message (with the wrong count it formats that message into
 * a local buffer that nothing reads): pushes whether a state of the object
 * the pointer at 0x581f740 holds has the Name its first argument's string
 * makes, as a boolean; returns 1 (one result). The C function's own name is
 * unknown. */
int FUN_008e6be0(lua_State *state) /* derived name */
{
    int count = ((char *)state->top - (char *)state->base) / sizeof(HksObject);
    if (count != 1) {
        char message[128];
        sprintf(message, "%s needs %d parameters", "MSC_HasState", 1);
    }
    HashedString string;
    FUN_00e81bd0(&string, state, 1);
    Name wanted(string);
    bool found = false;
    for (unsigned i = 0; i < D_581f740->states.size(); ++i) {
        if (D_581f740->states.at(i) == wanted) {
            found = true;
            break;
        }
    }
    pushBoolean(state, found);
    return 1;
}

/* derived name: the Name its argument's string makes (interned), the
 * string read through FUN_00e81bd0 */

/* derived names: the script C function named "MSC_UnRegisterState" by its
 * parameter-count message (with the wrong count it formats that message into
 * a local buffer that nothing reads): finds the first state of the object
 * the pointer at 0x581f740 holds whose Name at +0x10 is the one its first
 * argument's string makes, gives it the Names its second and third
 * arguments' strings make at +0x14 and +0x18, sets its int at +0x28 to 1 and
 * the one at +0xc to 0, and the object's int at +0x24 to 1; returns 0 (no
 * results). The C function's own name is unknown. */
int FUN_008e7980(lua_State *state) /* derived name */
{
    int count = ((char *)state->top - (char *)state->base) / sizeof(HksObject);
    if (count != 3) {
        char message[128];
        sprintf(message, "%s needs %d parameters", "MSC_UnRegisterState", 3);
    }
    Name first;
    first = argumentName(state, 1);
    for (unsigned i = 0; i < D_581f740->states.size(); ++i) {
        if (D_581f740->states.at(i).name10 == first) {
            D_581f740->states.at(i).unknown14 = argumentName(state, 2);
            D_581f740->states.at(i).name = argumentName(state, 3);
            State0581f740 &entry = D_581f740->states.at(i);
            entry.unknown28 = 1;
            entry.unknownc = 0;
            D_581f740->unknown24 = 1;
            break;
        }
    }
    return 0;
}

/* derived names: the script C function named "MSC_UnRegisterState2" by its
 * parameter-count message (with the wrong count it formats that message into
 * a local buffer that nothing reads): finds the first state of the object
 * the pointer at 0x581f740 holds whose Names at +0x14 and +0x18 are the ones
 * its two arguments' strings make, and sets that state's int at +0x28 and
 * the object's int at +0x24 to 1; returns 0 (no results). The C function's
 * own name is unknown. */
int FUN_008e7ca0(lua_State *state) /* derived name */
{
    int count = ((char *)state->top - (char *)state->base) / sizeof(HksObject);
    if (count != 2) {
        char message[128];
        sprintf(message, "%s needs %d parameters", "MSC_UnRegisterState2", 2);
    }
    Name first;
    first = argumentName(state, 1);
    Name second;
    second = argumentName(state, 2);
    Object016b0448 *object = D_581f740;
    for (unsigned i = 0; i < object->states.size(); ++i) {
        State0581f740 &entry = object->states.at(i);
        if (entry.unknown14 == first && entry.name == second) {
            entry.unknown28 = 1;
            object->unknown24 = 1;
            break;
        }
    }
    return 0;
}

void FUN_008ec8b0(Object016b0448 *object); /* derived name */
void FUN_008ec4e0(
    State0581f740 *state,
    const char *handler); /* derived name: the state's script handler of that name run */

/* derived names: the script C function named "MSC_UnRegisterStateAll" by its
 * parameter-count message (with arguments it formats that message into a
 * local buffer that nothing reads): FUN_008ec8b0 run over the object the
 * pointer at 0x581f740 holds, then, last first, each state whose ints at
 * +0x4, +0x8 and +0xc are all 0 given its "onLeave" (FUN_008ec4e0) and
 * removed; returns 0 (no results). The C function's own name is unknown. */
int FUN_008e7ec0(lua_State *state) /* derived name */
{
    int count = ((char *)state->top - (char *)state->base) / sizeof(HksObject);
    if (count != 0) {
        char message[128];
        sprintf(message, "%s needs %d parameters", "MSC_UnRegisterStateAll", 0);
    }
    FUN_008ec8b0(D_581f740);
    for (int i = D_581f740->states.size(); i > 0; --i) {
        State0581f740 &entry = D_581f740->states.at(i - 1);
        if (entry.unknown4 == 0 && entry.unknown8 == 0 && entry.unknownc == 0) {
            FUN_008ec4e0(&entry, "onLeave");
            D_581f740->states.removeAt(i - 1);
        }
    }
    return 0;
}

/* derived names: the script C function named "MSC_DumpState" by its
 * parameter-count message: with any argument it formats that message into a
 * local buffer that nothing reads, and returns 0 (no result); it does nothing
 * else. The C function's own name is unknown. */
int FUN_008e8010(lua_State *state) /* derived name */
{
    int count = ((char *)state->top - (char *)state->base) / sizeof(HksObject);
    if (count != 0) {
        char message[128];
        sprintf(message, "%s needs %d parameters", "MSC_DumpState", 0);
    }
    return 0;
}

/* derived names: the script C function named "MSC_SetNeedStageChangeProc" by
 * its parameter-count message (with the wrong count it formats that message
 * into a local buffer that nothing reads): stores its first argument's truth
 * (false without one) in the int needStageChangeProc of the object the
 * pointer at 0x581f740 holds; returns 0 (no results). The C function's own
 * name is unknown. */
int FUN_008e8080(lua_State *state) /* derived name */
{
    int count = ((char *)state->top - (char *)state->base) / sizeof(HksObject);
    if (count != 1) {
        char message[128];
        sprintf(message, "%s needs %d parameters", "MSC_SetNeedStageChangeProc", 1);
    }
    const HksObject *value = state->base < state->top ? state->base : 0;
    int type = state->base < state->top ? value->type & 0xf : 0;
    bool need = false;
    if (type != 0) {
        need = true;
        if (type == 1)
            need = value->value.boolean != 0;
    }
    D_581f740->needStageChangeProc = need;
    return 0;
}

/* derived names: the script C function named "MSC_GetNeedStageChangeProc" by
 * its parameter-count message (with the wrong count it formats that message
 * into a local buffer that nothing reads): pushes whether the int
 * needStageChangeProc of the object the pointer at 0x581f740 holds is not 0,
 * as a boolean, and returns 1 (one result). The C function's own name is
 * unknown. */
int FUN_008e8130(lua_State *state) /* derived name */
{
    int count = ((char *)state->top - (char *)state->base) / sizeof(HksObject);
    if (count != 0) {
        char message[128];
        sprintf(message, "%s needs %d parameters", "MSC_GetNeedStageChangeProc", 0);
    }
    pushBoolean(state, D_581f740->needStageChangeProc != 0);
    return 1;
}

/* derived names: the script C function named "MSC_GetIncludeCurrentState" by its
 * parameter-count message (with the wrong count it formats that message into
 * a local buffer that nothing reads): pushes whether a state of the object
 * the pointer at 0x581f740 holds has the Name its first argument's string
 * makes, as a boolean; returns 1 (one result). The C function's own name is
 * unknown. */
int FUN_008e81d0(lua_State *state) /* derived name */
{
    int count = ((char *)state->top - (char *)state->base) / sizeof(HksObject);
    if (count != 1) {
        char message[128];
        sprintf(message, "%s needs %d parameters", "MSC_GetIncludeCurrentState", 1);
    }
    HashedString string;
    FUN_00e81bd0(&string, state, 1);
    Name wanted(string);
    for (unsigned i = 0; i < D_581f740->states.size(); ++i) {
        if (D_581f740->states.at(i) == wanted) {
            pushBoolean(state, true);
            return 1;
        }
    }
    pushBoolean(state, false);
    return 1;
}

/* derived name: the Name its argument's string makes (interned), the
 * string read through FUN_00e81bd0 */

/* derived names: the script C function named "MSC_CreateTime" by its
 * parameter-count message (with the wrong count it formats that message into
 * a local buffer that nothing reads): the first timer of the object the
 * pointer at 0x581f740 holds whose Name is the one its first argument's
 * string makes gets the second argument's number as its time and the third
 * argument's truth as its repeat flag, and a timer with the three is added
 * to the object's timers whether one was found or not; pushes true and
 * returns 1 (one result). The C function's own name is unknown. */
// NONMATCHING: 181/183 single-file, 723 bytes as the base (round 1291C): the third argument's truth is
// one logical expression made an int once (`setne cl` ... `movzx r13d, cl` at 0x8e8433: the i1 phi of
// && and || zero-extended in its own block, where an if chain over a bool or an int local keeps a byte or
// an int phi). Left: after the growth the base copies the name's index (`mov ecx, r15d`, 0x8e8555)
// before the slot's (`mov esi, ebx`), the build the other way. The growth through appendOwned is the
// base's (round 1285C). Round 1656E (IR read, no compile): in the last block the IR has the slot's
// widening (appendOwned's `&data[index]`) before the name's (the copy constructor's count), and the
// build follows it; the base has the name's first, at the head of the block: the place CodeGenPrepare's
// SinkCast puts a widening defined in an EARLIER block. Lead: a widening of the name's index that
// dominates the growth (none in this source: the name is a phi of the assignment's two paths).
int FUN_008e8310(lua_State *state) /* derived name */
{
    int count = ((char *)state->top - (char *)state->base) / sizeof(HksObject);
    if (count != 3) {
        char message[128];
        sprintf(message, "%s needs %d parameters", "MSC_CreateTime", 3);
    }
    Name name;
    name = argumentName(state, 1);
    float time = toNumber(state, 2);
    const HksObject *third = state->base + 2;
    const HksObject *value = third < state->top ? third : 0;
    int type = third < state->top ? value->type & 0xf : 0;
    int loop = type != 0 && (type != 1 || value->value.boolean != 0);
    Object016b0448 *object = D_581f740;
    for (unsigned i = 0; i < object->timers.size(); ++i) {
        if (object->timers.at(i).name == name) {
            object->timers.at(i).time = time;
            object->timers.at(i).loop = loop;
            break;
        }
    }
    new (object->timers.appendOwned()) Timer0581f740(name, time, loop);
    pushBoolean(state, true);
    return 1;
}

/* derived names: the script C function named "MSC_GetCurrentStates" by its
 * parameter-count message (with the wrong count it formats that message into
 * a local buffer that nothing reads): pushes a table holding, at 1 to the
 * count, a table for each state of the object the pointer at 0x581f740
 * holds, its "stage_name" the string of the state's Name at +0x14 and its
 * "state_name" the string of its Name at +0x18 (nil for a Name without
 * one); returns 1 (one result). The C function's own name is unknown. */
int FUN_008eb2f0(lua_State *state) /* derived name */
{
    int count = ((char *)state->top - (char *)state->base) / sizeof(HksObject);
    if (count != 0) {
        char message[128];
        sprintf(message, "%s needs %d parameters", "MSC_GetCurrentStates", 0);
    }
    FUN_00d91880(state, D_581f740->states.size(), 0);
    for (unsigned i = 0; i < D_581f740->states.size(); ++i) {
        pushInteger(state, i + 1);
        FUN_00d91880(state, 2, 0);
        pushString(state, "stage_name");
        pushString(state, D_17ac870[D_581f740->states.at(i).unknown14.index].string0);
        setTable(state);
        pushString(state, "state_name");
        pushString(state, D_17ac870[D_581f740->states.at(i).name.index].string0);
        setTable(state);
        setTable(state);
    }
    return 1;
}

extern Type00503fb0 *D_5939080; /* derived name: the node's type */

/* derived name: the Name its argument's string makes (interned), the
 * string read through FUN_00e81bd0 */

/* derived names: the script C function named "MSC_IsParent" by its
 * parameter-count message (with the wrong count it formats that message into
 * a local buffer that nothing reads): pushes whether the node the Name its
 * first argument's string makes names (of the type D_5939080 points to, or
 * one derived from it), or one of the nodes above it, has the Name its second
 * argument's string makes, as a boolean; returns 1 (one result). The C
 * function's own name is unknown. */
// NONMATCHING: the reload of the child's Name spilled across the thread flag's address: the base
// reloads it once where the two found paths meet (the found node tested for null first, its
// failure joining the lookup's other failures), the build on each path before the test.
int FUN_008eb530(lua_State *state) /* derived name */
{
    int count = ((char *)state->top - (char *)state->base) / sizeof(HksObject);
    if (count != 2) {
        char message[128];
        sprintf(message, "%s needs %d parameters", "MSC_IsParent", 2);
    }
    Name child = argumentName(state, 1);
    Name parent = argumentName(state, 2);
    bool found = false;
    for (Object016b85e0 *node = findNamed<Object016b85e0>(child, D_5939080); node;
         node = node->parent) {
        if (node->name == parent) {
            found = true;
            break;
        }
    }
    pushBoolean(state, found);
    return 1;
}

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

struct Object05938c40 { /* derived name */
    u8 unknown0[0x40];
    ScriptFunctions05938c40 *functions; /* +0x40 */
};

extern Object05938c40 *D_5938c40;

extern const char D_15b37e6[]; /* "\nLUAERR: %s\n" */
extern const char D_15b37d4[]; /* "Lua unknown error" */

/* derived name: Lua's lua_pcall (FUN_00d95600, its body not written) */
int FUN_00d95600(lua_State *s, int nargs, int nresults, int errfunc);
void lua_pushboolean(lua_State *L, int b); /* hks_lua_pushboolean.cpp */

/* derived names: a script call made in steps by the object the pointer at
 * 0x581f740 holds, each step reading the script functions' state again: it
 * is begun under the script functions' lock with the stack's top kept and
 * the script's global function pushed (written in each caller: as a helper
 * the inliner leaves it a call); then arguments pushed and counted; the
 * call (a failure's message logged, "Lua unknown error" when it reads as no
 * string); the stack's top put back and the lock released (FUN_008ebd40,
 * FUN_008ebf40) */
static inline void pushArgument(Object016b0448 *object, const char *string)
{
    lua_State *state = D_5938c40->functions->state();
    if (string)
        pushString(state, string);
    else
        pushNil(state);
    ++object->callArguments;
}

/* a truth pushed as Lua's boolean: true for any value but 0 */
static inline void pushArgument(Object016b0448 *object, int b)
{
    lua_pushboolean(D_5938c40->functions->state(), b);
    ++object->callArguments;
}

static inline void pushArgument(Object016b0448 *object, float number)
{
    pushNumber(D_5938c40->functions->state(), number);
    ++object->callArguments;
}

static inline void call(Object016b0448 *object)
{
    lua_State *state = D_5938c40->functions->state();
    if (FUN_00d95600(state, object->callArguments, 0, 0)) {
        HksObject *value = state->top - 1;
        const char *error = value < state->base ? 0 : FUN_00db6b20(state, value, 0);
        pop(state, 1);
        FUN_00c831d0(state, D_15b37e6, error ? error : D_15b37d4);
    } else {
        object->unknownd0 = 0;
    }
}

/* derived name: Lua's lua_settop: nil pushed up to the frame's base plus
 * the index, which becomes the top; a negative index counts from the top,
 * moved in place (the top read in each arm: `add [rdx+0x48], rsi` at
 * 0x8ebeee, where leaf_00ad11a0.cpp's reads it before the test) */
static inline void setTopAt(lua_State *state, int index)
{
    if (index >= 0) {
        HksObject *newTop = state->base + index;
        for (HksObject *top = state->top; top < newTop; ++top)
            top->type = 0;
        state->top = newTop;
    } else {
        state->top += index + 1;
    }
}

/* the game read once: its registry's state, then its lock released after
 * the object's frame is cleared */
static inline void endCall(Object016b0448 *object)
{
    Object05938c40 *game = D_5938c40;
    setTopAt(game->functions->state(), object->callTop);
    object->callTop = 0;
    object->callArguments = 0;
    object->unknownd0 = 0;
    game->functions->mutex.unlock();
}

/* derived names: the script C function named "MSC_SetCondorStop" by its
 * parameter-count message (with the wrong count it formats that message into
 * a local buffer that nothing reads): stores -1 in the int at +0x34 of the
 * object the pointer at 0x581f740 holds when its first argument is true,
 * else in the one at +0x38, then calls the script's global function
 * "MSCore_CondorRestart" with that truth; returns 0 (no results). The C
 * function's own name is unknown. */
int FUN_008e6520(lua_State *state) /* derived name */
{
    int count = ((char *)state->top - (char *)state->base) / sizeof(HksObject);
    if (count != 1) {
        char message[128];
        sprintf(message, "%s needs %d parameters", "MSC_SetCondorStop", 1);
    }
    const HksObject *value = state->base < state->top ? state->base : 0;
    int type = state->base < state->top ? value->type & 0xf : 0;
    bool stop = false;
    if (type != 0) {
        stop = true;
        if (type == 1)
            stop = value->value.boolean != 0;
    }
    if (stop)
        D_581f740->unknown34 = -1;
    else
        D_581f740->unknown38 = -1;
    Object016b0448 *object = D_581f740;
    D_5938c40->functions->mutex.lock();
    lua_State *script = D_5938c40->functions->state();
    object->callTop = argumentCount(script);
    object->callArguments = 0;
    object->unknownd0 = 0;
    const HksObject globals = script->globalTable;
    pushString(script, "MSCore_CondorRestart");
    const HksObject found = FUN_00db8210(script, globals, script->top[-1]);
    HksObject *slot = script->top - 1;
    *slot = found;
    script->top = slot + 1;
    pushArgument(D_581f740, stop);
    call(D_581f740);
    endCall(D_581f740);
    return 0;
}

/* derived names: the script's global function "SetGI_onEnter" called with
 * no arguments (FUN_008e85f0 calls this twice) */
void FUN_008ebd40() /* derived name */
{
    Object016b0448 *object = D_581f740;
    D_5938c40->functions->mutex.lock();
    lua_State *state = D_5938c40->functions->state();
    object->callTop = argumentCount(state);
    object->callArguments = 0;
    object->unknownd0 = 0;
    const HksObject globals = state->globalTable;
    pushString(state, "SetGI_onEnter");
    const HksObject found = FUN_00db8210(state, globals, state->top[-1]);
    HksObject *slot = state->top - 1;
    *slot = found;
    state->top = slot + 1;
    call(D_581f740);
    endCall(D_581f740);
}

/* derived names: the script's global function "MSCore_L_CallStage" called
 * with the string "onSetupNamedObject" and the given name, nil for none
 * (FUN_008e6d10 calls this twice) */
void FUN_008ebf40(const char *name) /* derived name */
{
    Object016b0448 *object = D_581f740;
    D_5938c40->functions->mutex.lock();
    lua_State *state = D_5938c40->functions->state();
    object->callTop = argumentCount(state);
    object->callArguments = 0;
    object->unknownd0 = 0;
    const HksObject globals = state->globalTable;
    pushString(state, "MSCore_L_CallStage");
    const HksObject found = FUN_00db8210(state, globals, state->top[-1]);
    HksObject *slot = state->top - 1;
    *slot = found;
    state->top = slot + 1;
    pushArgument(D_581f740, "onSetupNamedObject");
    pushArgument(D_581f740, name);
    call(D_581f740);
    endCall(D_581f740);
}

/* derived names: the script's global function "MSCore_L_CallStageEx"
 * called with the event, the name (nil for either when it is none) and the
 * flag's truth */
// The flag is pushed by Lua's lua_pushboolean, its `b != 0` made after the push reads the stack's
// top (the base's `mov rdx, [rcx+0x48]` before `setne bl` at 0x8ec37b: the top's register taken
// first); the comparison made at the call leaves the top in rsi and the flag in dl.
void FUN_008ec1d0(const char *name, const char *event, int flag) /* derived name */
{
    Object016b0448 *object = D_581f740;
    D_5938c40->functions->mutex.lock();
    lua_State *state = D_5938c40->functions->state();
    object->callTop = argumentCount(state);
    object->callArguments = 0;
    object->unknownd0 = 0;
    const HksObject globals = state->globalTable;
    pushString(state, "MSCore_L_CallStageEx");
    const HksObject found = FUN_00db8210(state, globals, state->top[-1]);
    HksObject *slot = state->top - 1;
    *slot = found;
    state->top = slot + 1;
    pushArgument(D_581f740, event);
    pushArgument(D_581f740, name);
    pushArgument(D_581f740, flag);
    call(D_581f740);
    endCall(D_581f740);
}

/* derived names: the script's global function "MSCore_L_CallState" called
 * with the handler's name, the state's names at +0x14 and at +0x1c (the one
 * at +0x18 when that is none; nil for a name without a string) and its
 * number at +0x20 (FUN_008e7ec0 runs "onLeave", FUN_008e85f0 four handlers) */
void FUN_008ec4e0(State0581f740 *state, const char *handler) /* derived name */
{
    Object016b0448 *object = D_581f740;
    D_5938c40->functions->mutex.lock();
    lua_State *script = D_5938c40->functions->state();
    object->callTop = argumentCount(script);
    object->callArguments = 0;
    object->unknownd0 = 0;
    const HksObject globals = script->globalTable;
    pushString(script, "MSCore_L_CallState");
    const HksObject found = FUN_00db8210(script, globals, script->top[-1]);
    HksObject *slot = script->top - 1;
    *slot = found;
    script->top = slot + 1;
    pushArgument(D_581f740, handler);
    pushArgument(D_581f740, state->unknown14.string());
    if (state->name1c.index == 0)
        pushArgument(D_581f740, state->name.string());
    else
        pushArgument(D_581f740, state->name1c.string());
    pushArgument(D_581f740, state->unknown20);
    call(D_581f740);
    endCall(D_581f740);
}

/* derived name: the game's kind of a script value by its type (the base's
 * lookup table at 0x151e510, the compiler's from this switch: nil 0,
 * boolean 1, light userdata 6, number 2, string 3, table 4, function 5,
 * userdata 7, thread 8); -1 for anything else */
static inline int scriptKind(int type)
{
    switch (type) {
    case 0:
        return 0;
    case 1:
        return 1;
    case 2:
        return 6;
    case 3:
        return 2;
    case 4:
        return 3;
    case 5:
        return 4;
    case 6:
        return 5;
    case 7:
        return 7;
    case 8:
        return 8;
    default:
        return -1;
    }
}

/* derived names: one result of a script call read into a Name (FUN_008e85f0
 * reads two): the value at the frame's cursor +0xd0 skipped when it is nil,
 * read into the Name when it is a string, the cursor raised past it; any
 * other value leaves both alone */
void FUN_008ecf10(Object016b0448 *object, Name *value) /* derived name */
{
    lua_State *state = D_5938c40->functions->state();
    const int kind = scriptKind(typeAtUnchecked(state, object->unknownd0));
    if (kind != 0) {
        if (kind != 3)
            return;
        *value = nameArgument(state, object->unknownd0);
    }
    ++object->unknownd0;
}

/* derived names: FUN_008ed750 is this file's static initializer. It builds
 * the vector constants of tlg_game_vector.h into the file's own copies
 * (config/header_statics.base.txt), then one name from strings, in this order,
 * each registered with Name's destructor (0x1331800). */

extern const char D_159d38c[9];

Name D_581f748(D_159d38c, false);
