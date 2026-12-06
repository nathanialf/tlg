/* src/include/tlg_game_object013cf780.h: the list FUN_013cf780 builds
 * (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT013CF780_H
#define TLG_GAME_OBJECT013CF780_H

#include "tlg_game_part0134af20.h"

/* derived names: the list FUN_013cf780 builds (its stores: a pointer and two
 * counts at +0x0, +0x8 and +0xc, two ints of -1 at +0x10 and +0x14, a
 * counted object at +0x18 and an int at +0x20) */
class Object013cf780 /* derived name */
{
  public:
    Object013cf780(); /* FUN_013cf780 */

  protected:
    Member013455b0 *items; /* +0x0 */ /* derived name */
    int count; /* +0x8 */             /* derived name */
    int capacity; /* +0xc */          /* derived name */

    int unknown10;                         /* +0x10 */
    int unknown14;                         /* +0x14 */
    Ref00503fb0<Object016b9108> unknown18; /* +0x18: released by 0x13f7ea0 */
    int unknown20;                         /* +0x20 */
};

#endif
