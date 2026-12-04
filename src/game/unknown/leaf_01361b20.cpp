/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <float.h>

#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_value004af700.h"

/* derived name: the w axis of func_006dbd70.cpp's unit (its VECTOR_W,
 * config/header_statics.base.txt), read here as four ints */
extern Value004af700 D_5814c80;

/* derived name: two distances set together (one 8-byte store of the pair) */
struct Range01361b20 { /* derived name */

    Range01361b20(float near, float far) : near(near), far(far) {}

    float near; /* +0x0 */
    float far;  /* +0x4 */
};

/* derived names: a record the functions 0x6d2bf0 to 0x742080 reset (their
 * bodies not traced): a state, two counted references, a point and a
 * distance, two more points, a distance, a pair of distances and two names */
struct Record01361b20 {                       /* derived name */
    int state0;                               /* +0x0 */
    AtomicRef0045c470<Object016b9108> held8;  /* +0x8 */
    AtomicRef0045c470<Object016b9108> held10; /* +0x10 */
    u8 unknown18[0x8];
    Value004af700 point20; /* +0x20 */
    float distance30;      /* +0x30 */
    u8 unknown34[0xc];
    Value004af700 point40; /* +0x40 */
    Value004af700 point50; /* +0x50 */
    float distance60;      /* +0x60 */
    Range01361b20 range64; /* +0x64 */
    Name name6c;           /* +0x6c */
    Name name70;           /* +0x70 */

    void reset(); /* derived name */
};

/* derived name: the record emptied, its points the w axis and its
 * distances the largest float */
void Record01361b20::reset()
{
    state0 = 0;
    held8.clear();
    held10.clear();
    point20.set(D_5814c80);
    distance30 = FLT_MAX;
    point40.set(D_5814c80);
    point50.set(D_5814c80);
    distance60 = FLT_MAX;
    range64 = Range01361b20(FLT_MAX, FLT_MAX);
    name6c.release();
    name70.release();
}
