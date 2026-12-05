/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_idholder00abbfd0.h"

/* the names asked for, read through an int index under an unsigned counter
 * (`movsxd rbx, ecx` at each use) */
static inline bool isAsked(const Name *names, u32 count, int id) /* derived name */
{
    for (u32 i = 0; i < count; i++) {
        if (id == int(names[int(i)].index))
            return true;
    }
    return false;
}

// NONMATCHING: one walk down the stack that stops after the top entry unless the whole stack
// is asked for: the base's two arms are this loop unswitched (the latch `cmp r10, 1; jg` and the
// count of ids tested before the depth in each arm come out of it). Left: the base unswitches on
// the last parameter first and on the count of ids in each copy (`test ecx, ecx` first, then
// `test edx, edx` in both arms), the build on the count first (`test edx, edx` at the entry), its
// test the earlier block of the loop; and the base loads the stack's pointer at the entry
int FUN_00abbfd0(IdHolder00abbfd0 *holder, const Name *names, u32 count,
                 int wholeStack) /* derived name */
{
    for (int i = holder->depth - 1; i >= 0; i--) {
        if (isAsked(names, count, holder->stack[i]))
            return 1;
        if (!wholeStack)
            break;
    }
    for (u32 i = 0; i < holder->count; i++) {
        if (isAsked(names, count, holder->listAt(i)))
            return 1;
    }
    return 0;
}
