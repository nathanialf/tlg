/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b2930.h"
#include "tlg_game_object05945a38.h"

/* derived name: the type of the object made at +0x140 (`mov rsi,
 * [0x59381a8]` before FUN_00cbc5a0 at 0xa8d891) */
extern Type00503fb0 *D_59381a8;

/* derived name: the made object's class, one over the reference's (`cmp
 * rcx, rbx` at 0xa8d8b4, the new pointer first); not traced */
struct Value00a8d7c0 : Object016b9108 {};

/* derived name: the instance set at +0x140 emptied by compare-and-swap,
 * then set to a new object of the type at 0x59381a8 made under the empty
 * name (called by the constructor, FUN_00a8b610, and by FUN_00a8e440) */
void FUN_00a8d7c0(Object016b2930 *self) /* derived name */
{
    self->bhvNodeInstanceSet.clear();
    self->bhvNodeInstanceSet.set(
        static_cast<Value00a8d7c0 *>(D_5945a38->object(Name(), D_59381a8)));
}
