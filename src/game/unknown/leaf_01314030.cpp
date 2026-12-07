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
// NONMATCHING: 597 bytes against 604 (round 1081S, single unit), the ACQUIRE_MEM packet only. SLP
// groups a block's stores by underlying object (SLPVectorizer.cpp:3313, collectStores) and chains
// them from the head (:3222): here words 0 to 6 are one object, so words 0 to 3 become one vector
// from the constant pool. In the base, words 2 to 6 are on a different underlying object than
// words 0 and 1 (words 2 to 5 the vector <1,0,0,0>, `mov ecx, 1; vmovd`), at all fifteen
// ACQUIRE_MEM sites. Round 1077S matched it by writing words 2 to 6 through the packet's integer
// address + 8; that pointer laundered through an integer emits nothing and is there to move the
// vectoriser's grouping, a crutch by the repository's rule, and was taken out. The developers'
// form that separates the two is not found yet (round 1081S notes).
void JsDeviceContext::waitForCompute()
{
    COMMAND_BUFFER_WAIT_FOR_COMPUTE(commands);
}

/* derived name: slot 10: slot 11's dispatch (leaf_01313f00.cpp), then the
 * wait for it (slot 15) before the counts */
// NONMATCHING: 869 bytes against 877 (round 1081S, single unit): slot 15's ACQUIRE_MEM residual
// (above), and, from round 1077S (876 of 877 with it solved), registers and scheduling: the
// dispatch's modifier `or` is tied to the masked word in r9d where the base ties it to the shifted byte
// in r13d and copies it to r9d (slot 11's residual, leaf_01313f00.cpp), and the buffer's address
// (`lea rax, [rbx + 0x47c0]`, spilled) is computed after FUN_0132eb10's call where the base has it before.
void JsDeviceContext::DispatchAndWait(u32 groupsX, u32 groupsY, u32 groupsZ)
{
    if (!groupsX)
        return;
    PrepareDispatch();
    FUN_0132eb10(&member4aa8);
    const u32 modifier = member4aa8.csBits << 3;
    if (commands.remaining() >= 9 || commands.reserve(&commands, 9, commands.userData)) {
        if (sceGnmDispatchDirect(commands.cursor, 9, groupsX, groupsY, groupsZ,
                                 (unknown47e8 & 1) | modifier) == 0)
            commands.cursor += 9;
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
    COMMAND_BUFFER_WAIT_FOR_COMPUTE(commands);
    ++dispatches;
    groups += groupsX * groupsY * groupsZ;
}
