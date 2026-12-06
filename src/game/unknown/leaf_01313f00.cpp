/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_commandbuffer.h"
#include "tlg_game_jsdevicecontext.h"
#include "tlg_sce_gnm.h"
#include "tlg_types.h"

/* derived names: slot 11 of the vtable at 0x16c39b8 (its pointer at
 * 0x16c3a20), the dispatch with the buffer at +0x47c0: nothing for no
 * groups across; else FUN_01313b00 and FUN_0132eb10 for the member at
 * +0x4aa8 first, the dispatch written when there is room for its nine words
 * (the byte at +0x13029 in bit 3 of the modifier, bit 0 of the word at
 * +0x47e8 in its bit 0); then, when the byte at +0x13005 is set, the
 * two-word packet 0xc0008500 written into the member's own buffer and the
 * bytes at +0x13005 and +0x13006 made 0 and 1; then the count of dispatches
 * at +0x34 raised and the groups' product added to the total at +0x3c. */
// NONMATCHING: greedy's assignment: the modifier's `or` is tied to the masked word in r9d where the
// base ties it to the shifted byte in r14d and copies it to r9d, and the member's buffer pointer is
// loaded into r13 where the base uses r14; the rest equal.
void JsDeviceContext::dispatch(u32 groupsX, u32 groupsY, u32 groupsZ)
{
    if (!groupsX)
        return;
    FUN_01313b00(this);
    FUN_0132eb10(&member4aa8);
    const u32 modifier = unknown13029 << 3;
    if (commands.remaining() >= 9 || commands.reserve(&commands, 9, commands.userData)) {
        if (sceGnmDispatchDirect(commands.cursor, 9, groupsX, groupsY, groupsZ,
                                 (unknown47e8 & 1) | modifier) == 0)
            commands.cursor += 9;
    }
    if (flags13005 & 1) {
        CommandBuffer01496a80 &member = *member4aa8.commands;
        if (member.remaining() >= 2 || member.reserve(&member, 2, member.userData)) {
            u32 *packet = member.cursor;
            packet[0] = 0xc0008500;
            packet[1] = 0;
            member.cursor += 2;
        }
        flags13005 = 0;
        unknown13006 = true;
    }
    ++dispatches;
    groups += groupsX * groupsY * groupsZ;
}
