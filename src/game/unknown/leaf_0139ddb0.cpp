/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_game_array.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"

/* derived names: the class whose vtable is at 0x16d01a8
 * (config/vtables.derived.base.txt, stored by FUN_00b8c400 and
 * FUN_0139dbd0): two slots, the destructors. Its fields are traced only
 * where the destructor tears them down, the last first: three Names from
 * +0x28c, an array of plain values at +0x140 (its block given back; the
 * element is not traced), a counted reference at +0x130 and a Name at
 * +0x8. The rest is not traced. */
class Object016d01a8 /* derived name */
{
  public:
    virtual ~Object016d01a8();

  private:
    Name name8; /* +0x8 */
    u8 unknownc[0x124];
    Ref00503fb0<Object016b9108> held130; /* +0x130 */
    u8 unknown138[0x8];
    Array05943280<u32> unknown140; /* +0x140 */
    u8 unknown158[0x134];
    Name name28c; /* +0x28c */
    Name name290; /* +0x290 */
    Name name294; /* +0x294 */
};

/* derived name: FUN_0139dbd0, the base-object destructor (D2): the body is
 * empty; the members go, the last first. FUN_0139ddc0, slot 1, is the
 * deleting one. The destructor is the class's key function, so this file
 * emits the vtable. */
Object016d01a8::~Object016d01a8() {}

/* derived name: the complete destructor (D1) in slot 0, a jump to the D2:
 * the separate D1 the game compiler emits for an inline destructor (D45),
 * where this file's out-of-line one aliases D1 to D2. Kept as the call of
 * the class's destructor until the class's own unit is found. */
void FUN_0139ddb0(Object016d01a8 *self) /* derived name */
{
    self->Object016d01a8::~Object016d01a8();
}
