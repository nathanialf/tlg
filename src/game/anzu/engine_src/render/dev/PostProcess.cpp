/* src/game/anzu/engine_src/render/dev/PostProcess.cpp: the render library's
 * post process (D:/trico/engine/anzu/engine_src/render/dev/PostProcess.cpp,
 * the file its DirectX checks name; config/homes.base.txt). */
#include "tlg_types.h"
#include "tlg_game_jsdesc.h"
#include "tlg_game_string01331840.h"

/* derived names: the object at 0x5835fb0: the device at +0x2c8 */
struct Object05835fb0 { /* derived name */
    u8 unknown0[0x2c8];
    JsDevice *unknown2c8; /* +0x2c8 */
};

extern Object05835fb0 *D_5835fb0;

/* derived name: a failed DirectX call reported: the file, the line and the
 * result formatted, the text not used further (the line is the original
 * source's, as the base passes it) */
#define DX_CHECK(line, call)                                                                       \
    do {                                                                                           \
        const int hr = (call);                                                                     \
        if (hr < 0) {                                                                              \
            String01331840 text(                                                                   \
                "%s:%u DirectX call failed, hr=%08x\n",                                            \
                "D:\\trico\\engine\\anzu\\engine_src\\render\\dev\\PostProcess.cpp", line, hr);    \
        }                                                                                          \
    } while (0)

/* derived names: a texture the GPU draws into and writes (bound as a render
 * target, a shader resource and for unordered access) with its format and
 * its three views */
struct Target00dfa680 {             /* derived name */
    unsigned format;                /* +0x0 */
    Texture01307080 *texture;       /* +0x8 */
    JsShaderResourceView *resource; /* +0x10 */
    JsUnorderedAccessView *access;  /* +0x18 */
    View0131f910 *target;           /* +0x20 */
};

/* derived name: the target's texture and views made at a size and format
 * (called five times from 0xdfb41f to 0xdfb482); the description's bind
 * flags are set to the render target's and the resource's (0x28) before the
 * access view, which does not read them */
void FUN_00dfa680(Target00dfa680 *target, unsigned width, unsigned height, unsigned format)
{
    JsDevice *device = D_5835fb0->unknown2c8;
    target->format = format;
    Texture2DDesc01307080 desc;
    desc.Width = width;
    desc.Height = height;
    desc.MipLevels = 1;
    desc.ArraySize = 1;
    desc.Format = format;
    desc.SampleDesc.Count = 1;
    desc.SampleDesc.Quality = 0;
    desc.Usage = 0;
    desc.BindFlags = 0xa8;
    desc.CPUAccessFlags = 0;
    desc.MiscFlags = 0;
    DX_CHECK(58, FUN_01307080(device, &desc, 0, &target->texture));
    ResourceViewDesc013217d0 resourceDesc;
    resourceDesc.Format = format;
    resourceDesc.ViewDimension = JS_SRV_DIMENSION_TEXTURE2D;
    resourceDesc.Texture2D.MipLevels = 1;
    resourceDesc.Texture2D.MostDetailedMip = 0;
    DX_CHECK(67, CreateShaderResourceView(target->texture, &resourceDesc, &target->resource));
    AccessViewDesc01324860 accessDesc;
    accessDesc.Format = format;
    accessDesc.ViewDimension = JS_UAV_DIMENSION_TEXTURE2D;
    desc.BindFlags = 0x28;
    accessDesc.Texture2D.MipSlice = 0;
    DX_CHECK(76, FUN_01324860(target->texture, &accessDesc, &target->access));
    DX_CHECK(77, FUN_0131f910(target->texture, 0, &target->target));
}

/* derived names: a 16 by 16 single-float texture the GPU writes (bound as
 * a shader resource and for unordered access), its views and the staging
 * copy the CPU reads */
struct Readback00dfb510 {           /* derived name */
    Texture01307080 *texture;       /* +0x0 */
    JsShaderResourceView *resource; /* +0x8 */
    JsUnorderedAccessView *access;  /* +0x10 */
    Texture01307080 *staging;       /* +0x18 */
};

/* derived name: the readback's textures and views made (called at
 * 0xdfb48a and 0xdfb493) */
void FUN_00dfb510(Readback00dfb510 *readback)
{
    JsDevice *device = D_5835fb0->unknown2c8;
    Texture2DDesc01307080 desc;
    desc.Width = 16;
    desc.Height = 16;
    desc.MipLevels = 1;
    desc.ArraySize = 1;
    desc.Format = 0x29;
    desc.SampleDesc.Count = 1;
    desc.SampleDesc.Quality = 0;
    desc.Usage = 0;
    desc.BindFlags = 0x88;
    desc.CPUAccessFlags = 0;
    desc.MiscFlags = 0;
    DX_CHECK(534, FUN_01307080(device, &desc, 0, &readback->texture));
    desc.Usage = 3;
    desc.BindFlags = 0;
    desc.CPUAccessFlags = 0x20000;
    DX_CHECK(540, FUN_01307080(device, &desc, 0, &readback->staging));
    ResourceViewDesc013217d0 resourceDesc;
    resourceDesc.Format = 0x29;
    resourceDesc.ViewDimension = JS_SRV_DIMENSION_TEXTURE2D;
    resourceDesc.Texture2D.MostDetailedMip = 0;
    resourceDesc.Texture2D.MipLevels = 1;
    DX_CHECK(550, CreateShaderResourceView(readback->texture, &resourceDesc, &readback->resource));
    AccessViewDesc01324860 accessDesc;
    accessDesc.Format = 0x29;
    accessDesc.ViewDimension = JS_UAV_DIMENSION_TEXTURE2D;
    accessDesc.Texture2D.MipSlice = 0;
    DX_CHECK(558, FUN_01324860(readback->texture, &accessDesc, &readback->access));
}
