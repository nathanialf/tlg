/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_jscomputecontext.h"
#include "tlg_sce_gnm.h"

namespace sce
{
namespace Gnmx
{
/* derived name: one INDIRECT_BUFFER packet per buffer into the ring, when
 * the room the GPU has not yet read holds them all: up to the ring's end,
 * then from its start again; the queue told where the words end */
// NONMATCHING: 685 against 603 bytes: the room, the test and each packet are the base's; the
// base's three loops keep their test at the header (`test esi, esi; je` with the count spilled,
// `cmp r15, r14; jae` over an index from untilEnd), ours are rotated with a guard and counted down
ComputeQueue::SubmissionStatus ComputeQueue::FUN_0132a410(u32 count, void **addresses, u32 *sizes)
{
    const u32 written = static_cast<u32>(ring.cursor - ring.begin);
    const u32 size = static_cast<u32>(ring.end - ring.begin);
    int room = static_cast<int>(*readOffset - written) - 1;
    room += (room >> 31) & size;
    if (static_cast<u32>(room) / 4 < count)
        return kSubmitFailQueueIsFull;
    const u32 untilEnd = (size - written) / 4;
    if (untilEnd > count) {
        for (u32 i = 0; i < count; ++i)
            callBuffer(addresses[i], sizes[i] / 4);
    } else {
        for (u32 i = 0; i < untilEnd; ++i)
            callBuffer(addresses[i], sizes[i] / 4);
        ring.cursor = ring.begin;
        ring.end = ring.begin + ringSize;
        for (u32 i = untilEnd; i < count; ++i)
            callBuffer(addresses[i], sizes[i] / 4);
    }
    sceGnmDingDong(queue, static_cast<u32>(ring.cursor - ring.begin));
    return kSubmitOK;
}
} // namespace Gnmx
} // namespace sce
