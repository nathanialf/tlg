/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_game_node.h"
#include "tlg_game_object05945a38.h"

/* derived name: the type of the object made at +0x140 (`mov rsi,
 * [0x59381a8]` before FUN_00cbc5a0 at 0xa8d891) */
extern Type00503fb0 *D_59381a8;

/* derived name: the made object's class, one over the reference's (`cmp
 * rcx, rbx` at 0xa8d8b4, the new pointer first); not traced */
struct Value00a8d7c0 : Object016b9108 {};

/* derived names: the object of the class whose vtable is at 0x16b2930
 * (stored by FUN_00a8b610, which calls this, as does FUN_00a8e440); only
 * the reference at +0x140 is traced here */
struct Owner00a8d7c0 { /* derived name */
    u8 unknown0[0x140];
    AtomicRef0045c470<Object016b9108> held140; /* +0x140 */
};

/* derived name: the reference at +0x140 emptied by compare-and-swap, then
 * set to a new object of the type at 0x59381a8 made under the empty name */
void FUN_00a8d7c0(Owner00a8d7c0 *self) /* derived name */
{
    self->held140.clear();
    self->held140.set(static_cast<Value00a8d7c0 *>(D_5945a38->object(Name(), D_59381a8)));
}
