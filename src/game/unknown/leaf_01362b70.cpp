/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <float.h>

#include "tlg_game_node.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_value004af700.h"

/* derived name: the w axis of func_006dbd70.cpp's unit (its VECTOR_W,
 * config/header_statics.base.txt), read here as four ints */
extern Value004af700 D_5814c80;

/* derived names: a record the functions 0x6d2bf0 to 0x742080 reset (their
 * bodies not traced): a state, a point, four counted references, four
 * floats (two ranges' ends), a pointer, three ints, a float and a last pointer */
struct Record01362b70 { /* derived name */
    int state0;         /* +0x0 */
    u8 unknown4[0xc];
    Value004af700 point10;                    /* +0x10 */
    AtomicRef0045c470<Object016b9108> held20; /* +0x20 */
    float near28;                             /* +0x28 */
    float near2c;                             /* +0x2c */
    float far30;                              /* +0x30 */
    float far34;                              /* +0x34 */
    void *unknown38;                          /* +0x38 */
    int unknown40;                            /* +0x40 */
    u8 unknown44[0x4];
    int unknown48;   /* +0x48 */
    int unknown4c;   /* +0x4c */
    float unknown50; /* +0x50 */
    u8 unknown54[0x4];
    AtomicRef0045c470<Object016b9108> held58; /* +0x58 */
    AtomicRef0045c470<Object016b9108> held60; /* +0x60 */
    AtomicRef0045c470<Object016b9108> held68; /* +0x68 */
    void *unknown70;                          /* +0x70 */

    void reset(); /* derived name */
};

/* derived name: the record emptied, its point the w axis (the float at
 * +0x50 after the ints keeps them one store each: the build's store merge
 * walks up only over stores of the last one's type) */
void Record01362b70::reset()
{
    state0 = 0;
    point10.set(D_5814c80);
    held20.clear();
    near28 = 0.0f;
    near2c = 0.0f;
    far30 = FLT_MAX;
    far34 = FLT_MAX;
    unknown38 = 0;
    unknown40 = 0;
    unknown48 = 0;
    unknown4c = 0;
    unknown50 = 0.0f;
    held58.clear();
    held60.clear();
    held68.clear();
    unknown70 = 0;
}
