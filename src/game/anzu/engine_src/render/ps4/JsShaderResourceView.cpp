/* src/game/anzu/engine_src/render/ps4/JsShaderResourceView.cpp: the render
 * device's shader resource views (D:\trico\engine\anzu\engine_src\render\
 * ps4\JsShaderResourceView.cpp, as the reports name it, 0x15ce0e8). */
#include "tlg_types.h"

#include "tlg_game_assert.h"
#include "tlg_game_jsbuffer.h"
#include "tlg_game_jscomputecontext.h"
#include "tlg_game_jsshaderresourceview.h"
#include "tlg_game_jstexture.h"

#define JS_SHADER_RESOURCE_VIEW_CPP /* derived name */                                             \
    "D:\\trico\\engine\\anzu\\engine_src\\render\\ps4\\JsShaderResourceView.cpp"

extern Format012fd300 D_5adab00[100]; /* derived name: the formats' words (func_0131e4d0.cpp) */

/* slot 3: the address of a buffer's or a texture's descriptor taken again
 * from the resource when its memory was replaced since */
inline long JsShaderResourceView::UpdateResourceAddress()
{
    if (m_resourceSerial != m_pResource->serial) {
        if (desc.ViewDimension == JS_SRV_DIMENSION_BUFFER ||
            desc.ViewDimension == JS_SRV_DIMENSION_BUFFEREX)
            buffer.setBaseAddress(m_pResource->baseAddress());
        else
            FUN_012fcb30(&texture, FUN_012fcd90(&m_pResource->textureRegs70));
        m_resourceSerial = m_pResource->serial;
    }
    return m_resourceSerial;
}

/* the description of a view over the whole of a resource, named by its
 * reports */
static inline void CreateShaderResourceViewDesc(const Object016c3be0 *resource,
                                                ResourceViewDesc013217d0 *viewDesc)
{
    memset(viewDesc, 0, sizeof(*viewDesc));
    switch (resource->state124) {
    case JS_RESOURCE_DIMENSION_BUFFER: {
        const JsBufferDesc desc = *static_cast<const JsBuffer *>(resource)->GetDesc();
        // clang-format off: the report spells the condition with these spaces
        ANZU_ASSERT(JS_SHADER_RESOURCE_VIEW_CPP, 36, (desc.BindFlags & JS_BIND_SHADER_RESOURCE) != 0);
        // clang-format on
        if (desc.MiscFlags & JS_RESOURCE_MISC_BUFFER_ALLOW_RAW_VIEWS) {
            /* no element asked for (the constant of 0x1321d24) */
            viewDesc->ViewDimension = JS_SRV_DIMENSION_BUFFEREX;
            viewDesc->BufferEx.FirstElement = 0;
            viewDesc->BufferEx.NumElements = 0;
            viewDesc->BufferEx.Flags = JS_BUFFEREX_SRV_FLAG_RAW;
        } else if (desc.MiscFlags & JS_RESOURCE_MISC_BUFFER_STRUCTURED) {
            viewDesc->ViewDimension = JS_SRV_DIMENSION_BUFFER;
            viewDesc->Buffer.FirstElement = 0;
            viewDesc->Buffer.NumElements = desc.ByteWidth / desc.StructureByteStride;
        }
        break;
    }
    case JS_RESOURCE_DIMENSION_TEXTURE1D: {
        const JsTexture1DDesc desc = static_cast<const JsTexture1D *>(resource)->desc;
        // clang-format off: the report spells the condition with these spaces
        ANZU_ASSERT(JS_SHADER_RESOURCE_VIEW_CPP, 62, (desc.BindFlags & JS_BIND_SHADER_RESOURCE) != 0);
        // clang-format on
        viewDesc->Format = desc.Format;
        if (desc.ArraySize <= 1) {
            viewDesc->ViewDimension = JS_SRV_DIMENSION_TEXTURE1D;
            viewDesc->Texture1D.MostDetailedMip = 0;
            viewDesc->Texture1D.MipLevels = desc.MipLevels;
        } else {
            viewDesc->ViewDimension = JS_SRV_DIMENSION_TEXTURE1DARRAY;
            viewDesc->Texture1DArray.MostDetailedMip = 0;
            viewDesc->Texture1DArray.MipLevels = desc.MipLevels;
            viewDesc->Texture1DArray.FirstArraySlice = 0;
            viewDesc->Texture1DArray.ArraySize = desc.ArraySize;
        }
        break;
    }
    case JS_RESOURCE_DIMENSION_TEXTURE2D: {
        const Texture2DDesc01307080 desc = static_cast<const JsTexture2D *>(resource)->desc;
        // clang-format off: the report spells the condition with these spaces
        ANZU_ASSERT(JS_SHADER_RESOURCE_VIEW_CPP, 86, (desc.BindFlags & JS_BIND_SHADER_RESOURCE) != 0);
        // clang-format on
        ANZU_ASSERT(JS_SHADER_RESOURCE_VIEW_CPP, 88, desc.SampleDesc.Count == 1);
        viewDesc->Format = desc.Format;
        if (desc.MiscFlags & JS_RESOURCE_MISC_TEXTURECUBE) {
            if (desc.ArraySize <= 6) {
                viewDesc->ViewDimension = JS_SRV_DIMENSION_TEXTURECUBE;
                viewDesc->TextureCube.MostDetailedMip = 0;
                viewDesc->TextureCube.MipLevels = desc.MipLevels;
            } else {
                viewDesc->ViewDimension = JS_SRV_DIMENSION_TEXTURECUBEARRAY;
                viewDesc->TextureCubeArray.MostDetailedMip = 0;
                viewDesc->TextureCubeArray.MipLevels = desc.MipLevels;
                viewDesc->TextureCubeArray.First2DArrayFace = 0;
                viewDesc->TextureCubeArray.NumCubes = desc.ArraySize / 6;
            }
        } else if (desc.SampleDesc.Count > 1) {
            if (desc.ArraySize <= 1) {
                viewDesc->ViewDimension = JS_SRV_DIMENSION_TEXTURE2DMS;
            } else {
                viewDesc->ViewDimension = JS_SRV_DIMENSION_TEXTURE2DMSARRAY;
                viewDesc->Texture2DMSArray.FirstArraySlice = 0;
                viewDesc->Texture2DMSArray.ArraySize = desc.ArraySize;
            }
        } else if (desc.ArraySize <= 1) {
            viewDesc->ViewDimension = JS_SRV_DIMENSION_TEXTURE2D;
            viewDesc->Texture2D.MostDetailedMip = 0;
            viewDesc->Texture2D.MipLevels = desc.MipLevels;
        } else {
            viewDesc->ViewDimension = JS_SRV_DIMENSION_TEXTURE2DARRAY;
            viewDesc->Texture2DArray.MostDetailedMip = 0;
            viewDesc->Texture2DArray.MipLevels = desc.MipLevels;
            viewDesc->Texture2DArray.FirstArraySlice = 0;
            viewDesc->Texture2DArray.ArraySize = desc.ArraySize;
        }
        break;
    }
    case JS_RESOURCE_DIMENSION_TEXTURE3D: {
        const JsTexture3DDesc desc = static_cast<const JsTexture3D *>(resource)->desc;
        // clang-format off: the report spells the condition with these spaces
        ANZU_ASSERT(JS_SHADER_RESOURCE_VIEW_CPP, 139, (desc.BindFlags & JS_BIND_SHADER_RESOURCE) != 0);
        // clang-format on
        viewDesc->Format = desc.Format;
        viewDesc->ViewDimension = JS_SRV_DIMENSION_TEXTURE3D;
        viewDesc->Texture3D.MostDetailedMip = 0;
        viewDesc->Texture3D.MipLevels = desc.MipLevels;
        break;
    }
    default:
        viewDesc->ViewDimension = JS_SRV_DIMENSION_UNKNOWN;
        ANZU_ASSERT(JS_SHADER_RESOURCE_VIEW_CPP, 150, 0);
        break;
    }
}

/* the elements the description asks for, no more than the buffer holds from
 * the first: structured, raw or of the description's format, with the
 * memory type of the resource's own descriptor */
inline bool JsShaderResourceView::InitializeBuffer(const JsBuffer *pBuffer)
{
    const JsBufferDesc *bufferDesc = pBuffer->GetDesc();
    if (!(bufferDesc->BindFlags & JS_BIND_SHADER_RESOURCE))
        return false;
    if (desc.ViewDimension != JS_SRV_DIMENSION_BUFFER &&
        desc.ViewDimension != JS_SRV_DIMENSION_BUFFEREX)
        return false;

    const u64 address = pBuffer->baseAddress();
    const u32 first = desc.Buffer.FirstElement;
    const u32 asked = desc.Buffer.NumElements;
    const u32 flags = desc.ViewDimension == JS_SRV_DIMENSION_BUFFEREX ? desc.BufferEx.Flags : 0;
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
        if (!(flags & JS_BUFFEREX_SRV_FLAG_RAW))
            return false;
        if (first >= bufferDesc->ByteWidth)
            return false;
        const u32 left = bufferDesc->ByteWidth - first;
        const u32 count = asked < left ? asked : left;
        buffer.initAsByteBuffer(address + first, count);
    } else {
        const Format012fd300 format = D_5adab00[desc.Format];
        u32 size = FUN_012fd300(&format) / 8;
        if (size == 0)
            size = bufferDesc->StructureByteStride;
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

/* a view's last mip level: none asked for is the first alone */
static inline u32 lastMipLevel(u32 mipLevels) /* derived name */
{
    return mipLevels == 0 ? 0 : mipLevels - 1;
}

inline bool JsShaderResourceView::Initialize(Object016c3be0 *resource,
                                             const ResourceViewDesc013217d0 *pDesc)
{
    m_pResource = resource;
    m_pResource->AddRef();
    ResourceViewDesc013217d0 wholeDesc;
    if (!pDesc) {
        CreateShaderResourceViewDesc(resource, &wholeDesc);
        /* before the copy: the paths with no view leave the description as
         * it was made (0x1321abc, 0x1321cfe) */
        if (wholeDesc.ViewDimension == JS_SRV_DIMENSION_UNKNOWN)
            return false;
        pDesc = &wholeDesc;
    }
    desc = *pDesc;
    switch (pDesc->ViewDimension) {
    case JS_SRV_DIMENSION_UNKNOWN:
        return false;
    case JS_SRV_DIMENSION_BUFFER:
    case JS_SRV_DIMENSION_BUFFEREX:
        if (!InitializeBuffer(static_cast<const JsBuffer *>(resource)))
            return false;
        break;
    case JS_SRV_DIMENSION_TEXTURE1D:
        texture = resource->textureRegs70;
        texture.setMipLevelRange(desc.Texture1D.MostDetailedMip,
                                 lastMipLevel(desc.Texture1D.MipLevels));
        break;
    case JS_SRV_DIMENSION_TEXTURE1DARRAY:
        texture = resource->textureRegs70;
        texture.setMipLevelRange(desc.Texture1DArray.MostDetailedMip,
                                 lastMipLevel(desc.Texture1DArray.MipLevels));
        texture.setArrayView(desc.Texture1DArray.FirstArraySlice,
                             desc.Texture1DArray.FirstArraySlice + desc.Texture1DArray.ArraySize -
                                 1);
        break;
    case JS_SRV_DIMENSION_TEXTURE2D:
        texture = resource->textureRegs70;
        texture.setMipLevelRange(desc.Texture2D.MostDetailedMip,
                                 lastMipLevel(desc.Texture2D.MipLevels));
        break;
    case JS_SRV_DIMENSION_TEXTURE2DARRAY:
        texture = resource->textureRegs70;
        texture.setMipLevelRange(desc.Texture2DArray.MostDetailedMip,
                                 lastMipLevel(desc.Texture2DArray.MipLevels));
        texture.setArrayView(desc.Texture2DArray.FirstArraySlice,
                             desc.Texture2DArray.FirstArraySlice + desc.Texture2DArray.ArraySize -
                                 1);
        break;
    case JS_SRV_DIMENSION_TEXTURE2DMS:
        texture = resource->textureRegs70;
        break;
    case JS_SRV_DIMENSION_TEXTURE2DMSARRAY:
        texture = resource->textureRegs70;
        texture.setArrayView(desc.Texture2DMSArray.FirstArraySlice,
                             desc.Texture2DMSArray.FirstArraySlice +
                                 desc.Texture2DMSArray.ArraySize - 1);
        break;
    case JS_SRV_DIMENSION_TEXTURE3D:
        texture = resource->textureRegs70;
        texture.setMipLevelRange(desc.Texture3D.MostDetailedMip,
                                 lastMipLevel(desc.Texture3D.MipLevels));
        break;
    case JS_SRV_DIMENSION_TEXTURECUBE:
        texture = resource->textureRegs70;
        texture.setMipLevelRange(desc.TextureCube.MostDetailedMip,
                                 lastMipLevel(desc.TextureCube.MipLevels));
        break;
    case JS_SRV_DIMENSION_TEXTURECUBEARRAY: {
        texture = resource->textureRegs70;
        const u32 mipLevels =
            desc.TextureCubeArray.MipLevels == 0 ? 1 : desc.TextureCubeArray.MipLevels;
        const u32 lastLevel = resource->textureRegs70.getLastMipLevelIndex();
        texture.setMipLevelRange(desc.TextureCubeArray.MostDetailedMip,
                                 mipLevels > lastLevel ? lastLevel : mipLevels);
        break;
    }
    }
    /* the class's own, not through the vtable (0x1322402) */
    JsShaderResourceView::UpdateResourceAddress();
    return true;
}

/* CreateShaderResourceView, as its report names it: a view over a resource,
 * by its description or, for none, by one over the whole of it; -2 with no
 * view handed back when the resource cannot have it */
int CreateShaderResourceView(JsUnknown *pResource, const ResourceViewDesc013217d0 *desc,
                             JsShaderResourceView **view)
{
    // clang-format off: the report spells the condition with no spaces
    ANZU_ASSERT(JS_SHADER_RESOURCE_VIEW_CPP, 257, pResource!=nullptr);
    // clang-format on
    Object016c3be0 *viewed = static_cast<Object016c3be0 *>(pResource);
    JsShaderResourceView *made = new JsShaderResourceView;
    if (!made->Initialize(viewed, desc)) {
        made->Release();
        return -2;
    }
    *view = made;
    return 0;
}
