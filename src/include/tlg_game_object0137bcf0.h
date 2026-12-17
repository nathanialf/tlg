/* src/include/tlg_game_object0137bcf0.h: a record of two counted references
 * without a vtable (all names derived). */
#ifndef TLG_GAME_OBJECT0137BCF0_H
#define TLG_GAME_OBJECT0137BCF0_H

#include "tlg_types.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b9108.h"

/* derived names: the destructor of a record without a vtable: its members
 * are destroyed from the last to the first, each a counted reference
 * dropped with its pointer cleared first. The callers show a destructor
 * (0x137bcf0 runs where a member, a local or an array's element is
 * destroyed: +0x60 of the class at 0x16b5860, 0x137bac0). The record's other
 * fields and the referenced objects' classes are not traced. */
struct Object0137bcf0 /* derived name */
{
    ~Object0137bcf0();

    int unknown0; /* +0x0: returned by FUN_0137b9f0 (+0xa0 of Object013752a0) */
    int unknown4; /* +0x4: returned by FUN_0137b9e0 */
    /* +0x8 to +0x6c: what FUN_01375860 reads and sets (+0xa8 to +0x10c of
     * Object013752a0) */
    float scale8;    /* +0x8: derived name; drawn from the range at +0x10 */
    int unknownc;    /* +0xc: read by FUN_01376350; +0x48 kept in 1..32 */
    float unknown10; /* +0x10: the range's centre */
    float unknown14; /* +0x14: its half extent */
    u8 pad18[0x4];
    float unknown1c; /* +0x1c */
    u8 pad20[0x2c - 0x20];
    int unknown2c; /* +0x2c: FUN_01376230 sets bit 2 of +0x404 when set (+0xcc of Object013752a0) */
    float unknown30; /* +0x30 */
    float unknown34; /* +0x34 */
    int unknown38; /* +0x38: FUN_01376390 hands it to the buffers' +0x58 (+0xd8 of Object013752a0) */
    float unknown3c; /* +0x3c */
    u8 pad40[0x4];
    float unknown44; /* +0x44 */
    int count48;     /* +0x48: derived name */
    u8 pad4c[0x60 - 0x4c];
    int unknown60; /* +0x60 */
    int unknown64; /* +0x64 */
    int unknown68; /* +0x68 */
    int unknown6c; /* +0x6c */
    u8 pad70[0x80 - 0x70];
    Ref00503fb0<Object016b9108> unknown80; /* +0x80 */
    Ref00503fb0<Object016b9108> unknown88; /* +0x88 */
};

#endif
