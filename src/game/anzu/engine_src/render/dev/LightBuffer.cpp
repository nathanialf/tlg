/* src/game/anzu/engine_src/render/dev/LightBuffer.cpp: the render library's
 * light buffers (D:/trico/engine/anzu/engine_src/render/dev/LightBuffer.cpp,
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
            String01331840 text;                                                                   \
            FUN_01331840(&text, "%s:%u DirectX call failed, hr=%08x\n",                            \
                         "D:\\trico\\engine\\anzu\\engine_src\\render\\dev\\LightBuffer.cpp",      \
                         line, hr);                                                                \
        }                                                                                          \
    } while (0)

/* derived names: six structured buffers the lights are written into, and
 * a shader resource view of each */
struct LightBuffer {                /* derived name */
    JsUnknown *unknown0;            /* +0x0: 256 of 0x170 bytes */
    JsUnknown *unknown8;            /* +0x8: 4 of 0x170 bytes */
    JsUnknown *unknown10;           /* +0x10: 256 of 0x80 bytes */
    JsUnknown *unknown18[2];        /* +0x18: 64 of 0x100 bytes each */
    JsUnknown *unknown28;           /* +0x28: 256 of 0x170 bytes */
    JsShaderResourceView *views[6]; /* +0x30: the buffers' views in their order */
};

static const unsigned kBindShaderResource = 8; /* derived name */
static const unsigned kCpuWrite = 0x10000;     /* derived name */
static const unsigned kStructured = 0x40;      /* derived name */
static const unsigned kViewBuffer = 1;         /* derived name: D3D11_SRV_DIMENSION_BUFFER */

/* derived name: a dynamic structured buffer of `count` elements of `size`
 * bytes made, then its shader resource view (the view's failure reported at
 * the line given) */
#define MAKE_BUFFER(line, buffer, view, count, size)                                               \
    do {                                                                                           \
        JsBufferDesc desc;                                                                         \
        desc.ByteWidth = (count) * (size);                                                         \
        desc.Usage = JS_USAGE_DYNAMIC;                                                             \
        desc.BindFlags = kBindShaderResource;                                                      \
        desc.CPUAccessFlags = kCpuWrite;                                                           \
        desc.MiscFlags = kStructured;                                                              \
        desc.StructureByteStride = (size);                                                         \
        FUN_012ff2f0(device, &desc, 0, &(buffer));                                                 \
        ResourceViewDesc013217d0 viewDesc;                                                         \
        viewDesc.Format = 0;                                                                       \
        viewDesc.ViewDimension = kViewBuffer;                                                      \
        viewDesc.MostDetailedMip = 0;                                                              \
        viewDesc.MipLevels = (count);                                                              \
        DX_CHECK(line, FUN_013217d0((buffer), &viewDesc, &(view)));                                \
    } while (0)

/* derived name: the light buffers and their views made */
void FUN_00df9380(LightBuffer *self)
{
    JsDevice *device = D_5835fb0->unknown2c8;
    MAKE_BUFFER(43, self->unknown0, self->views[0], 256, 0x170);
    MAKE_BUFFER(68, self->unknown8, self->views[1], 4, 0x170);
    MAKE_BUFFER(93, self->unknown10, self->views[2], 256, 0x80);
    for (int i = 0; i < 2; ++i)
        MAKE_BUFFER(117, self->unknown18[i], self->views[3 + i], 64, 0x100);
    MAKE_BUFFER(142, self->unknown28, self->views[5], 256, 0x170);
}
