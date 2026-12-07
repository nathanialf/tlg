/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"

#include "tlg_game_commandbuffer.h"
#include "tlg_game_jsbuffer.h"
#include "tlg_game_jsdevicecontext.h"
#include "tlg_sce_gnm.h"

/* derived names: the dispatch of slot 11 (leaf_01313f00.cpp) with its
 * groups in the buffer: PrepareDispatch first, then the buffer's memory set as
 * the base address of the indirect arguments (the SET_BASE packet
 * 0xc0021102, index 1, the address aligned to eight bytes and its bits 32 to
 * 39) and the two-word packet 0xc0004200, each when there is room; then
 * FUN_0132eb10 for the member at +0x4aa8 and the indirect dispatch at the
 * offset, as slot 11 closes its own (the member's 0xc0008500 when the byte at
 * +0x13005 is set), the dispatches counted. The byte at +0x13029 is read
 * before the room is made and the word at +0x47e8 after it, the byte's
 * shift written last (the `or` tied to the shifted byte, 0x1313e86). */
void JsDeviceContext::DispatchIndirect(JsBuffer *pBufferForArgs, u32 AlignedByteOffsetForArgs)
{
    PrepareDispatch();
    const u64 address = reinterpret_cast<u64>(pBufferForArgs->entry30);
    if (commands.remaining() >= 4 || commands.reserve(&commands, 4, commands.userData)) {
        u32 *packet = commands.cursor;
        packet[0] = 0xc0021102;
        packet[1] = 1;
        packet[2] = static_cast<u32>(address) & 0xfffffff8;
        packet[3] = static_cast<u8>(address >> 32);
        commands.cursor += 4;
    }
    if (commands.remaining() >= 2 || commands.reserve(&commands, 2, commands.userData)) {
        u32 *packet = commands.cursor;
        packet[0] = 0xc0004200;
        packet[1] = 0;
        commands.cursor += 2;
    }
    FUN_0132eb10(&member4aa8);
    const u32 mode = member4aa8.csBits;
    if (commands.remaining() >= 7 || commands.reserve(&commands, 7, commands.userData)) {
        const u32 low = unknown47e8 & 1;
        if (sceGnmDispatchIndirect(commands.cursor, 7, AlignedByteOffsetForArgs,
                                   (mode << 3) | low) == 0)
            commands.cursor += 7;
    }
    if (member4aa8.flagse55d & 1) {
        CommandBuffer01496a80 &member = *member4aa8.commands;
        if (member.remaining() >= 2 || member.reserve(&member, 2, member.userData)) {
            u32 *packet = member.cursor;
            packet[0] = 0xc0008500;
            packet[1] = 0;
            member.cursor += 2;
        }
        member4aa8.flagse55d = 0;
        member4aa8.unknowne55e = true;
    }
    ++dispatches;
}
