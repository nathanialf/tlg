/* src/game/anzu/engine_src/render/dev/RendererLightProbeArray.cpp: the
 * renderer's array of light probes
 * (D:/trico/engine/anzu/engine_src/render/dev/RendererLightProbeArray.cpp, the
 * file its DirectX checks name; config/homes.base.txt). */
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
            String01331840 text("%s:%u DirectX call failed, hr=%08x\n",                            \
                                "D:\\trico\\engine\\anzu\\engine_src\\render\\dev\\"               \
                                "RendererLightProbeArray.cpp",                                     \
                                line, hr);                                                         \
        }                                                                                          \
    } while (0)

/* derived name: what each of the array's slots points to (not traced) */
struct Probe00bc2fc0;

/* derived names: the probes' cube maps as one cube array texture (BC6H, a
 * shader resource), its view, a slot for each probe, the probe count and
 * the faces' size */
struct LightProbeArray00bc2fc0 {    /* derived name */
    Texture01307080 *texture;       /* +0x0 */
    JsShaderResourceView *resource; /* +0x8 */
    Probe00bc2fc0 **probes;         /* +0x10 */
    u32 unknown18;
    u32 count; /* +0x1c */
    u32 size;  /* +0x20 */
};

/* derived name: the array made for a count of probes with faces of a size
 * and a count of mip levels (called at 0xbbfdc5 and 0xbbfde1): six faces a
 * probe, format 95 (BC6H_UF16), bound as a shader resource (8), a cube
 * texture (misc 4), viewed as a cube array (dimension 10) of every mip */
void FUN_00bc2fc0(LightProbeArray00bc2fc0 *array, u32 count, u32 size, u32 mipLevels)
{
    JsDevice *device = D_5835fb0->unknown2c8;
    Texture2DDesc01307080 desc;
    desc.Width = size;
    desc.Height = size;
    desc.MipLevels = mipLevels;
    desc.ArraySize = count * 6;
    desc.Format = 95;
    desc.SampleDesc.Count = 1;
    desc.SampleDesc.Quality = 0;
    desc.Usage = 0;
    desc.BindFlags = 8;
    desc.CPUAccessFlags = 0;
    desc.MiscFlags = 4;
    DX_CHECK(50, FUN_01307080(device, &desc, 0, &array->texture));
    ResourceViewDesc013217d0 resourceDesc;
    resourceDesc.Format = 95;
    resourceDesc.ViewDimension = JS_SRV_DIMENSION_TEXTURECUBEARRAY;
    resourceDesc.TextureCubeArray.MostDetailedMip = 0;
    resourceDesc.TextureCubeArray.First2DArrayFace = 0;
    resourceDesc.TextureCubeArray.MipLevels = 0xffffffff;
    resourceDesc.TextureCubeArray.NumCubes = count;
    DX_CHECK(61, CreateShaderResourceView(array->texture, &resourceDesc, &array->resource));
    array->probes = new Probe00bc2fc0 *[count];
    array->count = count;
    array->size = size;
}
