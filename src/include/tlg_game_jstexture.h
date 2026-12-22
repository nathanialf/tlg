/* src/include/tlg_game_jstexture.h: the render's textures of one, two and
 * three dimensions over the resource class Object016c3be0 (the executable
 * names "JsTexture1D", "JsTexture2D" and "JsTexture3D"), each with its
 * description at +0x180 laid out as D3D11's, as JsBuffer keeps its own
 * there (tlg_game_jsbuffer.h). The fields are named as D3D11's and read by
 * JsDeviceContext::CopyResource (leaf_01312690.cpp); the rest is not
 * traced. */
#ifndef TLG_GAME_JSTEXTURE_H
#define TLG_GAME_JSTEXTURE_H

#include "tlg_types.h"

#include "tlg_game_jsdesc.h"
#include "tlg_game_object016c3be0.h"

/* the dimensions CopyResource tells apart (D3D11_RESOURCE_DIMENSION's
 * values; the buffer's is JS_RESOURCE_DIMENSION_BUFFER) */
enum { /* derived names */
       JS_RESOURCE_DIMENSION_TEXTURE1D = 2,
       JS_RESOURCE_DIMENSION_TEXTURE2D = 3,
       JS_RESOURCE_DIMENSION_TEXTURE3D = 4,
};

struct JsTexture1DDesc { /* derived name: D3D11_TEXTURE1D_DESC */
    u32 Width;           /* +0x0 */
    u32 MipLevels;       /* +0x4 */
    u32 ArraySize;       /* +0x8 */
    u32 Format;          /* +0xc */
    u32 Usage;           /* +0x10 */
    u32 BindFlags;       /* +0x14 */
    u32 CPUAccessFlags;  /* +0x18 */
    u32 MiscFlags;       /* +0x1c */
};

struct JsTexture3DDesc { /* derived name: D3D11_TEXTURE3D_DESC */
    u32 Width;           /* +0x0 */
    u32 Height;          /* +0x4 */
    u32 Depth;           /* +0x8 */
    u32 MipLevels;       /* +0xc */
    u32 Format;          /* +0x10 */
    u32 Usage;           /* +0x14 */
    u32 BindFlags;       /* +0x18 */
    u32 CPUAccessFlags;  /* +0x1c */
    u32 MiscFlags;       /* +0x20 */
};

class JsTexture1D : public Object016c3be0 /* derived name */
{
  public:
    u8 unknown178[0x180 - 0x178];
    JsTexture1DDesc desc; /* +0x180 */
};

class JsTexture2D : public Object016c3be0 /* derived name */
{
  public:
    u8 unknown178[0x180 - 0x178];
    Texture2DDesc01307080 desc; /* +0x180 */
};

class JsTexture3D : public Object016c3be0 /* derived name */
{
  public:
    u8 unknown178[0x180 - 0x178];
    JsTexture3DDesc desc; /* +0x180 */
};

/* derived names: the device's CreateTexture1D and CreateTexture3D, as
 * FUN_01307080 (tlg_game_jsdesc.h) makes the ones of two dimensions */
int FUN_01309e50(JsDevice *device, const JsTexture1DDesc *desc, const void *initialData,
                 JsTexture1D **texture);
int FUN_01306590(JsDevice *device, const JsTexture3DDesc *desc, const void *initialData,
                 JsTexture3D **texture);

#endif
