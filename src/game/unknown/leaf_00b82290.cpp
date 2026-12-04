/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b6dc8.h"

/* derived names: the class whose vtable is at 0x16b6ee8
 * (config/vtables.derived.base.txt), over Object016b6dc8 with slot 9 its
 * own (FUN_00b823a0, not written). Its destructor is empty and defined here,
 * the class's key function: the vtable's slot 0 is the base's complete
 * destructor (0xb7f5f0, the empty destructor an alias of it) and the
 * deleting one, FUN_00b82290 in slot 1, holds the base's body. */
class Object016b6ee8 : public Object016b6dc8 /* derived name */
{
  public:
    virtual ~Object016b6ee8();
    virtual Result016b6dc8_9 slot9();
};

Object016b6ee8::~Object016b6ee8() {}
