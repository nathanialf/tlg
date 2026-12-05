/* src/include/tlg_game_record0140b510.h: three ints and an array of values
 * (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_RECORD0140B510_H
#define TLG_GAME_RECORD0140B510_H

#include "tlg_game_array01343a80.h"

/* derived names: three cleared ints and an array of values with its lock,
 * made `count` long and cleared by a byte counter (`dec al; movzx eax, al`)
 * by the constructor (called by FUN_010b0530 and FUN_012bc3a0); not traced */
struct Record0140b510 { /* derived name */
    Record0140b510(unsigned count);

    int unknown0;              /* +0x0 */
    int unknown4;              /* +0x4 */
    int unknown8;              /* +0x8 */
    Array01343a80<u32> values; /* +0x10 */
};

#endif
