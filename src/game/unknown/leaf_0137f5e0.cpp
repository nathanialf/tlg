/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_node.h"

/* derived names: the class whose vtable is at 0x16ccf38
 * (config/vtables.derived.base.txt, stored by FUN_00958ef0 and
 * FUN_0137f610): three slots, the destructors and hkReferencedObject's
 * 0x69a0. Its fields are traced only where the destructor tears them down:
 * counted references at +0x10 and +0x58 (tlg_game_node.h's Ref00503fb0).
 * The rest is not traced. */
class Object016ccf38 /* derived name */
{
  public:
    virtual ~Object016ccf38();
    virtual void slot2() const; /* derived name: 0x69a0; not traced */

  private:
    u8 unknown8[0x8];
    Ref00503fb0<Object016b9108> held10; /* +0x10: released by the destructor */
    u8 unknown18[0x40];
    Ref00503fb0<Object016b9108> held58; /* +0x58: released by the destructor */
};

/* derived name: FUN_0137f610, the base-object destructor (D2): the body is
 * empty; the references are released last to first. FUN_0137f5f0, slot 1,
 * is the deleting one. The destructor is the class's key function, so this
 * file emits the vtable. */
Object016ccf38::~Object016ccf38() {}

/* derived name: the complete destructor (D1) in slot 0, a jump to the D2:
 * the separate D1 the game compiler emits for an inline destructor (D45),
 * where this file's out-of-line one aliases D1 to D2. Kept as the call of
 * the class's destructor until the class's own unit is found. */
void FUN_0137f5e0(Object016ccf38 *self) /* derived name */
{
    self->Object016ccf38::~Object016ccf38();
}
