/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_stream00c24ff0.h"

/* derived name: the stream padded with zero bytes to a multiple of 32
 * bytes, which becomes its alignment unless a larger one was asked before.
 * Called from FUN_00cfcfe0. */
// NONMATCHING: 8/73 (243 bytes, base 249): the padding's arithmetic. The base works out
// the bytes written as `back + (1 - begin)` (`lea rcx, [rcx+rax]; mov edx, 1; sub rdx, rax;
// add rdx, rcx`, the index `size - 1` unsigned: equal here), adds 0x10000001f and masks with
// -32 in 64 bits (`lea rbx, [r15+rdx+0x20]` with 0xffffffff hoisted, shared with the memset
// size's mask; `and rbx, -0x20`); the build folds the difference to `lea rcx, [rax+rcx+1]`,
// adds 31 and hoists 0xffffffe0. The growth, the memset and the alignment's maximum follow.
// The alignment a `size_t` parameter (rounds 2436E and 2440E): refuted, with its caller FUN_00cfcfe0 written too the
// 32 does not reach it at the link (read from `rsi`, 256 bytes). The difference written `last - begin + 1` cancels
// `begin`: refuted.
void FUN_00c24ff0(Stream00c24ff0 *self)
{
    const int size = self->size();
    const long written = &self->at(self->size() - 1) + 1 - self->begin();
    const unsigned pad = ((written + 32 - 1) & ~(32 - 1)) - written;
    if (pad) {
        self->addDefault(pad);
        memset(&self->at(size), 0, pad);
    }
    self->alignment = self->alignment > 32 ? self->alignment : 32;
}
