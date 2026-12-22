/* src/include/tlg_game_record01361d60.h: a record of points, distances and
 * counted references reset as one (game region; docs/TARGETS.md). Every
 * name here is derived. */
#ifndef TLG_GAME_RECORD01361D60_H
#define TLG_GAME_RECORD01361D60_H

#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_value004af700.h"
#include "tlg_math.h"

/* derived name: two values set together (one 8-byte store of the pair) */
struct Pair01361d60 { /* derived name */

    Pair01361d60() {}

    Pair01361d60(float first, float second) : first(first), second(second) {}

    void set(float a, float b)
    {
        first = a;
        second = b;
    }

    float first;  /* +0x0 */
    float second; /* +0x4 */
};

/* derived name: two ints set together (one 8-byte store of the pair) */
struct Indices01361d60 { /* derived name */

    Indices01361d60() {}

    Indices01361d60(int first, int second) : first(first), second(second) {}

    int first;  /* +0x0 */
    int second; /* +0x4 */
};

/* derived names: a record that eight functions from 0x6d2bf0 reset (their
 * bodies not traced): a pointer, three counted references, seven points,
 * distances and pairs, cleared words, a name and a fourth reference;
 * FUN_013668d0 builds one at +0x10 of its member (the references and the
 * name empty, then reset called) */
struct Record01361d60 { /* derived name */

    Record01361d60()
    {
        reset();
    }

    void *unknown0;                           /* +0x0 */
    AtomicRef0045c470<Object016b9108> held8;  /* +0x8 */
    AtomicRef0045c470<Object016b9108> held10; /* +0x10 */
    AtomicRef0045c470<Object016b9108> held18; /* +0x18 */
    Float4 point20;                           /* +0x20 */
    Pair01361d60 pair30;                      /* +0x30 */
    u8 unknown38[0x8];
    Float4 point40;    /* +0x40 */
    float extent50[4]; /* +0x50 */
    float distance60;  /* +0x60 */
    float distance64;  /* +0x64: a computed float at 0x73cec8 (Object016ac670 +0x5844) */
    int unknown68;     /* +0x68: an int, set to 1 at 0x767204 (Object016ac670 +0x5848) */
    float distance6c;  /* +0x6c */
    float distance70;  /* +0x70: a computed float at 0x73cf4b (Object016ac670 +0x5850) */
    u8 unknown74[0xc];
    Float4 point80;     /* +0x80 */
    Float4 point90;     /* +0x90 */
    Float4 pointa0;     /* +0xa0 */
    Float4 pointb0;     /* +0xb0 */
    Float4 pointc0;     /* +0xc0 */
    float distanced0;   /* +0xd0 */
    float unknownd4[8]; /* +0xd4 */
    u8 unknownf4[0x10];
    int unknown104;                            /* +0x104 */
    Name name108;                              /* +0x108 */
    int unknown10c;                            /* +0x10c */
    AtomicRef0045c470<Object016b9108> held110; /* +0x110 */
    float distance118;                         /* +0x118 */
    Indices01361d60 indices11c;                /* +0x11c */

    /* derived name: FUN_01361d60 (func_006dbd70.cpp: the points are that
     * file's VECTOR_W) */
    void reset();
};

#endif
