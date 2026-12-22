/* src/game/anzu/engine_src/render/ps4/JsTex.cpp: the resources made from a
 * texture's registers (D:\trico\engine\anzu\engine_src\render\ps4\
 * JsTex.cpp, as its checks name it). */
#include "tlg_game_gnm.h"
#include "tlg_game_jstexture.h"

#include "tlg_game_assert.h"
#include "tlg_game_format012fd300.h"
#include "tlg_game_gomalloc012fe750.h"
#include "tlg_game_jsbuffer.h"

#define JS_TEX_CPP /* derived name */ "D:\\trico\\engine\\anzu\\engine_src\\render\\ps4\\JsTex.cpp"

extern Format012fd300 D_5adab00[100]; /* derived name: the formats' words (leaf_00d6fa40.cpp) */

void FUN_00f1a460(const char *format, ...); /* derived name */

/* a resource of the texture's type, made by the device from a description
 * read back from the texture's registers: the format looked up by its word
 * (one word stands for the format 39 outside the table, another unknown one
 * is reported and made with format 0), one level for a multisampled type,
 * the checks that the type leaves a size at one. With initial data the
 * resource takes the flag 0x20000, without 0x40000 (not traced). No bind
 * flags means a shader resource; one bound for unordered access is not
 * immutable, and its block comes from the end of the heap's first list
 * (D_16dc0c8 while it is made). The resource, or null, goes to *ppResource;
 * the result is the maker's, -2 for a type with none. pInitialData and
 * bindFlags are derived names. */
int CreateResoruce(JsDevice *pDevice, const Texture01499fa0 &tex, const void *pInitialData,
                   JsUnknown **ppResource, u32 bindFlags)
{
    ANZU_ASSERT(JS_TEX_CPP, 32, pDevice != nullptr);
    ANZU_ASSERT(JS_TEX_CPP, 33, ppResource != nullptr);

    const u32 formatWord = tex.dataFormat().asInt;
    u32 format = 0;
    for (u32 i = 0; i < 100; ++i) {
        if (D_5adab00[i].asInt == formatWord) {
            format = i;
            break;
        }
    }
    if (!format) {
        if (formatWord == 0x204004)
            format = 39;
        else
            FUN_00f1a460("Unknown format! %d\n", formatWord);
    }

    const u32 mipLevels = tex.getLastMipLevelIndex() + 1;
    const u32 arraySize = tex.getLastArraySliceIndex() + 1;
    const u32 miscFlags = pInitialData ? 0x20000 : 0x40000;
    if (!bindFlags)
        bindFlags = JS_BIND_SHADER_RESOURCE;
    const u32 usage = bindFlags & JS_BIND_UNORDERED_ACCESS ? JS_USAGE_DEFAULT : JS_USAGE_IMMUTABLE;
    if (bindFlags & JS_BIND_UNORDERED_ACCESS)
        D_16dc0c8 = true;

    int result = -2;
    JsUnknown *resource = nullptr;
    switch (tex.getType()) {
    case TEXTURE_TYPE_1D: {
        ANZU_ASSERT(JS_TEX_CPP, 72, tex.getLastArraySliceIndex() == 0);
        ANZU_ASSERT(JS_TEX_CPP, 73, tex.getHeight() == 1);
        ANZU_ASSERT(JS_TEX_CPP, 74, tex.getDepth() == 1);
        JsTexture1DDesc desc;
        desc.Width = tex.getWidth();
        desc.MipLevels = mipLevels;
        desc.ArraySize = 1;
        desc.Format = format;
        desc.Usage = usage;
        desc.BindFlags = bindFlags;
        desc.CPUAccessFlags = 0;
        desc.MiscFlags = miscFlags;
        JsTexture1D *texture;
        result = FUN_01309e50(pDevice, &desc, pInitialData, &texture);
        if (result == 0)
            resource = texture;
        break;
    }
    case TEXTURE_TYPE_2D: {
        ANZU_ASSERT(JS_TEX_CPP, 97, tex.getLastArraySliceIndex() == 0);
        ANZU_ASSERT(JS_TEX_CPP, 98, tex.getDepth() == 1);
        Texture2DDesc01307080 desc;
        desc.Width = tex.getWidth();
        desc.Height = tex.getHeight();
        desc.MipLevels = mipLevels;
        desc.ArraySize = 1;
        desc.Format = format;
        desc.SampleDesc.Count = 1;
        desc.SampleDesc.Quality = 0;
        desc.Usage = usage;
        desc.BindFlags = bindFlags;
        desc.CPUAccessFlags = 0;
        desc.MiscFlags = miscFlags;
        Texture01307080 *texture;
        result = FUN_01307080(pDevice, &desc, pInitialData, &texture);
        if (result == 0)
            resource = texture;
        break;
    }
    case TEXTURE_TYPE_3D: {
        JsTexture3DDesc desc;
        desc.Width = tex.getWidth();
        desc.Height = tex.getHeight();
        desc.Depth = tex.getDepth();
        desc.MipLevels = mipLevels;
        desc.Format = format;
        desc.Usage = usage;
        desc.BindFlags = bindFlags;
        desc.CPUAccessFlags = 0;
        desc.MiscFlags = miscFlags;
        JsTexture3D *texture;
        result = FUN_01306590(pDevice, &desc, pInitialData, &texture);
        if (result == 0)
            resource = texture;
        break;
    }
    case TEXTURE_TYPE_CUBEMAP: {
        ANZU_ASSERT(JS_TEX_CPP, 146, tex.getLastArraySliceIndex() == 5);
        ANZU_ASSERT(JS_TEX_CPP, 147, tex.getDepth() == 1);
        Texture2DDesc01307080 desc;
        desc.Width = tex.getWidth();
        desc.Height = tex.getHeight();
        desc.MipLevels = mipLevels;
        desc.ArraySize = arraySize;
        desc.Format = format;
        desc.SampleDesc.Count = 1;
        desc.SampleDesc.Quality = 0;
        desc.Usage = usage;
        desc.BindFlags = bindFlags;
        desc.CPUAccessFlags = 0;
        desc.MiscFlags = miscFlags | 0x4;
        Texture01307080 *texture;
        result = FUN_01307080(pDevice, &desc, pInitialData, &texture);
        if (result == 0)
            resource = texture;
        break;
    }
    case TEXTURE_TYPE_1D_ARRAY: {
        ANZU_ASSERT(JS_TEX_CPP, 173, tex.getHeight() == 1);
        ANZU_ASSERT(JS_TEX_CPP, 174, tex.getDepth() == 1);
        JsTexture1DDesc desc;
        desc.Width = tex.getWidth();
        desc.MipLevels = mipLevels;
        desc.ArraySize = arraySize;
        desc.Format = format;
        desc.Usage = usage;
        desc.BindFlags = bindFlags;
        desc.CPUAccessFlags = 0;
        desc.MiscFlags = miscFlags;
        JsTexture1D *texture;
        result = FUN_01309e50(pDevice, &desc, pInitialData, &texture);
        if (result == 0)
            resource = texture;
        break;
    }
    case TEXTURE_TYPE_2D_ARRAY: {
        ANZU_ASSERT(JS_TEX_CPP, 197, tex.getDepth() == 1);
        Texture2DDesc01307080 desc;
        desc.Width = tex.getWidth();
        desc.Height = tex.getHeight();
        desc.MipLevels = mipLevels;
        desc.ArraySize = arraySize;
        desc.Format = format;
        desc.SampleDesc.Count = 1;
        desc.SampleDesc.Quality = 0;
        desc.Usage = usage;
        desc.BindFlags = bindFlags;
        desc.CPUAccessFlags = 0;
        desc.MiscFlags = miscFlags;
        Texture01307080 *texture;
        result = FUN_01307080(pDevice, &desc, pInitialData, &texture);
        if (result == 0)
            resource = texture;
        break;
    }
    case TEXTURE_TYPE_2D_MSAA: {
        ANZU_ASSERT(JS_TEX_CPP, 223, tex.getDepth() == 1);
        ANZU_ASSERT(JS_TEX_CPP, 224, tex.getLastArraySliceIndex() == 0);
        Texture2DDesc01307080 desc;
        desc.Width = tex.getWidth();
        desc.Height = tex.getHeight();
        desc.MipLevels = mipLevels;
        desc.ArraySize = arraySize;
        desc.Format = format;
        desc.SampleDesc.Count = 1u << tex.numFragmentsLog2();
        desc.SampleDesc.Quality = 0;
        desc.Usage = usage;
        desc.BindFlags = bindFlags;
        desc.CPUAccessFlags = 0;
        desc.MiscFlags = miscFlags;
        Texture01307080 *texture;
        result = FUN_01307080(pDevice, &desc, pInitialData, &texture);
        if (result == 0)
            resource = texture;
        break;
    }
    case TEXTURE_TYPE_2D_ARRAY_MSAA: {
        ANZU_ASSERT(JS_TEX_CPP, 250, tex.getDepth() == 1);
        Texture2DDesc01307080 desc;
        desc.Width = tex.getWidth();
        desc.Height = tex.getHeight();
        desc.MipLevels = mipLevels;
        desc.ArraySize = arraySize;
        desc.Format = format;
        desc.SampleDesc.Count = 1u << tex.numFragmentsLog2();
        desc.SampleDesc.Quality = 0;
        desc.Usage = usage;
        desc.BindFlags = bindFlags;
        desc.CPUAccessFlags = 0;
        desc.MiscFlags = miscFlags;
        Texture01307080 *texture;
        result = FUN_01307080(pDevice, &desc, pInitialData, &texture);
        if (result == 0)
            resource = texture;
        break;
    }
    }

    if (bindFlags & JS_BIND_UNORDERED_ACCESS)
        D_16dc0c8 = false;
    *ppResource = resource;
    return result;
}
