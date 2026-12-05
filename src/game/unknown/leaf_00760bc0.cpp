/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */

#include "tlg_game_object013d35e0.h"

/* derived names: the complete destructor of a class derived from
 * Object016a76f8 (the class whose destructor is 0x204320), its own body
 * empty, so the base destructor runs as a tail call; slot 0 of the vtable at
 * 0x16ac868 (stored by FUN_007609e0), slot 1 (0x760bd0) the deleting
 * destructor calling 0x204320 before operator delete. Its own destructor is
 * defined empty out of line. */
class Object00760bc0 : public Object016a76f8 /* derived name */
{
  public:
    virtual ~Object00760bc0();
};

Object00760bc0::~Object00760bc0() {}
