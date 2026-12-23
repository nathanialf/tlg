/* src/game/anzu/external/ps4/src/gnmx/: a file of the graphics
 * library (derived file name: the executable names only gfxcontext.cpp of them). */
#include "tlg_types.h"

#include "tlg_game_commandbuffer.h"
#include "tlg_game_jscomputecontext.h"
#include "tlg_libc.h"

/* derived name: a buffer's four words written to user-data registers (the packet 0xc0047602)
 * behind a two-dword marker (0xc0001000, 0x6875000d), under one reservation of eight dwords */
static inline void setBuffer(CommandBuffer01496a80 *commands, u32 reg, const void *buffer)
{
    if (commands->remaining() >= 8 || commands->reserve(commands, 8, commands->userData)) {
        u32 *packet = commands->cursor;
        packet[0] = 0xc0001000;
        packet[1] = 0x6875000d;
        packet += 2;
        commands->cursor = packet;
        packet[0] = 0xc0047602;
        packet[1] = reg + 0x240;
        memcpy(&packet[2], buffer, sizeof(Buffer013032d0));
        commands->cursor += 6;
    }
}

/* derived names: each buffer's four words go where the shader's offsets put its slot: into
 * the member's table, or into the compute shader's user-data registers; a slot the shader
 * does not take is passed over. The member is marked set. */
static inline void setResources(Member01302150 *member, int startSlot, int count,
                                const void *buffers)
{
    const ResourceOffsets013032d0 *offsets = member->offsets18a8;
    for (int i = 0; i < count; ++i) {
        const int slot = startSlot + i;
        if (member->offsets18a8->resources[slot] == 0xffff)
            continue;
        const u16 offset = offsets->resources[slot];
        const u32 dword = offset & 0x3fff;
        const u8 *buffer = static_cast<const u8 *>(buffers) + i * sizeof(Buffer013032d0);
        if (offset & 0x8000)
            setBuffer(member->commands, dword, buffer);
        else
            memcpy(&member->table98[dword], buffer, sizeof(Buffer013032d0));
    }
    member->unknown18b1 = true;
}

/* derived names: each buffer's four words go where the shader's offsets put its slot: into
 * the member's table, or into the compute shader's user-data registers; a slot the shader
 * does not take is passed over. The member is marked set. */
static inline void setRwResources(Member01302150 *member, int startSlot, int count,
                                  const void *buffers)
{
    const ResourceOffsets013032d0 *offsets = member->offsets18a8;
    for (int i = 0; i < count; ++i) {
        const int slot = startSlot + i;
        if (member->offsets18a8->rwResources[slot] == 0xffff)
            continue;
        const u16 offset = offsets->rwResources[slot];
        const u32 dword = offset & 0x3fff;
        const u8 *buffer = static_cast<const u8 *>(buffers) + i * sizeof(Buffer013032d0);
        if (offset & 0x8000)
            setBuffer(member->commands, dword, buffer);
        else
            memcpy(&member->table98[dword], buffer, sizeof(Buffer013032d0));
    }
    member->unknown18b1 = true;
}

/* derived names: one buffer given (0x132fefb..0x132ff2c: the loop above, its count one) */
void FUN_0132fee0(Member01302150 *member, int startSlot, const void *buffer)
{
    setResources(member, startSlot, 1, buffer);
}

void FUN_01330010(Member01302150 *member, int startSlot, const void *buffer)
{
    setRwResources(member, startSlot, 1, buffer);
}
