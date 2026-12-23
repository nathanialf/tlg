/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"

#include <immintrin.h>

#include "tlg_game_commandbuffer.h"
#include "tlg_game_jsbuffer.h"
#include "tlg_game_jsdevicecontext.h"
#include "tlg_game_jssamplerstate.h"
#include "tlg_game_jsshaderresourceview.h"
#include "tlg_game_jsunorderedaccessview.h"
#include "tlg_game_member01313f00.h"

/* derived name: the bindings a shader's usage reads handed to the member's
 * stage `first` (PrepareDispatch: the compute shader's, stage 0, from the
 * context's stage 5), lowest slot first, each binding stamped with +0x47ac
 * and kept by the context for the member's stage: the constant buffers, the
 * shader resources (false, with the rest left, for a slot with no view), the
 * samplers changed since they were last bound, and for the compute stage
 * the unordered access views, a view whose count is set from its initial
 * count by a DMA packet of the count to its place at +0x130b8. True without
 * a usage. */
// NONMATCHING: 1,750 bytes for 1,785, 21/393 in place, in a mini with src/game/command_buffer.cpp and
// leaf_0132a670.cpp, whose setSampler the link takes in line here (the DMA packet likewise). The slot's
// shift is `xor ecx, 15` where the base has `mov ecx, 15; sub ecx, slot` (0x131d096), the fold of
// leaf_0132a670.cpp's setters; without it 1,769 bytes and 117/393: the subtraction and the stage's address
// formed in the loop (`lea r13, [r8 + rcx]`) are the base's. Left then: the samplers' group offset
// (0x131d13d: `lea esi, [rax + r11]; shl esi, 2; movzx eax, si` for this build's one `and`), the
// sampler's pointer the base spills at 0x131d170, the group's bit in the frame, and the frame's slots.
bool JsDeviceContext::FUN_0131cdb0(u32 first, u32 kind, Usage0131cdb0 *usage)
{
    if (!usage)
        return true;

    if (usage->constantBufferSlots) {
        for (u32 slots = usage->constantBufferSlots & 0xffff; slots != 0;) {
            const u32 slot = __tzcnt_u32(slots);
            FUN_0132acd0(&context.member, first, slot,
                         m_constantBuffers[kind][slot]->descriptor.regs);
            boundConstantBuffers[first][slot] = m_constantBuffers[kind][slot]->serial;
            m_constantBuffers[kind][slot]->unknown2c = unknown47ac;
            slots &= ~(1u << slot);
        }
    }

    for (unsigned __int128 slots = usage->resourceSlots; slots != 0;) {
        const u32 slot = lowestBit128(slots);
        const unsigned __int128 bit = static_cast<unsigned __int128>(1) << slot;
        JsShaderResourceView *view = m_shaderResources[kind][slot];
        if (!view)
            return false;
        if (view->desc.ViewDimension == JS_SRV_DIMENSION_BUFFEREX ||
            view->desc.ViewDimension == JS_SRV_DIMENSION_BUFFER)
            FUN_0132a9a0(&context.member, first, slot, view->buffer.regs);
        else
            FUN_0132a670(&context.member, first, slot, &view->texture.baseAddress256);
        view->unknown2c = unknown47ac;
        view->m_pResource->unknown2c = unknown47ac;
        boundShaderResources[first][slot] = m_shaderResources[kind][slot]->m_resourceSerial;
        slots &= ~bit;
    }

    if (usage->samplerSlots) {
        for (u32 slots = m_dirtySamplers[kind] & usage->samplerSlots; slots != 0;) {
            const u32 slot = __tzcnt_u32(slots);
            const u32 bit = 1u << slot;
            context.member.setSampler(first, slot, m_samplers[kind][slot]->sampler);
            boundSamplers[first][slot] = m_samplers[kind][slot];
            slots &= ~bit;
        }
        m_dirtySamplers[kind] &= ~usage->samplerSlots;
    }

    if (kind == JS_SHADER_STAGE_CS) {
        for (unsigned __int128 slots = usage->uavSlots; slots != 0;) {
            const u32 slot = lowestBit128(slots);
            const unsigned __int128 bit = static_cast<unsigned __int128>(1) << slot;
            JsUnorderedAccessView *view = m_unorderedAccessViews[slot];
            if (view->desc.ViewDimension == JS_UAV_DIMENSION_BUFFER) {
                FUN_0132b310(&context.member, slot, view->buffer.regs);
                if ((view->desc.Buffer.Flags & JS_BUFFER_UAV_FLAG_APPEND) &&
                    m_initialCounts[slot] != static_cast<u32>(-1))
                    context.commands.dmaData(counterBase + slot * sizeof(u32),
                                             m_initialCounts[slot], 4, 0xc4104000);
                view->counterSlot = slot;
                context.member.stageTables[0].counterRange = counterBase << 16 | 0x10;
            } else {
                FUN_0132b050(&context.member, slot, &view->texture.baseAddress256);
            }
            view->unknown2c = unknown47ac;
            boundUnorderedAccessViews[slot] = view->m_resourceSerial;
            slots &= ~bit;
        }
    }
    return true;
}
