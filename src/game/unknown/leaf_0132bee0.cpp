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
// NONMATCHING: size 431 of 438, every instruction before the tail equal: the end's tail. The base keeps the
// add in 32 bits (-0x10) with the register byte recomputed in its block
// (shr, movzx after the bextr test); here the trunc folds into the phi
// (FoldOpIntoPhi, "phitmp"), the constant shrinks to 0xfff0 and the bextr
// value is reused. Also the fetch address's high half shifted in r12 where
// the base copies it to rcx first.
void FUN_0132bee0(Member01313f00 *member, const EsShader0132bee0 *shader, u32 modifier,
                  u64 fetchAddress, Member0132c860 *state)
{
    member->esShader = shader;
    if (!shader) {
        member->esRegister = 0;
        member->esUserData = nullptr;
        member->esUserDataCount = 0;
        member->shadersSet &= ~0x10;
        return;
    }
    member->shadersDirty |= 0x10;
    member->shadersSet |= 0x10;
    member->esRegister = shader->registers[0];
    member->esSize = shader->header & 0x7fffff;
    CommandBuffer01496a80 *commands = member->commands;
    if (commands->remaining() >= 20 || commands->reserve(commands, 20, commands->userData)) {
        if (sceGnmSetEsShader(commands->cursor, 20, shader->registers, modifier) == 0)
            commands->cursor += 20;
    }
    if (fetchAddress) {
        commands = member->commands;
        if (commands->remaining() >= 4 || commands->reserve(commands, 4, commands->userData)) {
            u32 *packet = commands->cursor;
            packet[0] = 0xc0027600;
            packet[1] = 0xcc;
            packet[2] = static_cast<u32>(fetchAddress);
            packet[3] = static_cast<u32>(fetchAddress >> 32);
            commands->cursor += 4;
        }
    }
    member->esUserData = shader->userData();
    member->esUserDataCount = shader->header >> 24;
    member->esState = state;
    member->slotsDirty &= ~0x10;
    member->slotsDirty |= (shader->header >> 19) & 0x10;
    member->slotsSet |= 0x10;
    u32 end = 0;
    const u32 count = member->esUserDataCount;
    if (count) {
        const u32 slot = member->esUserData[count - 1];
        const u32 reg = (slot >> 16) & 0xff;
        if (reg >= 16)
            end = D_1525710[slot & 0xff] + reg - 16;
    }
    member->esUserDataEnd = end;
}
