/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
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
struct ComputeContext0132a300 { /* derived name */

    struct Range { /* derived name */
        u32 start;
        u32 size;
    };

    bool (*bufferFull)(ComputeContext0132a300 *context, CommandBuffer01496a80 *buffer, u32 dwords,
                       void *userData);
    void *bufferFullData;           /* +0x8 */
    CommandBuffer01496a80 commands; /* +0x10 */
    u8 unknown38[0x1b88 - 0x38];
    u32 *rangeStart; /* +0x1b88 */
    u32 *limit;      /* +0x1b90 */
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
// NONMATCHING: the base keeps std::min's two pointers on the stack under the guard, each behind a
// second slot holding its address, and loads through the select twice (`cmovb rsi, rax; mov rax,
// [rsi]; mov rax, [rax]`, 0x132a3b3 to 0x132a3e6): JsComputeContext::Reset's line
// (leaf_01302bb0.cpp, leaf_013c99b0.cpp's class one level deeper); here SROA speculates the loads
// and keeps one level only (the sum's slot against the field's own address, as two arms). 204
// bytes for 267, round 1666E, 1 compile. Second residual: the first test's operands, the base
// `cmp buffer, &commands` (0x132a31b) where the build has `cmp &commands, buffer` (InstCombine
// puts an argument on the right of an instruction; either spelling of the source gives the same):
// in the base's IR the buffer's side was not a bare argument (a conversion kept to the last
// InstCombine; the context's buffer a type of its own would be one reading; not compiled). The
// other instructions are the base's in the base's order.
bool FUN_0132a300(CommandBuffer01496a80 *buffer, u32 dwords, void *userData) /* derived name */
{
    ComputeContext0132a300 &context = *static_cast<ComputeContext0132a300 *>(userData);
    if (buffer == &context.commands && context.commands.cursor + dwords > context.limit) {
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
    context.commands.end = std::min(context.commands.cursor + 0xfffff, context.limit);
    return true;
}
