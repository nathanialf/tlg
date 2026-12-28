/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b85e0.h"

/* derived names: a node's rotation and place in the world, each read under
 * the node's spin lock at +0x2c and copied to the caller's value (`vmovups`
 * of +0x140 and of +0x120 into [rdi], the node in rsi; nothing returned):
 * FUN_01350fa0 (called at 0x457792 and 0x48695b) and FUN_01352bb0 (0x484ccd,
 * 0x489777, 0x4ad1f1 and more). The values are 16-byte aligned in the node
 * (other functions read +0x120 with `vmovaps`, 0x457782), the copies here
 * unaligned on both sides. */
void FUN_01350fa0(Float4 &value, Object016b85e0 *self) /* derived name */
{
    self->lock2c.lock();
    value = self->unknown140.xyzw.unaligned();
    self->lock2c.unlock();
}

void FUN_01352bb0(Float4 &value, Object016b85e0 *self) /* derived name */
{
    self->lock2c.lock();
    value = self->unknown120.unaligned();
    self->lock2c.unlock();
}
