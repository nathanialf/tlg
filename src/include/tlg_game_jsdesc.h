/* src/include/tlg_game_jsdesc.h: the render device's texture and view
 * makers as the render library's units call them (render/dev/PostProcess.cpp,
 * render/dev/RendererLightProbeArray.cpp): the descriptions laid out as
 * D3D11's (the texture's 44 bytes, the views' format and dimension first).
 * Every name here is derived. */
#ifndef TLG_GAME_JSDESC_H
#define TLG_GAME_JSDESC_H

#include "tlg_types.h"

#include "tlg_game_jsunknown.h"

/* derived names: the renderer's device (+0x2c8 of the object at 0x5835fb0,
 * as leaf_00901550.cpp reads it), its textures and their views, counted
 * objects released through JsUnknown (RendererDev_Setup.cpp's 0xbc2400) */
struct Device012ff2f0; /* derived name */

class Texture01307080 : public JsUnknown
{
}; /* derived name */

class View013217d0 : public JsUnknown
{
}; /* derived name: a shader resource view */
struct View01324860; /* derived name: an unordered access view */

class View0131f910 : public JsUnknown
{
}; /* derived name: a render target view */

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
int FUN_01307080(Device012ff2f0 *device, const Texture2DDesc01307080 *desc, const void *initialData,
                 Texture01307080 **texture);
int FUN_013217d0(Texture01307080 *texture, const ResourceViewDesc013217d0 *desc,
                 View013217d0 **view);
int FUN_01324860(Texture01307080 *texture, const AccessViewDesc01324860 *desc, View01324860 **view);
int FUN_0131f910(Texture01307080 *texture, const void *desc, View0131f910 **view);

#endif
