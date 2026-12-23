/* src/game/anzu/external/ps4/src/gnmx/: a file of the graphics
 * library (derived file name: the executable names only gfxcontext.cpp of them). */
#include "tlg_types.h"

#include "tlg_game_commandbuffer.h"

#include <algorithm>

/* derived names: the part of JsComputeContext from its +0x50 on, as the
 * command buffer's reserve callback gets it (FUN_012ffc30 stores the
 * callback at the buffer's +0x18 and this address at its +0x20): a callback
 * for a full buffer and its data, the command buffer, the start of the
 * words not yet handed over, the real end of the memory, and up to sixteen
 * ranges of words (start and size, from the buffer's start) with their
 * count. tlg_game_jscomputecontext.h has the same fields flat in the class
 * (commands at +0x60, unknown1bd8, commandLimit, unknown1bf8, unknown1c78);
 * this view is the unit's own until the class holds it as one member. */
/* derived name: the command buffer as the contexts hold it, 0x40 bytes */
struct ContextBuffer0132a300 : CommandBuffer01496a80 {
    u8 unknown28[0x40 - 0x28];
};

struct ComputeContext0132a300 { /* derived name */

    struct Range { /* derived name */
        u32 start;
        u32 size;
    };

    bool (*bufferFull)(ComputeContext0132a300 *context, CommandBuffer01496a80 *buffer, u32 dwords,
                       void *userData);
    void *bufferFullData;           /* +0x8 */
    ContextBuffer0132a300 commands; /* +0x10 */
    u8 unknown50[0x1b88 - 0x50];
    u32 *rangeStart;  /* +0x1b88 */
    const u32 *limit; /* +0x1b90 */
    u8 unknown1b98[0x10];
    Range ranges[16]; /* +0x1ba8 */
    u32 rangeCount;   /* +0x1c28 */
};

/* derived name: the compute context's answer when its command buffer has
 * fewer words left than a packet needs. When the buffer is the context's
 * own and the words would pass the real end, the full-buffer callback
 * answers (false with none). Else the words written since the last range
 * become a range (false when sixteen are held) and the buffer's end moves
 * to 0xfffff words past the cursor, at most the real end. */
bool FUN_0132a300(CommandBuffer01496a80 *buffer, u32 dwords, void *userData) /* derived name */
{
    ComputeContext0132a300 &context = *static_cast<ComputeContext0132a300 *>(userData);
    if (static_cast<void *>(buffer) == &context.commands &&
        context.commands.cursor + dwords > context.limit) {
        if (context.bufferFull)
            return context.bufferFull(&context, buffer, dwords, context.bufferFullData);
        return false;
    }
    if (context.rangeCount >= 16)
        return false;
    context.ranges[context.rangeCount].start = u32(context.rangeStart - context.commands.begin);
    context.ranges[context.rangeCount].size = u32(context.commands.cursor - context.rangeStart);
    context.rangeCount++;
    context.rangeStart = context.commands.cursor;
    context.commands.end =
        std::min(context.commands.cursor + 0xfffff, const_cast<u32 *>(context.limit));
    return true;
}
