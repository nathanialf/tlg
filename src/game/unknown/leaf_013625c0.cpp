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
struct Range013625c0 { /* derived name */

    Range013625c0(float near, float far) : near(near), far(far) {}

    float near; /* +0x0 */
    float far;  /* +0x4 */
};

/* derived names: a record the functions 0x6d2bf0 to 0x742080 and
 * FUN_013678f0 reset (their bodies not traced): two indices, distances,
 * two points, cleared words, four names, two counted references and a
 * pointer */
struct Record013625c0 {   /* derived name */
    int index0;           /* +0x0 */
    int index4;           /* +0x4 */
    float distance8;      /* +0x8 */
    Range013625c0 rangec; /* +0xc */
    u8 unknown14[0xc];
    Value004af700 point20;                    /* +0x20 */
    Value004af700 point30;                    /* +0x30 */
    float unknown40[4];                       /* +0x40 */
    int unknown50;                            /* +0x50 */
    float distance54;                         /* +0x54 */
    float distance58;                         /* +0x58 */
    int unknown5c;                            /* +0x5c */
    int unknown60;                            /* +0x60 */
    Name name64;                              /* +0x64 */
    float distance68;                         /* +0x68 */
    int unknown6c;                            /* +0x6c */
    int unknown70;                            /* +0x70 */
    Name name74;                              /* +0x74 */
    Name name78;                              /* +0x78 */
    Name name7c;                              /* +0x7c */
    AtomicRef0045c470<Object016b9108> held80; /* +0x80 */
    AtomicRef0045c470<Object016b9108> held88; /* +0x88 */
    void *unknown90;                          /* +0x90 */
    float distance98;                         /* +0x98 */

    void reset(); /* derived name */
};

/* derived name: the record emptied, its points the w axis, its distances
 * the largest float and its indices -1 */
void Record013625c0::reset()
{
    index0 = -1;
    index4 = -1;
    distance8 = FLT_MAX;
    rangec = Range013625c0(FLT_MAX, FLT_MAX);
    point20.set(D_5814c80);
    point30.set(D_5814c80);
    for (int i = 0; i < 4; ++i)
        unknown40[i] = 0.0f;
    unknown50 = 0;
    distance54 = FLT_MAX;
    distance58 = FLT_MAX;
    unknown5c = 0;
    unknown60 = 0;
    name64.release();
    distance68 = FLT_MAX;
    unknown6c = 0;
    unknown70 = 0;
    name74.release();
    name78.release();
    name7c.release();
    held80.clear();
    held88.clear();
    unknown90 = 0;
    distance98 = FLT_MAX;
}
