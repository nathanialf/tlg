/* src/game/anzu/engine_src/render/dev/Bloom.cpp: the bloom pass
 * (D:/trico/engine/anzu/engine_src/render/dev/Bloom.cpp, the file its
 * DirectX checks name; config/homes.base.txt). */
#include "tlg_types.h"
#include "tlg_game_jsdesc.h"
#include "tlg_game_string01331840.h"

/* derived name: a failed DirectX call reported: the file, the line and the
 * result formatted, the text not used further (the line is the original
 * source's, as the base passes it) */
#define DX_CHECK(line, call)                                                                       \
    do {                                                                                           \
        const int hr = (call);                                                                     \
        if (hr < 0) {                                                                              \
            String01331840 text("%s:%u DirectX call failed, hr=%08x\n",                            \
                                "D:\\trico\\engine\\anzu\\engine_src\\render\\dev\\Bloom.cpp",     \
                                line, hr);                                                         \
        }                                                                                          \
    } while (0)

/* derived name: the renderer (the object at 0x5835fb0), its device at +0x2c8 */
struct Object05835fb0 { /* derived name */
    u8 unknown0[0x2c8];
    JsDevice *device; /* +0x2c8 */
};

extern Object05835fb0 *D_5835fb0;

/* derived names: the bloom's targets: a texture of five mips, its shader
 * resource view and an unordered access view of each mip, at the size kept
 * at +0x60 */
struct Bloom {                      /* derived name */
    Texture01307080 *texture;       /* +0x0 */
    JsShaderResourceView *resource; /* +0x8 */
    u8 unknown10[0x38 - 0x10];
    JsUnorderedAccessView *accessViews[5]; /* +0x38 */
    u32 width;                             /* +0x60 */
    u32 height;                            /* +0x64 */
};

/* derived name: the bloom's targets made at a size (called at 0xdfa850): an
 * R11G11B10 float texture (format 26) of five mips bound as a shader
 * resource and an unordered access (0x88), then its views */
// NONMATCHING: 13/139, the texture description's constants: the base stores MipLevels, ArraySize and Format alone, the
// next four as one 16-byte store and the last two as one qword; this build stores the eight from MipLevels as one ymm
// store (2 compiles; moving the size's stores between Format and SampleCount changed nothing). The rest not yet compared.
void FUN_00e98610(Bloom *bloom, u32 width, u32 height)
{
    bloom->width = width;
    bloom->height = height;
    Texture2DDesc01307080 desc;
    desc.Width = width;
    desc.Height = height;
    desc.MipLevels = 5;
    desc.ArraySize = 1;
    desc.Format = 26;
    desc.SampleDesc.Count = 1;
    desc.SampleDesc.Quality = 0;
    desc.Usage = 0;
    desc.BindFlags = 0x88;
    desc.CPUAccessFlags = 0;
    desc.MiscFlags = 0;
    DX_CHECK(59, FUN_01307080(D_5835fb0->device, &desc, 0, &bloom->texture));
    ResourceViewDesc013217d0 resourceDesc;
    resourceDesc.Format = 26;
    resourceDesc.ViewDimension = JS_SRV_DIMENSION_TEXTURE2D;
    resourceDesc.Texture2D.MostDetailedMip = 0;
    resourceDesc.Texture2D.MipLevels = 5;
    DX_CHECK(68, CreateShaderResourceView(bloom->texture, &resourceDesc, &bloom->resource));
    for (int i = 0; i < 5; ++i) {
        AccessViewDesc01324860 accessDesc;
        accessDesc.Format = 26;
        accessDesc.ViewDimension = JS_UAV_DIMENSION_TEXTURE2D;
        accessDesc.Texture2D.MipSlice = i;
        DX_CHECK(78, FUN_01324860(bloom->texture, &accessDesc, &bloom->accessViews[i]));
    }
}
