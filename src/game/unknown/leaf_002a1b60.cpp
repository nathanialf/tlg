/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_command003e4440.h"
#include "tlg_game_object016a7be0.h"
#include "tlg_hks_string.h"
#include "tlg_libc.h"

/* derived names: the script C functions "Ai2CheckPathGearLimit" (FUN_002a1b60)
 * and "Ai2CheckPathWidths" (FUN_002a2030), FUN_002212a0's registrations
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
    const float distance = track->distanceAbove(from, to, (unsigned)floorf(level));
    FUN_00d91880(state, 0, 0);
    pushString(state, "distance");
    pushNumber(state, distance);
    setTable(state);
    return 1;
}

/* derived name: whether a width of the track reaches the one asked for.
 * INFERRED from one site: the row of steps goes on in the arm the test falls
 * into and is cleared in a block of its own behind it (0x2a21c8 to 0x2a21d0),
 * the order of an answer handed back by an inlined function; no second site
 * is known. */
static inline bool isWideEnough(float width, float level)
{
    return width >= level;
}

/* derived names: whether the object's first track (+0x1c0, a level per
 * step of +0x78) holds more than `length / step` steps in a row at or
 * above `level`, and the time (the step's index times the step) of the
 * last step that ends such a row: pushes the answer (1 or 0) and the time,
 * returns 2; 0 for no object or a step that is not positive. */
// NONMATCHING: 525 bytes as the base, 118 of 126 in a mini (round 2408S). Left: the run stands in
// edi and the index in esi where the base has them the other way (0x2a21c0 to 0x2a21e7), and the
// product's operands (0x2a21dd): with the interval read in the loop the product is the base's, but
// worked out at the head of the turn it moves the index's copy ahead of the width's test (524
// bytes). Next: the interval read in the taken arm.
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
    float time = 0.0f;
    int found = 0;
    const unsigned need = (unsigned)(length / step);
    unsigned run = 0;
    for (unsigned i = 0; i < track->widths.size(); ++i) {
        if (isWideEnough(track->widths.at(i), level))
            ++run;
        else
            run = 0;
        if (run > need) {
            time = step * (float)i;
            found = 1;
        }
    }
    pushNumber(state, (float)found);
    pushNumber(state, time);
    return 2;
}
