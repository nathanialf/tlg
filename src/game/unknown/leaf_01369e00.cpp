/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01368c90.h"
#include "tlg_game_node.h"
#include "tlg_game_object0134f620.h"

/* derived names: the class whose vtable is at 0x16cb738
 * (config/vtables.derived.base.txt, stored by FUN_013695d0 and
 * FUN_01369e30): three slots, the destructors and hkReferencedObject's
 * 0x69a0. Its fields are traced only where the destructor tears them down,
 * the last first: a counted reference at +0x260, arrays of plain values at
 * +0x248 and +0x230, a member with its own destructor at +0x1d0, arrays of
 * plain values at +0x1b8 and +0xa8, the array of records at +0x90, an
 * array of names at +0x70, an array of counted references at +0x58 and an
 * array of plain values at +0x28. The rest is not traced. */
class Object016cb738 /* derived name */
{
  public:
    virtual ~Object016cb738();
    virtual void slot2() const; /* derived name: 0x69a0; not traced */

  private:
    u8 unknown8[0x20];
    Array05943280<u32> unknown28; /* +0x28 */
    u8 unknown40[0x18];
    Object0134f620 held58;       /* +0x58 */
    Array05943280<Name> names70; /* +0x70 */
    u8 unknown88[0x8];
    Array01368c90 records90;      /* +0x90 */
    Array05943280<u32> unknowna8; /* +0xa8 */
    u8 unknownc0[0xf8];
    Array05943280<u32> unknown1b8;       /* +0x1b8 */
    Object0021e350 unknown1d0;           /* +0x1d0 */
    Array05943280<u32> unknown230;       /* +0x230 */
    Array05943280<u32> unknown248;       /* +0x248 */
    Ref00503fb0<Object016b9108> held260; /* +0x260 */
};

/* derived name: FUN_01369e30, the base-object destructor (D2): the body is
 * empty; the members go, the last first. FUN_01369e10, slot 1, is the
 * deleting one. The destructor is the class's key function, so this file
 * emits the vtable. */
Object016cb738::~Object016cb738() {}

/* derived name: the complete destructor (D1) in slot 0, a jump to the D2:
 * the separate D1 the game compiler emits for an inline destructor (D45),
 * where this file's out-of-line one aliases D1 to D2. Kept as the call of
 * the class's destructor until the class's own unit is found. */
void FUN_01369e00(Object016cb738 *self) /* derived name */
{
    self->Object016cb738::~Object016cb738();
}
