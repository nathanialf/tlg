/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_names013490a0.h"

/* derived names: the class whose vtable is at 0x16c72b8
 * (config/vtables.derived.base.txt, stored by FUN_00295700 and
 * FUN_01349f20): three slots, the destructors and hkReferencedObject's
 * 0x69a0. Its fields are traced only where the destructor tears them down:
 * nine names from +0x18 and an array of name records at +0x40 (each
 * destroyed by FUN_013490a0 out of line). The rest is not traced. */
class Object016c72b8 /* derived name */
{
  public:
    virtual ~Object016c72b8();
    virtual void slot2() const; /* derived name: 0x69a0; not traced */

  private:
    u8 unknown8[0x10];
    Name names18[9]; /* +0x18 */
    u8 unknown3c[0x4];
    Array01343a80<Names013490a0> records40; /* +0x40 */
};

/* derived name: FUN_01349f20, the base-object destructor (D2): the body is
 * empty; the records, then the names last to first. FUN_01349f00, slot 1,
 * is the deleting one. The destructor is the class's key function, so this
 * file emits the vtable. */
Object016c72b8::~Object016c72b8() {}

/* derived name: the complete destructor (D1) in slot 0, a jump to the D2:
 * the separate D1 the game compiler emits for an inline destructor (D45),
 * where this file's out-of-line one aliases D1 to D2. Kept as the call of
 * the class's destructor until the class's own unit is found. */
void FUN_01349ef0(Object016c72b8 *self) /* derived name */
{
    self->Object016c72b8::~Object016c72b8();
}
