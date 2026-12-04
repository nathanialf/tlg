/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b93f8.h"

/* derived names: the class whose vtable is at 0x16be490
 * (config/vtables.derived.base.txt, stored by its constructor FUN_00e98bf0
 * and its destructors FUN_00e98f30 and FUN_00e990f0), derived from
 * Object016b93f8: six arrays from +0x418 whose elements need no destructor.
 * The one object of the class is the one D_5a8dbc0 points at: its
 * destructor clears that pointer first, then the arrays are released, last
 * first, and the base's destructor (FUN_00cd8720) runs as a tail call. The
 * destructor is the class's key function, so this file emits the vtable;
 * FUN_00e990f0, slot 1, is the deleting one. */
class Object016be490 : public Object016b93f8 /* derived name */
{
  public:
    virtual ~Object016be490();

  private:
    u8 unknown3d0[0x48];
    Array05943280<u32> array418; /* +0x418 */
    Array05943280<u32> array430; /* +0x430 */
    Array05943280<u32> array448; /* +0x448 */
    Array05943280<u32> array460; /* +0x460 */
    Array05943280<u32> array478; /* +0x478 */
    Array05943280<u32> array490; /* +0x490 */
};

extern Object016be490 *D_5a8dbc0; /* the class's one object */

Object016be490::~Object016be490()
{
    D_5a8dbc0 = 0;
}
