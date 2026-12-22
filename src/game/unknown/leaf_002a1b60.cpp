/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_command003e4440.h"
#include "tlg_game_object016a7be0.h"
#include "tlg_hks_string.h"
#include "tlg_libc.h"

/* derived names: the script C functions "Ai2CheckPathWidths" (FUN_002a1b60)
 * and "Ai2CutAndExtendPath" (FUN_002a2030), FUN_002212a0's registrations
 * (lea at 0x22278e and 0x2227a4), of the object of the type D_57caf68 points
 * to (Object016a7be0's, leaf_00297ae0.cpp), each reading its first
 * argument as an object through FUN_00c8c290 and the next ones as numbers
 * through FUN_00c8d380 (as leaf_002b6130.cpp's). The C functions' own
 * names are unknown. */
extern Type00503fb0 *D_57caf68; /* derived name: Object016a7be0's type */

/* derived names: the distance along the object's second track (+0x1d8, a
 * level per step of +0x70) from `from` up to the first step inside [from,
 * to] whose level is below `level` (rounded down), or `to - from` when
 * none is: pushed as { distance = <the distance> }, returns 1; 0 for no
 * object or one whose bit 3 at +0x80 is clear or whose +0x110 is 0. */
// NONMATCHING: the bounds' registers: the base loads `from` before `to` (xmm0 and xmm1) and
// subtracts from xmm1, this build loads `to` first and the two exchange; everything else is
// the base's (132/148, the same 680 bytes).
int FUN_002a1b60(lua_State *state) /* derived name */
{
    Object016b9108 *object = 0;
    float from = 0.0f;
    float to = 0.0f;
    float level = 0.0f;
    ArgumentReader00c8c290 reader(state);
    FUN_00c8c290(&reader, &object);
    ArgumentReader00c8c290 first(state, 1);
    FUN_00c8d380(&first, &from);
    ArgumentReader00c8c290 second(state, 2);
    FUN_00c8d380(&second, &to);
    ArgumentReader00c8c290 third(state, 3);
    FUN_00c8d380(&third, &level);
    if (!object)
        return 0;
    Object016a7be0 *track = object->isKindOf(D_57caf68) ? static_cast<Object016a7be0 *>(object) : 0;
    if (!(track->flags & 8) || track->isReady == 0)
        return 0;
    float distance = to - from;
    float sum = 0.0f;
    for (unsigned i = 0; i < track->gearLimits.size(); ++i) {
        const float at = (float)i * track->floorHeightInterval;
        if (at >= from && at <= to) {
            if (track->gearLimits.at(i) < (unsigned)floorf(level)) {
                distance = sum;
                break;
            }
            sum += track->floorHeightInterval;
        }
    }
    FUN_00d91880(state, 0, 0);
    pushString(state, "distance");
    pushNumber(state, distance);
    setTable(state);
    return 1;
}

/* derived names: whether the object's first track (+0x1c0, a level per
 * step of +0x78) holds more than `length / step` steps in a row at or
 * above `level`, and the time (the step's index times the step) of the
 * last step that ends such a row: pushes the answer (1 or 0) and the time,
 * returns 2; 0 for no object or a step that is not positive. */
// NONMATCHING: the loop: the base keeps the run in esi and the index in edi with the found flag's
// `cmova` after the time's block (a select in the join); this build puts the `cmova` before
// that block and copies the run through eax and edi, the step in xmm1 for xmm0 (528 bytes, 525).
int FUN_002a2030(lua_State *state) /* derived name */
{
    Object016b9108 *object = 0;
    ArgumentReader00c8c290 reader(state);
    FUN_00c8c290(&reader, &object);
    if (!object)
        return 0;
    Object016a7be0 *track = object->isKindOf(D_57caf68) ? static_cast<Object016a7be0 *>(object) : 0;
    float level = 0.0f;
    float length = 0.0f;
    ArgumentReader00c8c290 first(state, 1);
    FUN_00c8d380(&first, &level);
    ArgumentReader00c8c290 second(state, 2);
    FUN_00c8d380(&second, &length);
    const float step = track->widthInterval;
    if (!(step > 0.0f))
        return 0;
    int found = 0;
    float time = 0.0f;
    const unsigned need = (unsigned)(length / step);
    unsigned run = 0;
    for (unsigned i = 0; i < track->widths.size(); ++i) {
        if (level > track->widths.at(i))
            run = 0;
        else
            ++run;
        if (run > need) {
            time = step * (float)i;
            found = 1;
        }
    }
    pushNumber(state, (float)found);
    pushNumber(state, time);
    return 2;
}
