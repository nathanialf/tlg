/* src/include/tlg_game_record0136ad80.h: the record a query over the walker's
 * elements is asked with and answers into (game region; docs/TARGETS.md).
 * Every name here is derived. */
#ifndef TLG_GAME_RECORD0136AD80_H
#define TLG_GAME_RECORD0136AD80_H

#include "tlg_game_array01343a80.h"
#include "tlg_game_object01367690.h"
#include "tlg_math.h"
#include "tlg_types.h"

/* derived names: FUN_0136ad80 constructs a record that FUN_00754a90,
 * FUN_00756f50 and the other functions from 0x776bd0 to 0x79b9f0 build: the
 * array of 32-bit values at +0x58 (with its lock) constructed first, then
 * the fields from +0x0 set in the body (1 at +0x4, 1.0 at +0x1c, -180 and
 * 180 at +0x24 and +0x28) and the array emptied with room for 64 values
 * (tlg_game_array.h's clear(size): no count stored after the
 * reallocation). FUN_0078e160 fills the question: the edge asked from at
 * +0x0 (0x78e7e2), a flag at +0x4 (0x78e80c), the walker's id at +0x8
 * (0x78e81e), a float at +0xc (0x78e82a) and a point at +0x10, stored
 * whole by an aligned move (0x78e816); and reads the answer of FUN_007a5270:
 * an edge's index at +0x30 (0x78e839) and a point at +0x40, read as two
 * quadwords (0x78e844, 0x78e848). The other bytes from +0x30 are not set
 * by the constructor; what they hold is not traced. */
struct Record0136ad80 { /* derived name */ /* field names derived */
    Record0136ad80();

    int edge;        /* +0x0 */
    int unknown4;    /* +0x4 */
    int id;          /* +0x8 */
    float unknownc;  /* +0xc */
    Float4A target;  /* +0x10 */
    int unknown20;   /* +0x20 */
    float lower;     /* +0x24 */
    float upper;     /* +0x28 */
    int unknown2c;   /* +0x2c */
    int found;       /* +0x30 */
    float unknown34; /* +0x34: the distance FUN_007a5d90 is asked with (0x78f338) */
    u8 unknown38[0x8];
    Float4 point;  /* +0x40 */
    int unknown50; /* +0x50: the sense FUN_007a5d90 is asked with (0x78f352) */
    u8 unknown54[0x4];
    Array01343a80<u32> values; /* +0x58 */
};

/* derived name: the walker's edges walked from the record's point, the answer left in the record. The
 * record goes in by address (0x78e834, 0x78f2fd); rcx and rdx are written ahead of any read
 * (0x7a52ae, 0x7a52c2): two parameters */
void FUN_007a5270(const Edges007a5270 *way, Record0136ad80 *record);

#endif
