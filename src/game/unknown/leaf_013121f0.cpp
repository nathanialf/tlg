/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"

#include "tlg_game_assert.h"
#include "tlg_game_gnm.h"
#include "tlg_game_jsbuffer.h"
#include "tlg_game_jscomputecontext.h"
#include "tlg_game_jsdevicecontext.h"
#include "tlg_game_jsvolatilememory.h"
#include "tlg_game_object016c3be0.h"
#include "tlg_game_surface001af030.h"
#include "tlg_libc.h"

/* The file as its checks name it (0x15ccaa1). */
#define JS_DEVICE_CONTEXT_CPP /* derived name */                                                   \
    "D:\\trico\\engine\\anzu\\engine_src\\render\\ps4\\JsDeviceContext.cpp"

/* The checks name the method and its parameters (JsDeviceContext.cpp:3123
 * and 3134). The resource is stamped with the context's stamp. A constant
 * buffer gets new memory from the device's volatile memory, the data copied
 * in and its descriptor rebuilt over it (stride 16, the count in 16-byte
 * elements), with the device's serial; any other buffer traps. A texture's
 * subresource (its mip the remainder by the texture's mip count, 1 for the
 * types from 14 on; its slice the quotient, for a cube only) is tiled from
 * the data into the texture's memory. The surface's offset and size are
 * asked and not used, and the tiling parameters are handed over as they
 * are. The box and the pitches are not read. */
void JsDeviceContext::UpdateSubresource(Object016c3be0 *pDstResource, u32 DstSubresource,
                                        const void *pDstBox, const void *pSrcData, u32 SrcRowPitch,
                                        u32 SrcDepthPitch)
{
    // clang-format off: the report spells the condition with no space before the operator
    ANZU_ASSERT(JS_DEVICE_CONTEXT_CPP, 3123, pDstResource!= nullptr);
    // clang-format on
    int dim = pDstResource->state124;
    pDstResource->unknown2c = unknown47ac;
    if (dim == JS_RESOURCE_DIMENSION_BUFFER) {
        ANZU_ASSERT(JS_DEVICE_CONTEXT_CPP, 3134, DstSubresource == 0);
        JsBuffer *buffer = static_cast<JsBuffer *>(pDstResource);
        if (!(buffer->desc.BindFlags & JS_BIND_CONSTANT_BUFFER)) {
            __builtin_debugtrap();
            return;
        }
        u64 address = D_5adaaa8->volatileMemory->AllocateInArc(buffer->desc.ByteWidth, 16);
        memcpy(reinterpret_cast<void *>(address), pSrcData, buffer->desc.ByteWidth);
        u32 elements = (buffer->desc.ByteWidth + 15) / 16;
        buffer->descriptor[0] = static_cast<u32>(address);
        buffer->descriptor[1] = (static_cast<u32>(address >> 32) & 0xfff) | 0x100000;
        buffer->descriptor[3] = 0x20077fac;
        buffer->descriptor[2] = elements;
        buffer->serial = __sync_fetch_and_add(&D_5adaaa8->bufferSerial, 1);
    } else {
        const u32 *texture = pDstResource->textureRegs70;
        u32 lastMip = ((texture[3] >> 16) & 0xf) + 1;
        u32 mips = (texture[3] >> 28) >= 14 ? 1 : lastMip;
        u32 mip = DstSubresource % mips;
        u32 slice = DstSubresource / mips;
        u64 offset;
        u64 size;
        FUN_001ae8e0(&offset, &size, texture, mip, (texture[3] >> 28) == 11 ? slice : 0);
        SurfaceParams001aebe0 surface;
        FUN_001af030(
            reinterpret_cast<void *>(
                static_cast<u64>(FUN_012fcd90(reinterpret_cast<const Texture01499fa0 *>(texture)))
                << 8),
            pSrcData, &surface);
    }
}
