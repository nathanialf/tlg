/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016c7020.h"
#include "tlg_game_vector.h"

/* derived names: FUN_00ce2e60 is this file's static initializer. It builds
 * the vector constants of tlg_game_vector.h into the file's own copies
 * (config/header_statics.base.txt), then three Object016c7020
 * (tlg_game_object016c7020.h), each registered with its complete destructor
 * (0x1331ee0), then an Object016d1dc0, its vtable alone, never registered
 * (its destructor is empty; cookbook 1195; the constructor is written, so
 * the vtable is stored at run time). Their readers are not traced
 * (0x5946430 is read by FUN_00cd7ee0). */

/* derived names: the class whose vtable is at 0x16d1dc0
 * (config/vtables.derived.base.txt, stored by FUN_00ce2e60): slots 0 and 1
 * its empty inline destructor's (0x1af750, 0x21a00), slot 2 FUN_013b0f00
 * (not traced; it tests its first argument for null) */
class Object016d1dc0 /* derived name */
{
  public:
    Object016d1dc0() {}

    virtual ~Object016d1dc0() {}

    virtual void FUN_013b0f00(void *argument); /* derived name; not traced */
};

Object016c7020 D_59460d0;
Object016c7020 D_59461f0;
Object016c7020 D_5946310;
Object016d1dc0 D_5946430;
