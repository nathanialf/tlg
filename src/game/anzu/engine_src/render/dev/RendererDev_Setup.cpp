/* src/game/anzu/engine_src/render/dev/RendererDev_Setup.cpp: the renderer's
 * setup (D:/trico/engine/anzu/engine_src/render/dev/RendererDev_Setup.cpp, the
 * file its DirectX checks name; config/homes.base.txt). */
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
                                "D:\\trico\\engine\\anzu\\engine_src\\render\\dev\\"               \
                                "RendererDev_Setup.cpp",                                           \
                                line, hr);                                                         \
        }                                                                                          \
    } while (0)

/* derived names: the renderer (the object at 0x5835fb0): its device at
 * +0x2c8 and a target of a size it draws into and reads (its texture, the
 * render target view and the shader resource view) */
struct Object05835fb0 { /* derived name */
    u8 unknown0[0x2c8];
    JsDevice *device; /* +0x2c8 */
    u8 unknown2d0[0x4038 - 0x2d0];
    u32 targetWidth;                      /* +0x4038 */
    u32 targetHeight;                     /* +0x403c */
    Texture01307080 *targetTexture;       /* +0x4040 */
    View0131f910 *targetView;             /* +0x4048 */
    JsShaderResourceView *targetResource; /* +0x4050 */
};

/* derived name: the target made again at a size (called at 0xba96a4 and
 * 0xbc2642), unless it is there at that size: an R11G11B10 float texture
 * (format 26) bound as a render target and a shader resource (0x28), misc
 * 0x10000, and its two views */
void FUN_00bc2400(Object05835fb0 *renderer, u32 width, u32 height)
{
    if (renderer->targetTexture) {
        if (renderer->targetWidth == width && renderer->targetHeight == height)
            return;
        renderer->targetTexture->Release();
        renderer->targetTexture = 0;
        if (renderer->targetResource) {
            renderer->targetResource->Release();
            renderer->targetResource = 0;
        }
        if (renderer->targetView) {
            renderer->targetView->Release();
            renderer->targetView = 0;
        }
    }
    renderer->targetWidth = width;
    renderer->targetHeight = height;
    Texture2DDesc01307080 desc;
    desc.Width = width;
    desc.Height = height;
    desc.MipLevels = 1;
    desc.ArraySize = 1;
    desc.Format = 26;
    desc.SampleDesc.Count = 1;
    desc.SampleDesc.Quality = 0;
    desc.Usage = 0;
    desc.BindFlags = 0x28;
    desc.CPUAccessFlags = 0;
    desc.MiscFlags = 0x10000;
    DX_CHECK(1925, FUN_01307080(renderer->device, &desc, 0, &renderer->targetTexture));
    DX_CHECK(1927, FUN_0131f910(renderer->targetTexture, 0, &renderer->targetView));
    ResourceViewDesc013217d0 resourceDesc;
    resourceDesc.Format = 26;
    resourceDesc.ViewDimension = JS_SRV_DIMENSION_TEXTURE2D;
    resourceDesc.Texture2D.MostDetailedMip = 0;
    resourceDesc.Texture2D.MipLevels = 1;
    DX_CHECK(1936, CreateShaderResourceView(renderer->targetTexture, &resourceDesc,
                                            &renderer->targetResource));
}
