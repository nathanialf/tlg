/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"

#include "tlg_game_assert.h"
#include "tlg_game_jsbuffer.h"
#include "tlg_game_jscomputecontext.h"
#include "tlg_game_jsvolatilememory.h"
#include "tlg_game_object016c3be0.h"
#include "tlg_libc.h"

// NONMATCHING: 180/186 at the base's size, 828 bytes, in a module with anzu_assert.cpp, leaf_00b8a440.cpp,
// func_00b8a480.cpp and leaf_01305ce0.cpp (round 2156F). With DEBUG_BREAK() the two traps stay apart as in the
// base. Left, one pair in allocateFromCommandBuffer (tlg_game_commandbuffer.h): the base makes the data's words
// plus the padding first (`lea edx, [rbx + rdi]`, 0x1303778), then the packet's (`add ecx, edi`); here the other
// way round.
/* The checks name the method and its parameters (JsComputeContext.cpp:604,
 * 616 and 626). The resource is stamped with the context's stamp. Only a
 * constant buffer is updated: its new memory comes from the device's
 * volatile memory or from the command buffer by the context's flag, the
 * data is copied in and its descriptor rebuilt over it (stride 16, the
 * count in 16-byte elements), with the device's serial. Anything else
 * traps. */
void JsComputeContext::UpdateSubresource(Object016c3be0 *pDstResource, u32 DstSubresource,
                                         const void *pDstBox, const void *pSrcData, u32, u32)
{
    // clang-format off: the report spells the condition with no space before the operator
    ANZU_ASSERT(JS_COMPUTE_CONTEXT_CPP, 604, pDstResource!= nullptr);
    // clang-format on
    int dim = pDstResource->state124;
    pDstResource->unknown2c = unknown22fc;
    if (dim == JS_RESOURCE_DIMENSION_BUFFER) {
        ANZU_ASSERT(JS_COMPUTE_CONTEXT_CPP, 616, DstSubresource == 0);
        JsBuffer *buffer = static_cast<JsBuffer *>(pDstResource);
        if (!(buffer->m_desc.BindFlags & JS_BIND_CONSTANT_BUFFER)) {
            DEBUG_BREAK();
            return;
        }
        void *p;
        if (useVolatileMemory)
            p = reinterpret_cast<void *>(
                D_5adaaa8->volatileMemory->AllocateInArc(buffer->m_desc.ByteWidth, 16));
        else
            p = commands.allocateFromCommandBuffer(buffer->m_desc.ByteWidth, 4);
        ANZU_ASSERT(JS_COMPUTE_CONTEXT_CPP, 626, p != nullptr);
        memcpy(p, pSrcData, buffer->m_desc.ByteWidth);
        const u64 address = reinterpret_cast<u64>(p);
        u32 elements = (buffer->m_desc.ByteWidth + 15) / 16;
        buffer->descriptor[0] = static_cast<u32>(address);
        buffer->descriptor[1] = (static_cast<u32>(address >> 32) & 0xfff) | 0x100000;
        buffer->descriptor[3] = 0x20077fac;
        buffer->descriptor[2] = elements;
        buffer->serial = __sync_fetch_and_add(&D_5adaaa8->bufferSerial, 1);
    } else {
        DEBUG_BREAK();
    }
}
