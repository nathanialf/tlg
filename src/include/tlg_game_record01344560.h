/* src/include/tlg_game_record01344560.h: a record of a contact, 0xc0 bytes (game region;
 * docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_RECORD01344560_H
#define TLG_GAME_RECORD01344560_H

#include "tlg_math.h"

/* derived names: the element of an array appended to by FUN_00208ba0, FUN_00a67170 and six more:
 * four 16-byte aligned points copied lane by lane, an 8-byte word, six more points, then three ints copied as one 4-byte and one 8-byte move; the fields are not traced */
struct Record01344560 { /* derived name */
    Float4A unknown0;   /* +0x0 */
    Float4A unknown10;  /* +0x10 */
    Float4A unknown20;  /* +0x20 */
    Float4A unknown30;  /* +0x30: the direction from the first point to the second (0x20cb12) */
    void *unknown40;    /* +0x40 */
    Float4A unknown50;  /* +0x50 */
    Float4A unknown60;  /* +0x60 */
    Float4A unknown70;  /* +0x70 */
    Float4A unknown80;  /* +0x80 */
    Float4A unknown90;  /* +0x90 */
    Float4A unknowna0;  /* +0xa0 */
    float unknownb0;    /* +0xb0: how far apart the two are: a float's compare (0x20cb5f) */
    int unknownb4;      /* +0xb4: its triangle among the grid's, negative for none (0x20cacb) */
    int unknownb8;      /* +0xb8 */
};

#endif
