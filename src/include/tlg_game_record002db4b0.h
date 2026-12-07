/* src/include/tlg_game_record002db4b0.h: the element of the arrays
 * FUN_002d4c70 appends to and puts in front (game region; docs/TARGETS.md).
 * Every name here is derived. */
#ifndef TLG_GAME_RECORD002DB4B0_H
#define TLG_GAME_RECORD002DB4B0_H

#include "tlg_game_array.h"
#include "tlg_math.h"

/* derived names: the element of an array appended to by FUN_002d4c70 (0x2d4f9f and five more):
 * four 16-byte aligned points copied lane by lane, then three ints copied as one 8-byte and one 4-byte move; the fields are not traced */
struct Record002db4b0 { /* derived name */

    /* empty: the points and the first two ints zero, the third -1
     * (FUN_002d6fc0: two 32-byte stores of zero, an 8-byte one, then -1 at
     * +0x48) */
    Record002db4b0()
        : unknown0(0.0f, 0.0f, 0.0f, 0.0f), unknown10(0.0f, 0.0f, 0.0f, 0.0f),
          unknown20(0.0f, 0.0f, 0.0f, 0.0f), unknown30(0.0f, 0.0f, 0.0f, 0.0f), unknown40(0),
          unknown44(0), unknown48(-1)
    {
    }

    Float4A unknown0;  /* +0x0 */
    Float4A unknown10; /* +0x10 */
    Float4A unknown20; /* +0x20 */
    Float4A unknown30; /* +0x30 */
    int unknown40;     /* +0x40 */
    int unknown44;     /* +0x44 */
    int unknown48;     /* +0x48 */
};

#endif
