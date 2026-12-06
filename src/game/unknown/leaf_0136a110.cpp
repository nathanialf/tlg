/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01368c90.h"
#include "tlg_game_node.h"
#include "tlg_game_object0134f620.h"

/* derived names: the class whose vtable is at 0x16cb788
 * (config/vtables.derived.base.txt, stored by FUN_01368dd0 and
 * FUN_0136a140): three slots, the destructors and hkReferencedObject's
 * 0x69a0. Its fields are traced only where the destructor tears them down,
 * the last first: an array of counted references at +0x2c0, a counted
 * reference at +0x290, an array of plain values at +0x1b0, a member with
 * its own destructor at +0x150, an array of plain values at +0x88, the
 * array of records at +0x70 and an array of counted references at +0x50.
 * The rest is not traced. */
class Object016cb788 /* derived name */
{
  public:
    virtual ~Object016cb788();
    virtual void slot2() const; /* derived name: 0x69a0; not traced */

  private:
    u8 unknown8[0x48];
    Object0134f620 held50; /* +0x50 */
    u8 unknown68[0x8];
    Array01368c90 records70;      /* +0x70 */
    Array05943280<u32> unknown88; /* +0x88 */
    u8 unknowna0[0xb0];
    Object0021e350 unknown150;     /* +0x150 */
    Array05943280<u32> unknown1b0; /* +0x1b0 */
    u8 unknown1c8[0xc8];
    Ref00503fb0<Object016b9108> held290; /* +0x290 */
    u8 unknown298[0x28];
    Object0134f620 held2c0; /* +0x2c0 */
};

/* derived name: FUN_0136a140, the base-object destructor (D2): the body is
 * empty; the members go, the last first, the first array's destructor a
 * jump. FUN_0136a120, slot 1, is the deleting one. The destructor is the
 * class's key function, so this file emits the vtable. */
Object016cb788::~Object016cb788() {}

/* derived name: the complete destructor (D1) in slot 0, a jump to the D2:
 * the separate D1 the game compiler emits for an inline destructor (D45),
 * where this file's out-of-line one aliases D1 to D2. Kept as the call of
 * the class's destructor until the class's own unit is found. */
void FUN_0136a110(Object016cb788 *self) /* derived name */
{
    self->Object016cb788::~Object016cb788();
}
