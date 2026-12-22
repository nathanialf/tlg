/* src/include/tlg_game_record01362b70.h: a record of a point, ranges and
 * counted references reset as one (game region;
 * docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_RECORD01362B70_H
#define TLG_GAME_RECORD01362B70_H

#include "tlg_game_node.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_value004af700.h"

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

#endif
