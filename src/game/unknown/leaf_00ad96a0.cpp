/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016cb108.h"

/* derived names: the complete destructor of a class derived from the one
 * whose destructor is 0x1358d70, its own body empty, so the base destructor
 * runs as a tail call; slot 0 of the vtable at 0x16b3b68 (stored by no
 * constructor listed), slot 1 (0xad96b0) the deleting destructor calling
 * 0x1358d70 before operator delete. The class form: Object00ad96a0 derives
 * from Object016cb108, whose base-object destructor is the one at 0x1358d70,
 * and its own destructor is defined empty out of line. */
class Object00ad96a0 : public Object016cb108 /* derived name */
{
  public:
    virtual ~Object00ad96a0();
};

Object00ad96a0::~Object00ad96a0() {}
