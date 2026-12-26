/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_idholder00abbfd0.h"

/* The names asked for are read through an int index under an unsigned
 * counter (`movsxd rbx, ecx` at each use). */
// NONMATCHING: 195 bytes for 195, 56 of 64 instructions alike. Left: registers alone: the stack's pointer
// and the depth change places (r9 and r8 at 0xabbfd1, here r8 and r9). The list's entry is a value
// read ahead of the walk over the names: read inside that walk, the block at 0xabc08f is missing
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
        const int id = holder->listAt(i);
        for (u32 j = 0; j < count; j++) {
            if (id == int(names[int(j)].index))
                return 1;
        }
    }
    return 0;
}
