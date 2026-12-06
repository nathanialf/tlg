/* src/include/tlg_game_object013f7ea0.h: the record whose destructor is
 * 0x13f7ea0 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT013F7EA0_H
#define TLG_GAME_OBJECT013F7EA0_H

#include "tlg_game_node.h"
#include "tlg_game_object013cf780.h"

/* derived names: the list FUN_013cf780 builds with its one record at +0x30
 * (Object0140c070's form, leaf_0140c070.cpp, with one record for 24). The
 * destructor 0x13f7ea0 drops the record's counted reference (+0xc8) and
 * then the list's (+0x18), each with its pointer cleared first. It runs
 * where a member is destroyed: the part at +0x300 of Member0129f5b0
 * (tlg_game_object016d6730.h) and the member at +0x5590 of Object016c1520,
 * whose constructor (FUN_010d9730) builds the record, then sets the list to
 * it, full. */
class Object013f7ea0 : public Object013cf780 /* derived name */
{
  public:
    Object013f7ea0()
    {
        items = &member30;
        count = 1;
        capacity = 1;
        unknown10 = -1;
        unknown14 = 0x4000;
        unknown20 = 0;
    }

    ~Object013f7ea0();

  private:
    Member013455b0 member30; /* +0x30 */
};

#endif
