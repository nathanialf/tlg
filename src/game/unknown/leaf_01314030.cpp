/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"

#include "tlg_game_commandbuffer.h"
#include "tlg_game_jsdevicecontext.h"
#include "tlg_sce_gnm.h"

/* derived name: slot 15: a label of eight bytes embedded behind a NOP packet
 * (its first dword aligned to eight bytes, as DispatchAndWait's,
 * leaf_01301c00.cpp) set to 0; an end-of-shader packet (0xc0034802, event
 * 0x2f) has the GPU write 1 to it when the compute shaders are done, a
 * WAIT_REG_MEM packet (0xc0053c00) waits for it to read 1, and an
 * ACQUIRE_MEM packet (0xc0055800) follows. The end-of-shader packet's five
 * words are written twice, the second time from the cursor read again, as
 * at every site of that packet in the base (0x1313790, 0x131a010,
 * 0x131b8b0, ...). A packet with no room is dropped. */
/* Equal in a module with command_buffer.cpp (round 1778D): the ACQUIRE_MEM packet is the buffer's
 * out-of-line acquireMem() (tlg_game_commandbuffer.h), inlined by the link. */
void JsDeviceContext::waitForCompute()
{
    COMMAND_BUFFER_WAIT_FOR_COMPUTE(context.commands, 0x80400000);
}

/* derived name: slot 10: slot 11's dispatch (leaf_01313f00.cpp), then the
 * wait for it (slot 15) before the counts */
/* Equal in a module with command_buffer.cpp (round 1779E): the buffer's reference is bound after
 * PrepareDispatch() as the base forms its address there (0x13137c5, kept in the frame), and the
 * modifier is Dispatch's form (leaf_01313f00.cpp). */
void JsDeviceContext::DispatchAndWait(u32 groupsX, u32 groupsY, u32 groupsZ)
{
    if (!groupsX)
        return;
    PrepareDispatch();
    CommandBuffer01496a80 &buffer = context.commands;
    FUN_0132eb10(&context.member);
    const u32 mode = context.member.csBits;
    if (buffer.remaining() >= 9 || buffer.reserve(&buffer, 9, buffer.userData)) {
        const u32 low = context.commands.unknown28 & 1;
        if (sceGnmDispatchDirect(buffer.cursor, 9, groupsX, groupsY, groupsZ, (mode << 3) | low) ==
            0)
            buffer.cursor += 9;
    }
    if (context.member.flagse55d & 1) {
        CommandBuffer01496a80 &member = *context.member.commands;
        if (member.remaining() >= 2 || member.reserve(&member, 2, member.userData)) {
            u32 *packet = member.cursor;
            packet[0] = 0xc0008500;
            packet[1] = 0;
            member.cursor += 2;
        }
        context.member.flagse55d = 0;
        context.member.unknowne55e = true;
    }
    COMMAND_BUFFER_WAIT_FOR_COMPUTE(buffer, 0x80400000);
    ++dispatches;
    groups += groupsX * groupsY * groupsZ;
}
