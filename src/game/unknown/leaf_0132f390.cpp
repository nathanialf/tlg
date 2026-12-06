/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"

#include "tlg_game_commandbuffer.h"

/* derived names: bytes copied by the GPU from one address to another in DMA
 * packets (CommandBuffer01496a80::dmaData) of at most 0x1ffffc bytes each:
 * the whole packets with the control word 0x04004000, the last one, with
 * the rest (a whole packet's bytes when nothing is left over), with
 * 0x84004000; nothing for no bytes. The loop of AsyncCopyResource
 * (leaf_01302700.cpp) as a function of its own. */
// NONMATCHING: 326 bytes against 348 in a module of this unit and command_buffer.cpp (round 941C,
// 2 compiles): AsyncCopyResource's residual (leaf_01302700.cpp). The base's loop is not rotated: one
// header reads the end and the cursor for the room's test of both the loop's packet and the last
// one, counts (`inc r12d` from -1, LSR's post-increment form of a header exit) and leaves by `jae`;
// the addresses are stepped before the packet (`lea r8, [r14+0x1ffffc]`, r8 kept in the frame across
// the callback) and the last size is chosen and masked before the loop (`cmovne edx, ecx`, stored at
// -0x3c). Here the unit's LoopRotate makes a guard and a latch, each with its own copy of the reads.
// Measured: with the packet's body inline at the unit stage (a file-local copy of dmaData, not
// kept) the loop is rotated as well and the room's compare is hoisted with the reads (367 bytes), so
// the inlining stage is not what keeps the base's header whole. Lead: what leaves the loop's header
// not rotatable in the unit (LoopRotate's header limit of 16 counts a call by its arguments).
void FUN_0132f390(CommandBuffer01496a80 *buffer, u64 dst, u64 src, u32 bytes) /* derived name */
{
    if (bytes == 0)
        return;
    const u32 whole = bytes / 0x1ffffc;
    const u32 rest = bytes - whole * 0x1ffffc;
    const u32 packets = rest ? whole : whole - 1;
    const u32 last = rest ? rest : 0x1ffffc;
    for (u32 i = 0; i < packets; ++i) {
        buffer->dmaData(dst, src, 0x1ffffc, 0x04004000);
        dst += 0x1ffffc;
        src += 0x1ffffc;
    }
    buffer->dmaData(dst, src, last, 0x84004000);
}
