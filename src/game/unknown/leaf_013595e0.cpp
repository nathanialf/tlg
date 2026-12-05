/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016cb108.h"

/* derived names: slots 0 and 1 of Object016cb108's own vtable 0x16cb108:
 * its complete destructor, `jmp 0x1358d70`, and its deleting one, calling
 * 0x1358d70 before operator delete. In the base they are the inline
 * destructor's (D45: an inline destructor's D1 is a jump to its D2); the
 * base-object destructor 0x1358d70 is not written (tlg_game_object016cb108.h
 * declares it), so the two are reproduced here by a class derived from
 * Object016cb108 whose own destructor is defined empty out of line, until
 * 0x1358d70 is written and these become Object016cb108's own. */
class Object013595e0 : public Object016cb108 /* derived name */
{
  public:
    virtual ~Object013595e0();
};

Object013595e0::~Object013595e0() {}
