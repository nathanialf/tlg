/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object013b9d70.h"

/* 0xd5f7d0: the members empty, then the mutex at +0x170 made */
Object016ba8e0::Object016ba8e0()
    : unknown128(0), unknown12c(1.0f), unknown130(false), unknown131(false), unknown134(0),
      unknown138(false), unknown13c(0), unknown140(0), unknown14c(0), unknown150(0), unknown154(0),
      unknown158(0), unknown160(0)
{
    mutex170.create("mutex");
    unknown188 = 0;
}

/* derived names: the complete destructor of a class derived from the one
 * whose destructor is 0x13b9d70, its own body empty, so the base destructor
 * runs as a tail call; slot 0 of the vtable at 0x16ba8e0 (stored by
 * FUN_00d5f7d0 0x13b9d70), slot 1 (0x13ba170) the deleting destructor calling
 * 0x13b9d70 before operator delete. The class form: Object013b9d60 derives
 * from Object016ba8e0, whose destructor is the one at 0x13b9d70 (its row
 * named for it, D15), and its own destructor is defined empty out of line. */
class Object013b9d60 : public Object016ba8e0 /* derived name */
{
  public:
    virtual ~Object013b9d60();
};

Object013b9d60::~Object013b9d60() {}

/* derived name: the base's destructor, 0x13b9d70: its body empty, the
 * members destroyed last first (the mutex at +0x170, the reference, the
 * arrays, the mutex at +0x8) */
Object016ba8e0::~Object016ba8e0() {}
