/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <float.h>

#include "tlg_game_object0134f620.h"
#include "tlg_game_value004af700.h"

/* derived name: the w axis of func_007253f0.cpp's unit (its VECTOR_W,
 * config/header_statics.base.txt), read here as four ints */
extern Value004af700 D_5816ca0;

/* derived name: a distance and a second float set together (one 8-byte
 * store of the pair) */
struct Range01367aa0 { /* derived name */

    Range01367aa0(float near, float far) : near(near), far(far) {}

    float near; /* +0x0 */
    float far;  /* +0x4 */
};

/* derived names: a record the functions 0x704230 to 0x742080 reset (their
 * bodies not traced): a state, distances, two ints, pairs, two points and
 * an array of counted references */
struct Record01367aa0 { /* derived name */
    int state0;         /* +0x0 */
    float distance4;    /* +0x4 */
    float distance8;    /* +0x8 */
    u8 unknownc[0x8];
    int unknown14;         /* +0x14 */
    int unknown18;         /* +0x18 */
    float distance1c;      /* +0x1c */
    Range01367aa0 range20; /* +0x20 */
    u8 unknown28[0x8];
    Value004af700 point30; /* +0x30 */
    Range01367aa0 range40; /* +0x40 */
    Object0134f620 held48; /* +0x48 */
    Value004af700 point60; /* +0x60 */
    Range01367aa0 range70; /* +0x70 */

    void reset(); /* derived name */
};

/* derived name: the record emptied, its points the w axis */
void Record01367aa0::reset()
{
    state0 = 0;
    distance4 = FLT_MAX;
    distance8 = FLT_MAX;
    unknown14 = 0;
    unknown18 = 0;
    distance1c = FLT_MAX;
    range20 = Range01367aa0(FLT_MAX, 0.0f);
    point30.set(D_5816ca0);
    range40 = Range01367aa0(FLT_MAX, 0.0f);
    held48.clear();
    point60.set(D_5816ca0);
    range70 = Range01367aa0(0.0f, 0.0f);
}
