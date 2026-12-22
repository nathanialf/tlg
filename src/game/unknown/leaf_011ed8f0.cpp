/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object0098dc40.h"

struct Object011ed8f0 { /* derived name */
    u8 unknown0[0x10];
    Vec4 unknown10; /* +0x10 */
    int unknown20;  /* +0x20 */
    u8 unknown24[0x4];
    Object0098dc40 *target; /* +0x28 */
};

/* derived name: the target's entries emptied (the block kept), its vectors
 * set from the object's vector at +0x10 and int at +0x20, its references
 * emptied, then the target handed to FUN_0098de00 and FUN_0098e470, each
 * with 0, and to FUN_01382430 (a tail call). FUN_00d68e90 is the same
 * emptying over one object. No caller is traced. */
void FUN_011ed8f0(Object011ed8f0 *self) /* derived name */
{
    Object0098dc40 *target = self->target;
    target->faces.removeAll();
    target->setBox(self->unknown10, _mm_castsi128_ps(_mm_set1_epi32(self->unknown20)));
    target->references.removeAll();
    FUN_0098de00(target, 0);
    FUN_0098e470(target, 0);
    FUN_01382430(target);
}
