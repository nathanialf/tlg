/* src/include/tlg_game_object0135f9e0.h: a counted object holding an array
 * of counted references (game region; docs/TARGETS.md). Every name here is
 * derived. */
#ifndef TLG_GAME_OBJECT0135F9E0_H
#define TLG_GAME_OBJECT0135F9E0_H

#include "tlg_game_object0134f620.h"

/* derived names: the holder as FUN_0135f9e0 sees it: a named object (an
 * object of the type at 0x59459e8 is one: FUN_00618ba0 makes it with
 * FUN_00cbc5a0 and appends to it) with its array of counted references at
 * +0x28 */
class Object0135f9e0 : public Object016b9108 /* derived name */
{
  public:
    void add(Object016b9108 *object); /* derived name: FUN_0135f9e0 */

  private:
    u8 unknown24[0x4];
    Object0134f620 objects; /* +0x28 (derived name) */
};

#endif
