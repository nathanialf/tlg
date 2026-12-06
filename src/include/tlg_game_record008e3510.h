/* src/include/tlg_game_record008e3510.h: a record of two exchanged
 * references and a path of up to four segments (game region;
 * docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_RECORD008E3510_H
#define TLG_GAME_RECORD008E3510_H

#include "tlg_game_node.h"
#include "tlg_game_object01367090.h"

/* derived names: a segment: a start point, a direction and a length along
 * it (FUN_00a04500 reverses one: the start moved to the end, `start +
 * length * direction`, the direction negated, the length kept). 0x1c
 * bytes. */
struct Segment008e3510 { /* derived name */
    float x;             /* +0x0 */
    float y;             /* +0x4 */
    float z;             /* +0x8 */
    float dx;            /* +0xc */
    float dy;            /* +0x10 */
    float dz;            /* +0x14 */
    float length;        /* +0x18 */
};

/* derived names: the record's 128 bytes after its references: two ints
 * FUN_00a04500 exchanges, an int it copies, four segments and their count
 * (+0x7c of it: `mov eax, [r14+0x8c]`) */
struct Path008e3510 {            /* derived name */
    int first;                   /* +0x0 */
    int second;                  /* +0x4 */
    int unknown8;                /* +0x8 */
    Segment008e3510 segments[4]; /* +0xc */
    unsigned count;              /* +0x7c */
};

/* derived names: the copy of a record of two exchanged references and a
 * 128-byte path, written member by member: the references at +0x0 and +0x8
 * assigned, then the path at +0x10 copied whole and unaligned (four 32-byte
 * moves at 0x8e3686, FUN_008e3510). The references are the pair whose
 * destructor is FUN_01367090: Object016ce088 holds a record at +0x20
 * (0x90 bytes to its end at 0xb0, FUN_00a04750's `mov edi, 0xb0`, the
 * record the creator hands FUN_00a04500) and its destructor calls only
 * FUN_01367090 there. */
struct Record008e3510 : Object01367090 { /* derived name */
    void operator=(const Record008e3510 &other);

    Path008e3510 path; /* +0x10 */
};

/* the record copied, or reversed (leaf_00a04500.cpp) */
void FUN_00a04500(Record008e3510 *self, const Record008e3510 *other,
                  int reversed); /* derived name */

#endif
