/* src/game/anzu/engine_src/render/ps4/JsUnorderedAccessView.cpp: the render
 * device's unordered access views (D:\trico\engine\anzu\engine_src\render\
 * ps4\JsUnorderedAccessView.cpp, as the reports name it, 0x15cec8d). */
#include "tlg_types.h"

#include "tlg_game_assert.h"
#include "tlg_game_jsbuffer.h"
#include "tlg_game_jscomputecontext.h"
#include "tlg_game_jstexture.h"
#include "tlg_game_jsunorderedaccessview.h"

#define JS_UNORDERED_ACCESS_VIEW_CPP /* derived name */                                            \
    "D:\\trico\\engine\\anzu\\engine_src\\render\\ps4\\JsUnorderedAccessView.cpp"

extern Format012fd300 D_5adab00[100]; /* derived name: the formats' words (func_0131e4d0.cpp) */

/* slot 3: the address of a buffer's or a texture's descriptor taken again
 * from the resource when its memory was replaced since */
inline long JsUnorderedAccessView::UpdateResourceAddress()
{
    if (m_resourceSerial != m_pResource->serial) {
        if (desc.ViewDimension == JS_UAV_DIMENSION_BUFFER)
            buffer.setBaseAddress(m_pResource->baseAddress());
        else
            FUN_012fcb30(&texture, FUN_012fcd90(&m_pResource->textureRegs70));
        m_resourceSerial = m_pResource->serial;
    }
    return m_resourceSerial;
}

/* the description of a view over the whole of a resource (its first mip
 * level), named by its reports */
static inline void CreateUnorderedAccessViewDesc(const Object016c3be0 *resource,
                                                 AccessViewDesc01324860 *viewDesc)
{
    memset(viewDesc, 0, sizeof(*viewDesc));
    switch (resource->state124) {
    case JS_RESOURCE_DIMENSION_BUFFER: {
        const JsBufferDesc desc = *static_cast<const JsBuffer *>(resource)->GetDesc();
        ANZU_ASSERT(JS_UNORDERED_ACCESS_VIEW_CPP, 33,
                    (desc.BindFlags & JS_BIND_UNORDERED_ACCESS) != 0);
        viewDesc->ViewDimension = JS_UAV_DIMENSION_BUFFER;
        if (desc.MiscFlags & JS_RESOURCE_MISC_BUFFER_STRUCTURED) {
            viewDesc->Buffer.FirstElement = 0;
            viewDesc->Buffer.NumElements = desc.ByteWidth / desc.StructureByteStride;
            viewDesc->Buffer.Flags = 0;
        } else if (desc.MiscFlags & JS_RESOURCE_MISC_BUFFER_ALLOW_RAW_VIEWS) {
            viewDesc->Buffer.FirstElement = 0;
            viewDesc->Buffer.NumElements = desc.ByteWidth;
            viewDesc->Buffer.Flags = JS_BUFFER_UAV_FLAG_RAW;
        }
        break;
    }
    case JS_RESOURCE_DIMENSION_TEXTURE1D: {
        const JsTexture1DDesc desc = static_cast<const JsTexture1D *>(resource)->desc;
        // clang-format off: the report spells the condition with these spaces
        ANZU_ASSERT(JS_UNORDERED_ACCESS_VIEW_CPP, 57, ( desc.BindFlags & JS_BIND_UNORDERED_ACCESS ) != 0);
        // clang-format on
        viewDesc->Format = desc.Format;
        if (desc.ArraySize <= 1) {
            viewDesc->ViewDimension = JS_UAV_DIMENSION_TEXTURE1D;
            viewDesc->Texture1D.MipSlice = 0;
        } else {
            viewDesc->ViewDimension = JS_UAV_DIMENSION_TEXTURE1DARRAY;
            viewDesc->Texture1DArray.MipSlice = 0;
            viewDesc->Texture1DArray.FirstArraySlice = 0;
            viewDesc->Texture1DArray.ArraySize = desc.ArraySize;
        }
        break;
    }
    case JS_RESOURCE_DIMENSION_TEXTURE2D: {
        const Texture2DDesc01307080 desc = static_cast<const JsTexture2D *>(resource)->desc;
        // clang-format off: the report spells the condition with these spaces
        ANZU_ASSERT(JS_UNORDERED_ACCESS_VIEW_CPP, 79, ( desc.BindFlags & JS_BIND_UNORDERED_ACCESS ) != 0);
        // clang-format on
        ANZU_ASSERT(JS_UNORDERED_ACCESS_VIEW_CPP, 81, desc.SampleDesc.Count == 1);
        viewDesc->Format = desc.Format;
        if (desc.ArraySize <= 1) {
            viewDesc->ViewDimension = JS_UAV_DIMENSION_TEXTURE2D;
            viewDesc->Texture2D.MipSlice = 0;
        } else {
            viewDesc->ViewDimension = JS_UAV_DIMENSION_TEXTURE2DARRAY;
            viewDesc->Texture2DArray.MipSlice = 0;
            viewDesc->Texture2DArray.FirstArraySlice = 0;
            viewDesc->Texture2DArray.ArraySize = desc.ArraySize;
        }
        break;
    }
    case JS_RESOURCE_DIMENSION_TEXTURE3D: {
        const JsTexture3DDesc desc = static_cast<const JsTexture3D *>(resource)->desc;
        // clang-format off: the report spells the condition with these spaces
        ANZU_ASSERT(JS_UNORDERED_ACCESS_VIEW_CPP, 103, ( desc.BindFlags & JS_BIND_UNORDERED_ACCESS ) != 0);
        // clang-format on
        viewDesc->Format = desc.Format;
        viewDesc->ViewDimension = JS_UAV_DIMENSION_TEXTURE3D;
        viewDesc->Texture3D.MipSlice = 0;
        viewDesc->Texture3D.FirstWSlice = 0;
        viewDesc->Texture3D.WSize = desc.Depth;
        break;
    }
    default:
        viewDesc->ViewDimension = JS_UAV_DIMENSION_UNKNOWN;
        ANZU_ASSERT(JS_UNORDERED_ACCESS_VIEW_CPP, 115, 0);
        break;
    }
}

/* the elements the description asks for, no more than the buffer holds from
 * the first: structured, raw or of the description's format, with the
 * memory type of the resource's own descriptor */
inline bool JsUnorderedAccessView::InitializeBuffer(const JsBuffer *pBuffer)
{
    const JsBufferDesc *bufferDesc = pBuffer->GetDesc();
    if (!(bufferDesc->BindFlags & JS_BIND_UNORDERED_ACCESS))
        return false;
    if (desc.ViewDimension != JS_UAV_DIMENSION_BUFFER)
        return false;

    const u64 address = pBuffer->baseAddress();
    const u32 first = desc.Buffer.FirstElement;
    const u32 asked = desc.Buffer.NumElements;
    const u32 flags = desc.Buffer.Flags;
    if (bufferDesc->MiscFlags & JS_RESOURCE_MISC_BUFFER_STRUCTURED) {
        const u32 stride = bufferDesc->StructureByteStride;
        if (stride == 0)
            return false;
        const u32 elements = bufferDesc->ByteWidth / stride;
        if (first >= elements)
            return false;
        const u32 left = elements - first;
        const u32 count = asked < left ? asked : left;
        buffer.initAsRegularBuffer(address + first * stride, stride, count);
    } else if (bufferDesc->MiscFlags & JS_RESOURCE_MISC_BUFFER_ALLOW_RAW_VIEWS) {
        if (!(flags & JS_BUFFER_UAV_FLAG_RAW))
            return false;
        if (first >= bufferDesc->ByteWidth)
            return false;
        const u32 left = bufferDesc->ByteWidth - first;
        const u32 count = asked < left ? asked : left;
        buffer.initAsByteBuffer(address + first, count);
    } else {
        const Format012fd300 format = D_5adab00[desc.Format];
        const u32 size = FUN_012fd300(&format) / 8;
        const u32 elements = bufferDesc->ByteWidth / size;
        if (first >= elements)
            return false;
        const u32 left = elements - first;
        const u32 count = asked < left ? asked : left;
        buffer.initAsDataBuffer(address + first * size, format, count);
    }
    buffer.setMemoryType(pBuffer->descriptor);
    return true;
}

inline bool JsUnorderedAccessView::Initialize(Object016c3be0 *resource,
                                              const AccessViewDesc01324860 *pDesc)
{
    counterSlot = 0xffffffff;
    initialCount = 0xffffffff;
    m_pResource = resource;
    m_pResource->AddRef();
    desc = *pDesc;
    switch (pDesc->ViewDimension) {
    case JS_UAV_DIMENSION_UNKNOWN:
        return false;
    case JS_UAV_DIMENSION_BUFFER:
        if (!InitializeBuffer(static_cast<const JsBuffer *>(resource)))
            return false;
        break;
    case JS_UAV_DIMENSION_TEXTURE1D:
    case JS_UAV_DIMENSION_TEXTURE2D:
        texture = resource->textureRegs70;
        texture.setMipLevelRange(desc.Texture2D.MipSlice, desc.Texture2D.MipSlice);
        break;
    case JS_UAV_DIMENSION_TEXTURE1DARRAY:
    case JS_UAV_DIMENSION_TEXTURE2DARRAY:
    case JS_UAV_DIMENSION_TEXTURE3D:
        texture = resource->textureRegs70;
        texture.setMipLevelRange(desc.Texture2DArray.MipSlice, desc.Texture2DArray.MipSlice);
        texture.setArrayView(desc.Texture2DArray.FirstArraySlice,
                             desc.Texture2DArray.FirstArraySlice + desc.Texture2DArray.ArraySize -
                                 1);
        break;
    }
    /* the class's own, not through the vtable (0x1324f33) */
    JsUnorderedAccessView::UpdateResourceAddress();
    return true;
}

/* derived name: the maker of a view over a resource, by its description or,
 * for none, by one over the whole of it; -2 with no view handed back when
 * the resource cannot have it */
int FUN_01324860(JsUnknown *resource, const AccessViewDesc01324860 *desc,
                 JsUnorderedAccessView **view)
{
    Object016c3be0 *viewed = static_cast<Object016c3be0 *>(resource);
    JsUnorderedAccessView *made = new JsUnorderedAccessView;
    AccessViewDesc01324860 wholeDesc;
    if (!desc) {
        CreateUnorderedAccessViewDesc(viewed, &wholeDesc);
        desc = &wholeDesc;
    }
    if (!made->Initialize(viewed, desc)) {
        made->Release();
        return -2;
    }
    *view = made;
    return 0;
}
