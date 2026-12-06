/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_block.h"
#include "tlg_game_stacks00c09610.h"

/* derived names (leaf_00c095e0.cpp): the machine and the call's argument */
struct Object00c08c00;   /* derived name */
struct Argument00c08c00; /* derived name */

void FUN_00c07990(Object00c08c00 *object, Argument00c08c00 *argument); /* derived name */
void FUN_00c08630(Object00c08c00 *object, Argument00c08c00 *argument); /* derived name */

/* derived names: a call of the machine's table as FUN_00c095e0: the holder
 * under the top of the second stack released (its block first), the top
 * kept (pushed back only when there was one), then its two arguments passed to FUN_00c07990 and FUN_00c08630 in
 * turn; returns 0 */
// NONMATCHING: in a mini with func_00503fb0.cpp and leaf_00ebf3f0.cpp (the release, which the
// link inlines; round 1216E) as the probe unit with the release defined: 56/76, 258 bytes against 256: the base indexes the second pop
// from the lowered top (`dec eax; movsxd rdx, eax; dec eax`) where the probe keeps the first
// index (`lea ecx, [rdx - 1]`, the second entry at +0x180). Round 847B
int FUN_00588fa0(Object00c08c00 *object, Argument00c08c00 *argument) /* derived name */
{
    Stacks00c09610 *self = reinterpret_cast<Stacks00c09610 *>(object);
    Holder00c09610 *keptHolder = self->popHolder();
    Holder00c09610 *holder = self->popHolder();
    if (keptHolder)
        self->pushHolder(keptHolder);
    if (holder) {
        FUN_00ebf3f0(holder->block);
        FUN_00ebf3f0(holder);
    }
    FUN_00c07990(object, argument);
    FUN_00c08630(object, argument);
    return 0;
}
