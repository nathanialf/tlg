/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016cc130.h"

/* derived names: the class whose vtable is at 0x16af1b8
 * (config/vtables.derived.base.txt, stored by FUN_00871730 and
 * FUN_01372190), over Object016cc130 (tlg_game_object016cc130.h): its
 * destructor releases four counted references, +0x88 down to +0x70, then
 * runs the base's as a tail call. The rest is not traced. */
class Object016af1b8 : public Object016cc130 /* derived name */
{
  public:
    virtual ~Object016af1b8();

  private:
    u8 unknown58[0x18];
    Ref00503fb0<Object016b9108> unknown70[4]; /* +0x70 */
};

/* derived name: FUN_01372190, the base-object destructor (D2): the body is
 * empty. FUN_013723c0, slot 1, is the deleting one. The destructor is the
 * class's key function, so this file emits the vtable. */
Object016af1b8::~Object016af1b8() {}

/* derived name: the complete destructor (D1) in slot 0, a jump to the D2:
 * the separate D1 the game compiler emits for an inline destructor (D45),
 * where this file's out-of-line one aliases D1 to D2. Kept as the call of
 * the class's destructor until the class's own unit is found. */
void FUN_01372180(Object016af1b8 *self) /* derived name */
{
    self->Object016af1b8::~Object016af1b8();
}
