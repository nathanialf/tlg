/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_commandbuffer.h"
#include "tlg_game_jsdevicecontext.h"
#include "tlg_sce_gnm.h"
#include "tlg_types.h"

/* derived names: slot 11 of the vtable at 0x16c39b8 (its pointer at
 * 0x16c3a20), the dispatch with the buffer at +0x47c0: nothing for no
 * groups across; else PrepareDispatch and FUN_0132eb10 for the member at
 * +0x4aa8 first, the dispatch written when there is room for its nine words
 * (the byte at +0x13029 in bit 3 of the modifier, bit 0 of the word at
 * +0x47e8 in its bit 0); then, when the byte at +0x13005 is set, the
 * two-word packet 0xc0008500 written into the member's own buffer and the
 * bytes at +0x13005 and +0x13006 made 0 and 1; then the count of dispatches
 * at +0x34 raised and the groups' product added to the total at +0x3c. The
 * byte is read before the room is made and the word after it, the byte's
 * shift written last (the `or` tied to the shifted byte). */
void JsDeviceContext::Dispatch(u32 groupsX, u32 groupsY, u32 groupsZ)
{
    if (!groupsX)
        return;
    PrepareDispatch();
    FUN_0132eb10(&context.member);
    const u32 mode = context.member.csBits;
    if (context.commands.remaining() >= 9 ||
        context.commands.reserve(&context.commands, 9, context.commands.userData)) {
        const u32 low = context.commands.unknown28 & 1;
        if (sceGnmDispatchDirect(context.commands.cursor, 9, groupsX, groupsY, groupsZ,
                                 (mode << 3) | low) == 0)
            context.commands.cursor += 9;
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
    ++dispatches;
    groups += groupsX * groupsY * groupsZ;
}
