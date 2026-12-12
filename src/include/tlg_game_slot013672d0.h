/* src/include/tlg_game_slot013672d0.h: one of the seven 0xc0-byte records at
 * +0x3f0 of Object013672d0 (leaf_013672d0.cpp), each emptied by
 * FUN_01361760 (func_006dbd70.cpp, which reads that file's VECTOR_W).
 * derived names throughout; the fields' meaning is not traced. */
#ifndef TLG_GAME_SLOT013672D0_H
#define TLG_GAME_SLOT013672D0_H

#include "tlg_types.h"
#include "tlg_game_name.h"
#include "tlg_math.h"

struct Slot013672d0 { /* derived name */

    /* a new one is reset (FUN_00f70e20: the name's zero stored, then `call
     * 0x1361760` on the member at +0x2f0 of its holder) */
    Slot013672d0()
    {
        FUN_01361760();
    }

    /* the reset in field order: three vectors set to VECTOR_W, the plain
     * fields, the name released, the floats after it (a draft: the field
     * types from +0x30 and from +0x6c are open, func_006dbd70.cpp) */
    void FUN_01361760(); /* derived name */

    Float4 unknown0;    /* +0x0 */
    Float4 unknown10;   /* +0x10 */
    Float4 unknown20;   /* +0x20 */
    float unknown30;    /* +0x30 */
    float unknown34[4]; /* +0x34: FLT_MAX after the reset */
    float unknown44;    /* +0x44 */
    int unknown48;      /* +0x48: -1 after the reset */
    void *unknown50;    /* +0x50 */
    Float4 unknown58;   /* +0x58: (1, 0, 0, 0) after the reset */
    Name name68;        /* +0x68 */
    float unknown6c;    /* +0x6c */
    float unknown70;    /* +0x70 */
    float unknown74;    /* +0x74 */
    float unknown78;    /* +0x78 */
    float unknown7c;    /* +0x7c */
    float unknown80;    /* +0x80 */
    float unknown84;    /* +0x84 */
    float unknown88;    /* +0x88 */
    float unknown8c[4]; /* +0x8c */
    float unknown9c;    /* +0x9c */
    float unknowna0;    /* +0xa0 */
    float unknowna4[4]; /* +0xa4 */
    int unknownb4;      /* +0xb4 */
    u8 unknownb8[0x8];  /* +0xb8: not written by the reset */
};

#endif
