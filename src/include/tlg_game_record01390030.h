/* src/include/tlg_game_record01390030.h: the objects the guides' conditions
 * read (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_RECORD01390030_H
#define TLG_GAME_RECORD01390030_H

#include "tlg_game_node.h"
#include "tlg_game_object016b9108.h"

/* derived names: a record of nine counted references, an array of four at
 * +0x0 (walked by index: FUN_00b0fbc0 at 0xb0fbf0 empties them, FUN_00b13320
 * at 0xb13372 sets each to the object of one of four names) and five from
 * +0x28 (the boy, the camera and the others the guides' conditions read),
 * and an int between: the one at 0x5832598, made by FUN_00b10ec0 */
struct Record01390030 /* derived name */
{
    Record01390030() : unknown20(0) {}

    ~Record01390030();

    Ref00503fb0<Object016b9108> held0[4]; /* +0x0 */
    int unknown20;                        /* +0x20 */
    Ref00503fb0<Object016b9108> held28;   /* +0x28 */
    Ref00503fb0<Object016b9108> held30;   /* +0x30 */
    Ref00503fb0<Object016b9108> held38;   /* +0x38 */
    Ref00503fb0<Object016b9108> held40;   /* +0x40 */
    Ref00503fb0<Object016b9108> held48;   /* +0x48 */
};

extern Record01390030 D_5832598; /* derived name */

/* derived name: the record's references emptied and its int zero
 * (leaf_00b0fbc0.cpp); called by FUN_00b127e0 and, first, by FUN_00b13320 */
void FUN_00b0fbc0();

#endif
