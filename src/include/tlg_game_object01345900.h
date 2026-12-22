/* src/include/tlg_game_object01345900.h: a query of the world, built on the
 * stack or held by a camera's object (game region; docs/TARGETS.md). Every
 * name here is derived. */
#ifndef TLG_GAME_OBJECT01345900_H
#define TLG_GAME_OBJECT01345900_H

#include "tlg_types.h"
#include "tlg_game_part0134af20.h"

/* derived names: an object built in place by its 79 callers (on their
 * frames: 0x216380, 0x308c4b): two ints at +0x0 and +0x4 (a batch's sets
 * them, FUN_00f51450: `mov [rbp-0xec], eax; mov [rbp-0xf0], eax`) and the
 * member at +0x10 (tlg_game_part0134af20.h). 0xc0 bytes (the frame's
 * canary right after it). Not traced further. */
class Object01345900 /* derived name */
{
  public:
    Object01345900(); /* FUN_01345900 */

    int unknown0; /* +0x0 */
    int unknown4; /* +0x4 */
    u8 unknown8[0x8];
    Member013455b0 member10; /* +0x10 */
};

#endif
