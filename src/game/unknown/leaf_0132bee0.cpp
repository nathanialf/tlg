/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_commandbuffer.h"
#include "tlg_game_jsdevicecontext.h"
#include "tlg_sce_gnm.h"
#include "tlg_types.h"

/* derived name: the words of each user data slot type, by the type in
 * bits 0 to 7 of a slot (0x1525710; read by the shader setters 0x132b850,
 * 0x132bad0, 0x132bd70 and this one); the count runs to the last nonzero
 * entry before the object at 0x1525740 */
static const u8 D_1525710[38] = {
#include "gen/D_1525710.inc"
};

/* derived name: the register after a user data slot, from its register
 * (bits 16 to 23 of the slot) and the words of its type (bits 0 to 7); 0 for
 * a slot below register 16. The setters' tail (0x132b850, 0x132bad0,
 * 0x132bd70 and 0x132bee0) */
static inline u16 endRegister(u8 reg, u8 type)
{
    if (reg >= 16)
        return D_1525710[type] + reg - 16;
    return 0;
}

/* derived name: whether the vertex shader given is there and its three
 * registers after the program's (+0x18 to +0x20) are those of the one set
 * before, so that only the program needs to be updated */
static inline bool sameVertexShader(const VsShader0132b850 *shader,
                                    const VsShader0132b850 *previous)
{
    if (!shader)
        return false;
    u32 difference = 0;
    for (int i = 4; i < 7; ++i)
        difference |= shader->registers[i] - previous->registers[i];
    return difference == 0;
}

/* derived names: the vertex shader set in the member at +0x4aa8 of the
 * device context: as the export shader's below, its registers written into
 * 29 words; when the member's bit 2 at +0xe554 says one was set before and
 * the three registers at +0x18 to +0x20 are the ones set, only the program
 * is updated. A null shader clears the kept words and the set bit. */
// NONMATCHING: 162 of 165, 638 of 634 bytes (round 2146C): the shader-null path's copy of the
// two stores stores 0 to +0xe400 where the base stores r14 (0x132ba84): jump threading copies the
// stores before GVN, which then writes the null it knows there; the rest is the base's.
void FUN_0132b850(Member01313f00 *member, const VsShader0132b850 *shader, u32 modifier,
                  u64 fetchAddress, Member0132c860 *state)
{
    const u32 flags = member->unknowne554;
    const VsShader0132b850 *previous = member->vsShader;
    const bool same = (flags & 4) && previous && sameVertexShader(shader, previous);
    member->vsShader = shader;
    member->unknowne480 = 0;
    if (!shader) {
        member->stageTables[2].firstRegister = 0;
        member->stageTables[2].userData = nullptr;
        member->stageTables[2].userDataCount = 0;
        member->shadersSet &= ~0x4;
        return;
    }
    member->shadersDirty |= 0x4;
    member->shadersSet |= 0x4;
    member->unknowne554 = flags | 4;
    member->stageTables[2].firstRegister = shader->registers[0];
    member->stageTables[2].size = shader->header & 0x7fffff;
    CommandBuffer01496a80 *commands = member->commands;
    if (same) {
        if (commands->remaining() >= 29 || commands->reserve(commands, 29, commands->userData)) {
            if (sceGnmUpdateVsShader(commands->cursor, 29, shader->registers, modifier) == 0)
                commands->cursor += 29;
        }
    } else {
        if (commands->remaining() >= 29 || commands->reserve(commands, 29, commands->userData)) {
            if (sceGnmSetVsShader(commands->cursor, 29, shader->registers, modifier) == 0)
                commands->cursor += 29;
        }
    }
    if (fetchAddress) {
        commands = member->commands;
        if (commands->remaining() >= 4 || commands->reserve(commands, 4, commands->userData)) {
            u32 *packet = commands->cursor;
            const u32 low = static_cast<u32>(fetchAddress);
            const u32 high = static_cast<u32>(fetchAddress >> 32);
            packet[0] = 0xc0027600;
            packet[1] = 0x4c;
            packet[2] = low;
            packet[3] = high;
            commands->cursor += 4;
        }
    }
    member->stageTables[2].userData = shader->userData();
    member->stageTables[2].userDataCount = shader->header >> 24;
    member->stageTables[2].state = state;
    member->slotsDirty &= ~0x4;
    member->slotsDirty |= (shader->header >> 21) & 0x4;
    member->slotsSet |= 0x4;
    u16 end = 0;
    const u32 count = member->stageTables[2].userDataCount;
    if (count) {
        const u32 slot = member->stageTables[2].userData[count - 1];
        end = endRegister(slot >> 16, slot);
    }
    member->stageTables[2].userDataEnd = end;
}

/* derived name: whether the pixel shader given and the one set before in
 * the member are both there and the program's registers (+0x18 to +0x34)
 * are the same, so that only the program needs to be updated */
static inline bool samePixelShader(const Member01313f00 *member, const PsShader0132bad0 *shader)
{
    if (!shader)
        return false;
    const PsShader0132bad0 *previous = member->psShader;
    if (!previous)
        return false;
    u32 difference = 0;
    for (int i = 4; i < 12; ++i)
        difference |= shader->registers[i] - previous->registers[i];
    return difference == 0;
}

/* derived names: the pixel shader set in the member at +0x4aa8 of the
 * device context: as the compute shader's below, its registers written
 * into 40 words; when the member's bit 1 at +0xe554 says one was set before
 * and its registers after the program's (+0x18 to +0x34) are the ones set,
 * only the program is updated. A null shader writes the library's null
 * pixel shader and clears the kept words and the set bit. */
// NONMATCHING: 164 of 169, 665 of 661 bytes (round 2146C): as FUN_0132b850's, the shader-null
// path's copy of the two stores stores 0 to +0xe408 where the base stores r14 (0x132bb80).
void FUN_0132bad0(Member01313f00 *member, const PsShader0132bad0 *shader, Member0132c860 *state)
{
    const u32 flags = member->unknowne554;
    bool same = false;
    if (flags & 2)
        same = samePixelShader(member, shader);
    member->psShader = shader;
    member->unknowne480 = 0;
    if (!shader) {
        CommandBuffer01496a80 *commands = member->commands;
        if (commands->remaining() >= 40 || commands->reserve(commands, 40, commands->userData)) {
            if (sceGnmSetPsShader350(commands->cursor, 40, nullptr) == 0)
                commands->cursor += 40;
        }
        member->stageTables[1].firstRegister = 0;
        member->stageTables[1].userData = nullptr;
        member->stageTables[1].userDataCount = 0;
        member->shadersSet &= ~0x2;
        return;
    }
    member->shadersDirty |= 0x2;
    member->shadersSet |= 0x2;
    member->unknowne554 = flags | 2;
    member->stageTables[1].firstRegister = shader->registers[0];
    member->stageTables[1].size = shader->header & 0x7fffff;
    CommandBuffer01496a80 *commands = member->commands;
    if (same) {
        if (commands->remaining() >= 40 || commands->reserve(commands, 40, commands->userData)) {
            if (sceGnmUpdatePsShader350(commands->cursor, 40, shader->registers) == 0)
                commands->cursor += 40;
        }
    } else {
        if (commands->remaining() >= 40 || commands->reserve(commands, 40, commands->userData)) {
            if (sceGnmSetPsShader350(commands->cursor, 40, shader->registers) == 0)
                commands->cursor += 40;
        }
    }
    member->stageTables[1].userData = shader->userData();
    member->stageTables[1].userDataCount = shader->header >> 24;
    member->stageTables[1].state = state;
    member->slotsDirty &= ~0x2;
    member->slotsDirty |= (shader->header >> 22) & 0x2;
    member->slotsSet |= 0x2;
    u16 end = 0;
    const u32 count = member->stageTables[1].userDataCount;
    if (count) {
        const u32 slot = member->stageTables[1].userData[count - 1];
        end = endRegister(slot >> 16, slot);
    }
    member->stageTables[1].userDataEnd = end;
}

/* derived names: the compute shader set in the member at +0x4aa8 of the
 * device context: as the export shader's below, with no fetch address: its
 * registers written into 25 words, its two bits at +0x24 kept at +0xe581,
 * and its slots, their count and the state kept at +0x450, +0x468 and
 * +0x448, the flag in bit 0 */
void FUN_0132bd70(Member01313f00 *member, const CsShader0132bd70 *shader, Member0132c860 *state)
{
    member->csShader = shader;
    if (!shader) {
        member->stageTables[0].firstRegister = 0;
        member->stageTables[0].userData = nullptr;
        member->stageTables[0].userDataCount = 0;
        member->shadersSet &= ~0x1;
        member->csBits = 0;
        return;
    }
    member->shadersDirty |= 0x1;
    member->shadersSet |= 0x1;
    member->stageTables[0].firstRegister = shader->registers[0];
    member->stageTables[0].size = shader->header & 0x7fffff;
    member->csBits = shader->unknown24 & 3;
    CommandBuffer01496a80 *commands = member->commands;
    if (commands->remaining() >= 25 || commands->reserve(commands, 25, commands->userData)) {
        if (sceGnmSetCsShaderWithModifier(commands->cursor, 25, shader->registers, 0) == 0)
            commands->cursor += 25;
    }
    member->stageTables[0].userData = shader->userData();
    member->stageTables[0].userDataCount = shader->header >> 24;
    member->stageTables[0].state = state;
    member->slotsDirty &= ~0x1;
    member->slotsDirty |= (shader->header >> 23) & 0x1;
    member->slotsSet |= 0x1;
    u16 end = 0;
    const u32 count = member->stageTables[0].userDataCount;
    if (count) {
        const u32 slot = member->stageTables[0].userData[count - 1];
        end = endRegister(slot >> 16, slot);
    }
    member->stageTables[0].userDataEnd = end;
}

/* derived names: the export shader set in the member at +0x4aa8 of the
 * render's device context (FUN_013143e0): the shader kept at +0xe428 and
 * its bits raised, its first register word and its size kept, its
 * registers written by the library into twenty words when there is room;
 * with a fetch address, the four-word packet 0xc0027600 for the register
 * 0xcc with the address's two halves; then its user data slots, their
 * count and the state given are kept, the slots' flag taken from bit 23 of
 * the header, and the register after the last slot kept when that slot's
 * register is 16 or more (0 otherwise). A null shader clears the kept words
 * and the set bit. The vertex, pixel and compute setters (0x132b850,
 * 0x132bad0, 0x132bd70) keep the same slots for their stages 0x450 bytes
 * apart (compute +0x448, vertex +0xce8, export +0x1588) with the same tail. */
void FUN_0132bee0(Member01313f00 *member, const EsShader0132bee0 *shader, u32 modifier,
                  u64 fetchAddress, Member0132c860 *state)
{
    member->esShader = shader;
    if (!shader) {
        member->stageTables[4].firstRegister = 0;
        member->stageTables[4].userData = nullptr;
        member->stageTables[4].userDataCount = 0;
        member->shadersSet &= ~0x10;
        return;
    }
    member->shadersDirty |= 0x10;
    member->shadersSet |= 0x10;
    member->stageTables[4].firstRegister = shader->registers[0];
    member->stageTables[4].size = shader->header & 0x7fffff;
    CommandBuffer01496a80 *commands = member->commands;
    if (commands->remaining() >= 20 || commands->reserve(commands, 20, commands->userData)) {
        if (sceGnmSetEsShader(commands->cursor, 20, shader->registers, modifier) == 0)
            commands->cursor += 20;
    }
    if (fetchAddress) {
        commands = member->commands;
        if (commands->remaining() >= 4 || commands->reserve(commands, 4, commands->userData)) {
            u32 *packet = commands->cursor;
            const u32 low = static_cast<u32>(fetchAddress);
            const u32 high = static_cast<u32>(fetchAddress >> 32);
            packet[0] = 0xc0027600;
            packet[1] = 0xcc;
            packet[2] = low;
            packet[3] = high;
            commands->cursor += 4;
        }
    }
    member->stageTables[4].userData = shader->userData();
    member->stageTables[4].userDataCount = shader->header >> 24;
    member->stageTables[4].state = state;
    member->slotsDirty &= ~0x10;
    member->slotsDirty |= (shader->header >> 19) & 0x10;
    member->slotsSet |= 0x10;
    u16 end = 0;
    const u32 count = member->stageTables[4].userDataCount;
    if (count) {
        const u32 slot = member->stageTables[4].userData[count - 1];
        end = endRegister(slot >> 16, slot);
    }
    member->stageTables[4].userDataEnd = end;
}
