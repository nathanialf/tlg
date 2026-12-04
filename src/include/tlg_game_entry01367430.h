/* src/include/tlg_game_entry01367430.h: the three entries of 0x60 bytes
 * that FUN_01367430 and FUN_0136a950 reset (game region; docs/TARGETS.md).
 * Every name here is derived. */
#ifndef TLG_GAME_ENTRY01367430_H
#define TLG_GAME_ENTRY01367430_H

#include "tlg_types.h"
#include "tlg_game_value004af700.h"

/* derived names: 0x60 bytes: three points (each set from a unit's w axis,
 * four ints at a time), an int, three distances, an int made -1 and 24
 * bytes cleared. The fields' meaning is not traced. */
struct Entry01367430 {     /* derived name */
    Value004af700 point0;  /* +0x0 */
    Value004af700 point10; /* +0x10 */
    Value004af700 point20; /* +0x20 */
    int unknown30;         /* +0x30 */
    float distance34;      /* +0x34 */
    float distance38;      /* +0x38 */
    float distance3c;      /* +0x3c */
    u8 unknown40[0x4];
    int unknown44;   /* +0x44 */
    void *unknown48; /* +0x48 */
    void *unknown50; /* +0x50 */
    void *unknown58; /* +0x58 */
};

#endif
