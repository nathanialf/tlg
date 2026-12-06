/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_node.h"

/* derived names: the class whose vtable is at 0x16cb8f8
 * (config/vtables.derived.base.txt, stored by FUN_00783b40, FUN_00f871d0
 * and FUN_0136b9f0): three slots, the destructors and hkReferencedObject's
 * 0x69a0. Its fields are traced only where the destructor tears them down:
 * an array at +0x10, a counted reference at +0x38 and three arrays from
 * +0x100, each array's block given back with no element destroyed (the
 * elements' type is not traced; int stands in). The rest is not
 * traced. */
class Object016cb8f8 /* derived name */
{
  public:
    virtual ~Object016cb8f8();
    virtual void slot2() const; /* derived name: 0x69a0; not traced */

  private:
    u8 unknown8[0x8];
    Array01343a80<int> values10; /* +0x10 */
    u8 unknown28[0x10];
    Ref00503fb0<Object016b9108> held38; /* +0x38: released by the destructor */
    u8 unknown40[0xc0];
    Array01343a80<int> values100; /* +0x100 */
    Array01343a80<int> values118; /* +0x118 */
    Array01343a80<int> values130; /* +0x130 */
};

/* derived name: FUN_0136b9f0, the base-object destructor (D2): the body is
 * empty; the members are released last to first. FUN_0136b9d0, slot 1, is
 * the deleting one. The destructor is the class's key function, so this
 * file emits the vtable. */
Object016cb8f8::~Object016cb8f8() {}

/* derived name: the complete destructor (D1) in slot 0, a jump to the D2:
 * the separate D1 the game compiler emits for an inline destructor (D45),
 * where this file's out-of-line one aliases D1 to D2. Kept as the call of
 * the class's destructor until the class's own unit is found. */
void FUN_0136b9c0(Object016cb8f8 *self) /* derived name */
{
    self->Object016cb8f8::~Object016cb8f8();
}
