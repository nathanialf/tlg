/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b0ea0.h"

/* derived names: an entry with a pool of its own and no items, its source the
 * one that answers constants */
Object016b0ea0::Object016b0ea0(Owner00967fc0 *owner, unsigned index, unsigned count)
    : EntryBase0092cec0(owner), owner30(owner), pool(new Object016ccc70), source(0), unknowna0(0),
      unknownd8(0), state(index, count)
{
    static Object016b0ec0 D_5821028;
    source = &D_5821028;
}

/* The destructor (the key function; FUN_0092d4d0 the deleting one) has an
 * empty body: its members are released last first. */
Object016b0ea0::~Object016b0ea0() {}
