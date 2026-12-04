/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <float.h>

#include "tlg_game_node.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_value004af700.h"

/* derived name: the w axis of func_006dbd70.cpp's unit (its VECTOR_W,
 * config/header_statics.base.txt), read here as four ints */
extern Value004af700 D_5814c80;

/* derived names: a record the functions 0x6d2bf0 to 0x742080 reset (their
 * bodies not traced): a state, counted references, distances, four points,
 * an index, nine cleared words from +0x90 and a last group of values */
struct Record013628a0 { /* derived name */
    int state0;         /* +0x0 */
    u8 unknown4[0x4];
    AtomicRef0045c470<Object016b9108> held8; /* +0x8 */
    float distance10;                        /* +0x10 */
    u8 unknown14[0xc];
    Value004af700 point20; /* +0x20 */
    Value004af700 point30; /* +0x30 */
    float distance40;      /* +0x40 */
    u8 unknown44[0xc];
    Value004af700 point50;                    /* +0x50 */
    Value004af700 point60;                    /* +0x60 */
    AtomicRef0045c470<Object016b9108> held70; /* +0x70 */
    AtomicRef0045c470<Object016b9108> held78; /* +0x78 */
    int index80;                              /* +0x80 */
    u8 unknown84[0xc];
    float unknown90[8]; /* +0x90 */
    int unknownb0;      /* +0xb0 */
    int indexb4;        /* +0xb4 */
    u8 unknownb8[0x38];
    int indexf0;     /* +0xf0 */
    int unknownf4;   /* +0xf4 */
    float unknownf8; /* +0xf8 */

    void reset(); /* derived name */
};

/* derived name: the record emptied, its points the w axis, its distances
 * the largest float and its indices -1 */
void Record013628a0::reset()
{
    state0 = 0;
    held8.clear();
    distance10 = FLT_MAX;
    point20.set(D_5814c80);
    point30.set(D_5814c80);
    distance40 = FLT_MAX;
    point50.set(D_5814c80);
    point60.set(D_5814c80);
    held70.clear();
    held78.clear();
    index80 = -1;
    for (int i = 0; i < 8; ++i)
        unknown90[i] = 0.0f;
    unknownb0 = 0;
    indexb4 = -1;
    indexf0 = -1;
    unknownf4 = 0;
    unknownf8 = 0.0f;
}
