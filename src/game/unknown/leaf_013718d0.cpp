/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016cc130.h"

/* derived names: the class whose vtable is at 0x16af0f8
 * (config/vtables.derived.base.txt, stored by FUN_0086aae0 and
 * FUN_013718e0), over Object016cc130 (tlg_game_object016cc130.h): its
 * destructor runs the locked arrays' destructor FUN_0134f620 on 35 arrays
 * of counted references, +0x388 down to +0x58, the first element of the
 * array at +0x70 formed before the last is destroyed (`lea r14,
 * [rbx+0x70]` at 0x13718fb), then the base's as a tail call. The rest is
 * not traced. */
class Object016af0f8 : public Object016cc130 /* derived name */
{
  public:
    virtual ~Object016af0f8();

  private:
    Array01343a80<Ref00503fb0<Object016b9108>> references58;     /* +0x58 */
    Array01343a80<Ref00503fb0<Object016b9108>> references70[34]; /* +0x70 to +0x388 */
};

/* derived name: FUN_013718e0, the base-object destructor (D2): the body is
 * empty. FUN_01371ab0, slot 1, is the deleting one. The destructor is the
 * class's key function, so this file emits the vtable. */
Object016af0f8::~Object016af0f8() {}

/* derived name: the complete destructor (D1) in slot 0, a jump to the D2:
 * the separate D1 the game compiler emits for an inline destructor (D45),
 * where this file's out-of-line one aliases D1 to D2. Kept as the call of
 * the class's destructor until the class's own unit is found. */
void FUN_013718d0(Object016af0f8 *self) /* derived name */
{
    self->Object016af0f8::~Object016af0f8();
}
