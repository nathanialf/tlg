/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_command003e4440.h"
#include "tlg_game_object016ab1d8.h"
#include "tlg_hks_string.h"

/* derived name: the path's curvature checked (leaf_0051f880.cpp): two
 * results through the pointers, a count returned; the three floats of the
 * script arrive in xmm0 to xmm2 (0x51f898) */
int FUN_0051f880(Object016ab1d8 *path, float *distance, float *radius, int average, int flat,
                 float from, float to, float limit); /* derived name */

/* the script C function "Ai2CheckPathCurvature" (FUN_002212a0 registers
 * it): the first argument an object of the type D_5829020 points to, the
 * second a path of the type D_57dad78 points to, then three numbers (the
 * first read with a reader whose word at +0x14 is 2). Without the two
 * objects no results; else a table with "isSafe" (the count FUN_0051f880
 * returns), "distance" and "curvRadius" (its two results, the largest float
 * when it gives none). */
// NONMATCHING: in a mini with func_00503fb0.cpp (and, since round 1739E, argumentreader00c8c290.cpp
// for the third reader's constructor) one instruction over the base's 180, at its 868 bytes: the result's
// zero, set once before the first object's test in the base (`xor r14d, r14d` at 0x31fb7b, kept
// across the second reader's call), is set again after that call in this build. The path written
// as a select of the object (leaf_00338660.cpp's form) keeps one zero but adds a second null test
// (877 bytes). 4 compiles. Round 1287E (mechanism, one compile): the second object and its reader
// end their lifetimes in the inner if's join, so that block keeps the inner result phi (3.7.1
// SimplifyUncondBranch does not skip lifetime markers) and the inner zero is a second MOV32r0 that
// MachineCSE keeps (isProfitableToCSE: its uses are not the outer zero's, and the outer block is
// not an immediate predecessor). Early returns give the same bytes. Lead: a form where nothing of
// the second read ends its lifetime between the second test and the return. Round 1293E (2
// compiles): written as the matched sibling FUN_003ce190 (leaf_003ce190.cpp: early returns, the
// second reader at function scope): the same single extra `xor r14d, r14d` after the second
// reader's call (both pointers declared together at the top also moves the second's zero store
// above the first test, which the base does not do). The function-scope reader does not join the
// failures; the form with one shared `return 0` after the readers' scope is the lead left.
int FUN_0031fb10(lua_State *state) /* derived name */
{
    Object016b9108 *object = 0;
    ArgumentReader00c8c290 reader(state);
    FUN_00c8c290(&reader, &object);
    if (!object || !object->isKindOf(D_5829020))
        return 0;
    Object016b9108 *second = 0;
    ArgumentReader00c8c290 secondReader(state, 1);
    FUN_00c8c290(&secondReader, &second);
    if (!second || !second->isKindOf(D_57dad78))
        return 0;
    Object016ab1d8 *path = static_cast<Object016ab1d8 *>(second);
    float value2 = 0;
    ArgumentReader00c8c290 thirdReader(state, 2, 2, 0);
    FUN_00c8d380(&thirdReader, &value2);
    float value0 = 0;
    ArgumentReader00c8c290 fourthReader(state, 3);
    FUN_00c8d380(&fourthReader, &value0);
    float value1 = 0;
    ArgumentReader00c8c290 fifthReader(state, 4);
    FUN_00c8d380(&fifthReader, &value1);
    float distance = 3.40282347e+38f;
    float radius = 3.40282347e+38f;
    const int safe = FUN_0051f880(path, &distance, &radius, 1, 1, value0, value1, value2);
    FUN_00d91880(state, 0, 0);
    pushString(state, "isSafe");
    pushNumber(state, safe);
    setTable(state);
    pushString(state, "distance");
    pushNumber(state, distance);
    setTable(state);
    pushString(state, "curvRadius");
    pushNumber(state, radius);
    setTable(state);
    return 1;
}
