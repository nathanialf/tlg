/* src/include/tlg_game_element0134aa10.h: the 0xd0-byte element of the array
 * that 0x134aa10 destroys and 0x134a8c0 clears (game region;
 * docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_ELEMENT0134AA10_H
#define TLG_GAME_ELEMENT0134AA10_H

#include "tlg_game_array.h"
#include "tlg_game_node.h"
#include "tlg_game_part0134af20.h"
#include "tlg_math.h"

/* derived names: aligned on 16 bytes: a vector, the member at +0x10 whose
 * record holds the counted reference at +0xa8 (the only part that needs
 * destruction), and a pointer at +0xc0. Made and reset by FUN_002a7a00:
 * the member's constructor (0x13455b0, out of line) then reset(): the
 * vector (0, 0, 0, 1) from one 16-byte constant, the member's reset (-1.0
 * at +0x40, the reference emptied, +0x90 cleared, -1 at +0x44, +0xb0
 * cleared), then +0xc0 cleared (0x2a7dba to 0x2a7ea3) */
struct Element0134aa10 { /* derived name */

    Element0134aa10()
    {
        reset();
    }

    void reset() /* derived name */
    {
        unknown0 = Float4A(0.0f, 0.0f, 0.0f, 1.0f);
        member10.reset();
        unknownc0 = 0;
    }

    Float4A unknown0;        /* +0x0 */
    Member013455b0 member10; /* +0x10 */
    void *unknownc0;         /* +0xc0 */
};

static_assert(sizeof(Element0134aa10) == 0xd0, "Element0134aa10: the stride of 0x2a7da5");

#endif
