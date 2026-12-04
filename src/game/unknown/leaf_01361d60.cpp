/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <float.h>

#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_value004af700.h"

/* derived name: the w axis of func_006dbd70.cpp's unit (its VECTOR_W,
 * config/header_statics.base.txt), read here as four ints */
extern Value004af700 D_5814c80;

/* derived name: two values set together (one 8-byte store of the pair) */
struct Pair01361d60 { /* derived name */

    Pair01361d60(float first, float second) : first(first), second(second) {}

    float first;  /* +0x0 */
    float second; /* +0x4 */
};

/* derived name: two ints set together (one 8-byte store of the pair) */
struct Indices01361d60 { /* derived name */

    Indices01361d60(int first, int second) : first(first), second(second) {}

    int first;  /* +0x0 */
    int second; /* +0x4 */
};

/* derived names: a record that eight functions from 0x6d2bf0 reset (their
 * bodies not traced): a pointer, three counted references, seven points,
 * distances and pairs, cleared words, a name and a fourth reference */
struct Record01361d60 {                       /* derived name */
    void *unknown0;                           /* +0x0 */
    AtomicRef0045c470<Object016b9108> held8;  /* +0x8 */
    AtomicRef0045c470<Object016b9108> held10; /* +0x10 */
    AtomicRef0045c470<Object016b9108> held18; /* +0x18 */
    Value004af700 point20;                    /* +0x20 */
    Pair01361d60 pair30;                      /* +0x30 */
    u8 unknown38[0x8];
    Value004af700 point40; /* +0x40 */
    float extent50[4];     /* +0x50 */
    float distance60;      /* +0x60 */
    int unknown64;         /* +0x64 */
    Pair01361d60 pair68;   /* +0x68 */
    int unknown70;         /* +0x70 */
    u8 unknown74[0xc];
    Value004af700 point80; /* +0x80 */
    Value004af700 point90; /* +0x90 */
    Value004af700 pointa0; /* +0xa0 */
    Value004af700 pointb0; /* +0xb0 */
    Value004af700 pointc0; /* +0xc0 */
    float distanced0;      /* +0xd0 */
    float unknownd4[8];    /* +0xd4 */
    u8 unknownf4[0x10];
    int unknown104;                            /* +0x104 */
    Name name108;                              /* +0x108 */
    int unknown10c;                            /* +0x10c */
    AtomicRef0045c470<Object016b9108> held110; /* +0x110 */
    float distance118;                         /* +0x118 */
    Indices01361d60 indices11c;                /* +0x11c */

    void reset(); /* derived name */
};

// NONMATCHING: 140/250: the base keeps +0x64 (0) and +0x70 (0) one dword each around the 8-byte pair at +0x68; the
// build makes +0x64..+0x70 one 16-byte store (the pair split into two floats). The pair's type is the open question.
/* derived name: the record emptied, its points the w axis and its
 * distances the largest float */
void Record01361d60::reset()
{
    unknown0 = 0;
    held8.clear();
    held10.clear();
    held18.clear();
    point20.set(D_5814c80);
    pair30 = Pair01361d60(FLT_MAX, 0.0f);
    point40.set(D_5814c80);
    for (int i = 0; i < 4; ++i)
        extent50[i] = FLT_MAX;
    distance60 = FLT_MAX;
    unknown64 = 0;
    pair68 = Pair01361d60(0.0f, FLT_MAX);
    unknown70 = 0;
    point80.set(D_5814c80);
    point90.set(D_5814c80);
    pointa0.set(D_5814c80);
    pointb0.set(D_5814c80);
    pointc0.set(D_5814c80);
    distanced0 = FLT_MAX;
    for (int i = 0; i < 8; ++i)
        unknownd4[i] = 0.0f;
    unknown104 = 0;
    unknown10c = 0;
    name108.release();
    held110.clear();
    distance118 = FLT_MAX;
    indices11c = Indices01361d60(0, -1);
}
