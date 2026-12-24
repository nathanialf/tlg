/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_types.h"

/* derived names: a stream of bytes being written: the bytes at +0x0 and at
 * +0x18 the largest alignment asked of it so far. */
struct Stream00c24ff0 {      /* derived name */
    Array05943280<u8> bytes; /* +0x0 */
    unsigned alignment;      /* derived name: +0x18 */
};

/* derived name: the stream padded with zero bytes to a multiple of 32
 * bytes, which becomes its alignment unless a larger one was asked before.
 * Called from FUN_00cfcfe0. */
// NONMATCHING: 8/73 (243 bytes, base 249): the padding's arithmetic. The base works out
// the bytes written as `back + (1 - begin)` (`lea rcx, [rcx+rax]; mov edx, 1; sub rdx, rax;
// add rdx, rcx`, the index `size - 1` unsigned: equal here), adds 0x10000001f and masks with
// -32 in 64 bits (`lea rbx, [r15+rdx+0x20]` with 0xffffffff hoisted, shared with the memset
// size's mask; `and rbx, -0x20`); the build folds the difference to `lea rcx, [rax+rcx+1]`,
// adds 31 and hoists 0xffffffe0. The growth, the memset and the alignment's maximum follow.
// Lead, not shown: the alignment a `size_t` parameter that is 32 only at the link (four calls, all in
// FUN_00cfcfe0, none sets `esi`): the mask is then -32 in 64 bits and the -1 may be cut to 0xffffffff first.
// Round 2436E: with the parameter the mask's `0 - alignment` stands in the IR, but the function stayed external in
// the mini and the 32 did not reach it; the difference written `last - begin + 1` cancels `begin`: refuted.
void FUN_00c24ff0(Stream00c24ff0 *self)
{
    const int size = self->bytes.size();
    const long written = &self->bytes.at(self->bytes.size() - 1) + 1 - self->bytes.begin();
    const unsigned pad = ((written + 32 - 1) & ~(32 - 1)) - written;
    if (pad) {
        self->bytes.addDefault(pad);
        memset(&self->bytes.at(size), 0, pad);
    }
    self->alignment = self->alignment > 32 ? self->alignment : 32;
}
