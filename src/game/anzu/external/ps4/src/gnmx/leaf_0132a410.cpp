/* src/game/anzu/external/ps4/src/gnmx/: a file of the graphics
 * library (derived file name: the executable names only gfxcontext.cpp of them). */
#include "tlg_game_jscomputecontext.h"
#include "tlg_sce_gnm.h"

namespace sce
{
namespace Gnmx
{
/* derived name: one INDIRECT_BUFFER packet per buffer into the ring, when
 * the room the GPU has not yet read holds them all: up to the ring's end,
 * then from its start again; the queue told where the words end */
ComputeQueue::SubmissionStatus ComputeQueue::FUN_0132a410(u32 count, void **addresses, u32 *sizes)
{
    CommandBuffer01496a80 &commands = ring;
    const u32 size = static_cast<u32>(commands.end - commands.begin);
    const u32 read = *readOffset;
    const u32 written = static_cast<u32>(commands.cursor - commands.begin);
    int room = static_cast<int>(read - written) - 1;
    room += (room >> 31) & size;
    if (static_cast<u32>(room) / 4 < count)
        return kSubmitFailQueueIsFull;
    const u32 untilEnd = (size - written) / 4;
    u32 i = 0;
    if (untilEnd > count) {
        for (; i < count; ++i)
            callBuffer(addresses[i], sizes[i] / 4);
    } else {
        for (; i < untilEnd; ++i)
            callBuffer(addresses[i], sizes[i] / 4);
        commands.cursor = commands.begin;
        commands.end = commands.begin + ringSize;
        for (; i < count; ++i)
            callBuffer(addresses[i], sizes[i] / 4);
    }
    sceGnmDingDong(queue, static_cast<u32>(commands.cursor - commands.begin));
    return kSubmitOK;
}
} // namespace Gnmx
} // namespace sce
