/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"

#include "tlg_game_assert.h"
#include "tlg_game_commandbuffer.h"
#include "tlg_game_jscomputecontext.h"

/* Submit, named by its check (JsComputeContext.cpp:524): the caller's label
 * set to 0x11, the end-of-shader RELEASE_MEM (0xc0054902) that has the GPU
 * write 1 to it, the WAIT_REG_MEM (0xc0053c00) for that value and the
 * WRITE_DATA of 0x10 to it, each packet when there is room; then the bytes written since the
 * last submission handed to the compute queue (the count of words in 32
 * bits, times four: `and eax, -4` at 0x130304b) and the start moved to the
 * write position. */
// NONMATCHING: 155/163 in a probe with command_buffer.cpp and the report's units (round 1112S), same size: the stack
// slots. The base shares one slot (rbp-0x230) between the value written last, the submitted address and the
// report's 512-byte buffer, the size at rbp-0x234 (frame 0x220); here the value and the address keep slots of their
// own (frame 0x230), their lifetimes reaching the report. Measured: the value and the packets as an inline member of
// the class shares the value's slot and gives the base's offset for it (157/163, the address still apart), so
// each of the two locals is a local of an inlined function in the base; not kept, a helper with one call site.
// Round 1118S, measured: the work (from the label's store to the start's move) in a block ending before the
// report gives 157/163, same size: the value then shares the buffer's slot, the address still apart, because the
// value's lifetime reaches the end of the block and so covers the address's. The base's three-way sharing needs
// the value dead after the WRITE_DATA and the address dead after the submission: two scopes, each the body of an
// inlined callee taking its argument by value (not kept: a block to move a live range is a crutch).
void JsComputeContext::Submit(volatile u64 *handle)
{
    *handle = 0x11;
    const u64 signaled = 0x10;
    const u64 address = reinterpret_cast<u64>(handle);

    if (commands.remaining() >= 7 || commands.reserve(&commands, 7, commands.userData)) {
        const u32 low = u32(address);
        const u32 high = u32(address >> 32);
        u32 *packet = commands.cursor;
        packet[0] = 0xc0054902;
        packet[1] = 0x3862f;
        packet[2] = 0x43000000;
        packet[3] = low;
        packet[4] = high;
        packet[5] = 1;
        packet[6] = 0;
        commands.cursor += 7;
    }

    if (commands.remaining() >= 7 || commands.reserve(&commands, 7, commands.userData)) {
        const bool memory = address > 0xffff;
        const u64 mask = memory ? 0xfffffffc : 0xffff;
        const u32 low = u32(address & mask);
        const u32 high = u16(address >> 32);
        u32 *packet = commands.cursor;
        packet[0] = 0xc0053c00;
        packet[1] = u32(memory) << 4 | 3;
        packet[2] = low;
        packet[3] = high;
        packet[4] = 1;
        packet[5] = 0xffffffff;
        packet[6] = 0xa;
        commands.cursor += 7;
    }

    commands.writeData(address, reinterpret_cast<const u32 *>(&signaled), 2);

    void *start = commandStart;
    u32 size = static_cast<u32>(commands.cursor - commandStart) * sizeof(u32);
    const sce::Gnmx::ComputeQueue::SubmissionStatus state =
        computeQueue.FUN_0132a410(1, &start, &size);
    commandStart = commands.cursor;
    ANZU_ASSERT(JS_COMPUTE_CONTEXT_CPP, 524, state == sce::Gnmx::ComputeQueue::kSubmitOK);
}
