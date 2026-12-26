/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_idholder00abbfd0.h"

/* The names asked for are read through an int index under an unsigned
 * counter (`movsxd rbx, ecx` at each use). */
// NONMATCHING: 191 bytes for 195, 54 of 64 instructions alike: the walk down the stack is the
// base's (its two arms are this one loop unswitched on the last parameter, then on the count of
// names). Left: the stack's pointer and the depth change places (r9 and r8 at 0xabbfd1, here r8 and
// r9), and the second walk's empty case has a block of its own in the base (0xabc08f)
int FUN_00abbfd0(IdHolder00abbfd0 *holder, const Name *names, u32 count,
                 int wholeStack) /* derived name */
{
    const int *stack = holder->stack;
    for (int i = holder->depth - 1; i >= 0; i--) {
        for (u32 j = 0; j < count; j++) {
            if (stack[i] == int(names[int(j)].index))
                return 1;
        }
        if (!wholeStack)
            break;
    }
    for (u32 i = 0; i < holder->count; i++) {
        for (u32 j = 0; j < count; j++) {
            if (holder->list[int(i)] == int(names[int(j)].index))
                return 1;
        }
    }
    return 0;
}
