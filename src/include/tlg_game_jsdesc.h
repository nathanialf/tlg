/* src/include/tlg_game_jsdesc.h: the render device's texture and view
 * makers as the render library's units call them (render/dev/PostProcess.cpp,
 * render/dev/RendererLightProbeArray.cpp): the descriptions laid out as
 * D3D11's (the texture's 44 bytes, the views' format and dimension first).
 * Every name here is derived. */
#ifndef TLG_GAME_JSDESC_H
#define TLG_GAME_JSDESC_H

#include "tlg_types.h"

#include "tlg_game_jsshaderresourceview.h"
#include "tlg_game_jsunorderedaccessview.h"
#include "tlg_game_jsunknown.h"

/* derived names: the renderer's device (+0x2c8 of the object at 0x5835fb0,
 * as leaf_00901550.cpp reads it; JsDevice, tlg_game_object05adaaa8.h), its
 * buffers, textures and their views, counted objects released through
 * JsUnknown (RendererDev_Setup.cpp's 0xbc2400) */

/* the usages, as IsGarlic's check names the first and the last (the check
 * is `Usage < 4`, the test `Usage < 3`) */
enum JsUsage /* derived name */
{
    JS_USAGE_DEFAULT = 0,
    JS_USAGE_IMMUTABLE = 1, /* CreateBuffer's check names it (0x15cbc1c) */
    JS_USAGE_DYNAMIC = 2,   /* derived name */
    JS_USAGE_STAGING = 3,
};

/* the buffer's description (D3D11_BUFFER_DESC's layout, 24 bytes): the
 * names ByteWidth, Usage, BindFlags and MiscFlags are CreateBuffer's and
 * Initialize's checks' (0x15cbe88, 0x15cbcd6, 0x15cbd84, 0x15cbd4b) */
struct JsBufferDesc {
    u32 ByteWidth;           /* +0x0 */
    JsUsage Usage;           /* +0x4 */
    u32 BindFlags;           /* +0x8 */
    u32 CPUAccessFlags;      /* +0xc (derived name) */
    u32 MiscFlags;           /* +0x10 */
    u32 StructureByteStride; /* +0x14: a structured buffer's element size (derived name) */
};

/* a resource's initial data (D3D11_SUBRESOURCE_DATA's layout; the names
 * pInitialData and SysMemSlicePitch are Initialize's check's, 0x15cbd24) */
struct JsSubresourceData {
    const void *pSysMem;  /* +0x0 (derived name) */
    u32 SysMemPitch;      /* +0x8 (derived name) */
    u32 SysMemSlicePitch; /* +0xc */
};

/* the device's CreateBuffer (its reports' function name, JsBuffer.cpp
 * 105 and 106; leaf_012ff060.cpp): a buffer made from the description
 * and, unless it is given none, its initial data, stored in *ppBuffer */
void FUN_012ff2f0(JsDevice *device, const JsBufferDesc *pDesc,
                  const JsSubresourceData *pInitialData, JsUnknown **ppBuffer);

struct Texture2DDesc01307080 { /* derived name: D3D11_TEXTURE2D_DESC */
    unsigned Width;
    unsigned Height;
    unsigned MipLevels;
    unsigned ArraySize;
    unsigned Format;
    unsigned SampleCount;
    unsigned SampleQuality;
    unsigned Usage;
    unsigned BindFlags;
    unsigned CPUAccessFlags;
    unsigned MiscFlags;
};

/* derived names: a texture keeps its description at +0x180, as JsBuffer
 * keeps its own (tlg_game_jsbuffer.h; ComputeInterface.cpp's 0xdf3010 reads
 * the size there) */
class Texture01307080 : public JsUnknown
{
  public:
    u8 unknown1c[0x180 - 0x1c]; /* from JsUnknown's tail (its kind at +0x18) */
    Texture2DDesc01307080 desc; /* +0x180 */
}; /* derived name */

class View0131f910 : public JsUnknown
{
}; /* derived name: a render target view */

struct ResourceViewDesc013217d0 { /* derived name: D3D11_SHADER_RESOURCE_VIEW_DESC */
    unsigned Format;
    unsigned ViewDimension;
    unsigned MostDetailedMip;
    unsigned MipLevels;
    /* the cube array's (dimension 10) first face and count; the rest of the
     * dimensions' union, unset by a 2D view (24 bytes in all) */
    unsigned First2DArrayFace;
    unsigned NumCubes;
};

struct AccessViewDesc01324860 { /* derived name: D3D11_UNORDERED_ACCESS_VIEW_DESC */
    unsigned Format;
    unsigned ViewDimension;
    unsigned MipSlice;
    /* the rest of the dimensions' union, unset by a 2D view (20 bytes in
     * all) */
    unsigned unknownc;
    unsigned unknown10;
};

/* derived names: the device's CreateTexture2D and the texture's view
 * makers (negative on failure, as an HRESULT) */
int FUN_01307080(JsDevice *device, const Texture2DDesc01307080 *desc, const void *initialData,
                 Texture01307080 **texture);
/* the shader resource view's maker takes any resource: a texture or a
 * buffer (render/dev/LightBuffer.cpp's 0xdf9380) */
int FUN_013217d0(JsUnknown *resource, const ResourceViewDesc013217d0 *desc,
                 JsShaderResourceView **view);
/* the unordered access view's maker takes any resource as well: a texture
 * or a buffer (ComputeInterface.cpp's createResources passes its buffer at
 * +0x608) */
int FUN_01324860(JsUnknown *resource, const AccessViewDesc01324860 *desc,
                 JsUnorderedAccessView **view);
int FUN_0131f910(Texture01307080 *texture, const void *desc, View0131f910 **view);

class JsDeviceContext;

/* derived names: a texture's subresource copied into another's on the
 * device context (the destination first; leaf_00df3550.cpp, 0xdf3010, and
 * CopyResource with its resources, leaf_01312690.cpp) */
void FUN_01312910(JsDeviceContext *self, JsUnknown *destination, u32 destinationIndex,
                  JsUnknown *source, u32 sourceIndex);

#endif
