/* src/include/tlg_game_object016c7040.h: the counted object at +0xa0 of the
 * game's record (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016C7040_H
#define TLG_GAME_OBJECT016C7040_H

#include "tlg_game_node.h"
#include "tlg_game_object00d25a10.h"

/* derived names: the class whose vtable is at 0x16c7040
 * (config/vtables.derived.base.txt), 0x18 bytes, made in line by the game's
 * start (0x1d6f24 to 0x1d6f7b): it owns one view, made and given its 0x4000
 * bytes as Object016cb648's constructor makes its own. The destructor is not
 * written. */
class Object016c7040 : public Counted00c14bc0 /* derived name */
{
  public:
    Object016c7040() : view(new Object00d25a10)
    {
        FUN_00d273a0(view, 0x4000);
    }

    virtual ~Object016c7040();

  private:
    Object00d25a10 *view; /* +0x10 */
};

#endif
