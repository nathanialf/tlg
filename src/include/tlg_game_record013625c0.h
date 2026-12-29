/* src/include/tlg_game_record013625c0.h: the record FUN_013625c0 resets
 * (leaf_013625c0.cpp), held by value by FUN_013678f0's holder. */
#ifndef TLG_GAME_RECORD013625C0_H
#define TLG_GAME_RECORD013625C0_H

#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b9108.h"
#include "tlg_math.h"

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
    Float4A point20; /* +0x20 */
    Float4A point30; /* +0x30 */
    /* +0x40: four ints; FUN_00773aa0 sets the last two to whether the member it picks is its
     * group's first and its last (0x773afa, 0x773b13) */
    int unknown40[4];
    int unknown50;                            /* +0x50 */
    float distance54;                         /* +0x54 */
    float distance58;                         /* +0x58 */
    float unknown5c;                          /* +0x5c: set as a float by FUN_00773aa0 */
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
    int unknown90;    /* +0x90: this and the next set as two ints by FUN_00773aa0 */
    int unknown94;    /* +0x94 */
    float distance98; /* +0x98 */

    void reset(); /* derived name */
};

#endif
