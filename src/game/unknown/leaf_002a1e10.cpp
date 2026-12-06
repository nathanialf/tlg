/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_command003e4440.h"
#include "tlg_game_object016a7be0.h"
#include "tlg_hks_string.h"

extern Type00503fb0 *D_57caf68; /* derived name: Object016a7be0's type */

/* the average level of a track between two times (not traced further: it
 * clamps both to [0, length] and answers 0 unless the mode is 1 and the
 * first is below the second) */
int FUN_0029e4a0(int mode, const Array01343a80<float> *levels, float *average, float length,
                 float from, float to, float step); /* derived name */

/* derived names: a script C function of the object of the type D_57caf68
 * points to (as FUN_002a1b60 and FUN_002a2030, leaf_002a1b60.cpp; its name
 * not traced): its first argument read as an object, the next two as
 * numbers (two times); with bit 2 of +0x80 and bit 4 of +0x1fc set, the
 * average of the first track between the times (FUN_0029e4a0) pushed as {
 * average = <the average> }, 1 returned; else 0. */
// NONMATCHING: module-only class (isKindOf inlined: a mini with func_00503fb0.cpp gives 112/117,
// the same 532 bytes; single-unit 20/117): only the five loads for FUN_0029e4a0's arguments
// differ in order: the base loads from, to, the step (+0x78), then the mode (+0x110) and the
// length (+0x1f0); this build loads them in the call's order (mode, length, from, to, step).
// An inline member averageLevel(from, to, &average) gives from, to, mode, length, step (the
// step still last). Lead: the step loaded where the times are, before the mode and the length
// (FUN_002a14e0's and FUN_002a1700's calls reach FUN_0029e280 through an inline member).
int FUN_002a1e10(lua_State *state) /* derived name */
{
    Object016b9108 *object = 0;
    ArgumentReader00c8c290 reader(state);
    FUN_00c8c290(&reader, &object);
    if (!object)
        return 0;
    Object016a7be0 *track = object->isKindOf(D_57caf68) ? static_cast<Object016a7be0 *>(object) : 0;
    float from = 0.0f;
    float to = 0.0f;
    ArgumentReader00c8c290 first(state, 1);
    FUN_00c8d380(&first, &from);
    ArgumentReader00c8c290 second(state, 2);
    FUN_00c8d380(&second, &to);
    float average = 0.0f;
    if (!(track->flags80 & 4) || !(track->flags1fc & 0x10))
        return 0;
    if (!FUN_0029e4a0(track->unknown110, &track->levels1c0, &average, track->length1f0, from, to,
                      track->step78))
        return 0;
    FUN_00d91880(state, 0, 0);
    pushString(state, "average");
    pushNumber(state, average);
    setTable(state);
    return 1;
}
