/* src/include/tlg_game_jsshaderresourceview.h: the render's shader resource
 * view, named by its source file (render/ps4/JsShaderResourceView.cpp,
 * config/homes.base.txt). Its creator CreateShaderResourceView (`new` 0x88) stores the
 * vtables of JsUnknown, Object0130acb0 (0x16c39a0) and then 0x16d8060 (its own,
 * the row _ZTV20JsShaderResourceView, config/vtables.derived.base.txt, stored
 * by that creator alone), sets the count at +0x8 to 1 and hands the view back
 * through its third argument. The render units' device makers
 * (tlg_game_jsdesc.h) hand back the same class. */
#ifndef TLG_GAME_JSSHADERRESOURCEVIEW_H
#define TLG_GAME_JSSHADERRESOURCEVIEW_H

#include "tlg_types.h"

#include "tlg_game_buffer013032d0.h"
#include "tlg_game_gnm.h"
#include "tlg_game_jsview.h"

/* the view dimensions (D3D11_SRV_DIMENSION's values, as the maker stores
 * them, 0x1321d06 to 0x132236b) */
enum { /* derived names */
       JS_SRV_DIMENSION_UNKNOWN = 0,
       JS_SRV_DIMENSION_BUFFER = 1,
       JS_SRV_DIMENSION_TEXTURE1D = 2,
       JS_SRV_DIMENSION_TEXTURE1DARRAY = 3,
       JS_SRV_DIMENSION_TEXTURE2D = 4,
       JS_SRV_DIMENSION_TEXTURE2DARRAY = 5,
       JS_SRV_DIMENSION_TEXTURE2DMS = 6,
       JS_SRV_DIMENSION_TEXTURE2DMSARRAY = 7,
       JS_SRV_DIMENSION_TEXTURE3D = 8,
       JS_SRV_DIMENSION_TEXTURECUBE = 9,
       JS_SRV_DIMENSION_TEXTURECUBEARRAY = 10,
       JS_SRV_DIMENSION_BUFFEREX = 11,
};

/* a raw buffer view's flag (D3D11_BUFFEREX_SRV_FLAG's) */
enum { JS_BUFFEREX_SRV_FLAG_RAW = 1 }; /* derived name */

struct ResourceViewDesc013217d0 { /* derived name: D3D11_SHADER_RESOURCE_VIEW_DESC */
    unsigned Format;              /* +0x0 */
    unsigned ViewDimension;       /* +0x4 */

    union {
        struct {
            unsigned FirstElement;
            unsigned NumElements;
        } Buffer;

        struct {
            unsigned MostDetailedMip;
            unsigned MipLevels;
        } Texture1D;

        struct {
            unsigned MostDetailedMip;
            unsigned MipLevels;
            unsigned FirstArraySlice;
            unsigned ArraySize;
        } Texture1DArray;

        struct {
            unsigned MostDetailedMip;
            unsigned MipLevels;
        } Texture2D;

        struct {
            unsigned MostDetailedMip;
            unsigned MipLevels;
            unsigned FirstArraySlice;
            unsigned ArraySize;
        } Texture2DArray;

        struct {
            unsigned FirstArraySlice;
            unsigned ArraySize;
        } Texture2DMSArray;

        struct {
            unsigned MostDetailedMip;
            unsigned MipLevels;
        } Texture3D;

        struct {
            unsigned MostDetailedMip;
            unsigned MipLevels;
        } TextureCube;

        struct {
            unsigned MostDetailedMip;
            unsigned MipLevels;
            unsigned First2DArrayFace;
            unsigned NumCubes;
        } TextureCubeArray;

        struct {
            unsigned FirstElement;
            unsigned NumElements;
            unsigned Flags;
        } BufferEx;
    };
};

class JsBuffer;

class JsShaderResourceView : public JsView
{
  public:
    /* the kind 0x18 (0x13218af) */
    JsShaderResourceView() : JsView(0x18) {}

    /* slot 3 (0x149a270), defined in JsShaderResourceView.cpp with the
     * keyword there (Initialize, in that file, names it without the vtable,
     * 0x1322402). The base has no direct call or jump to 0x149a270: the
     * slot is its only user. */
    virtual long UpdateResourceAddress();

    /* derived names: the view set up over its resource, which it takes a
     * reference of (the maker inlines it, 0x1321901 to 0x1322463); false
     * for a description the resource cannot have. Its buffer's part:
     * 0x1321d51 to 0x13222d4. */
    inline bool Initialize(Object016c3be0 *resource, const ResourceViewDesc013217d0 *pDesc);
    inline bool InitializeBuffer(const JsBuffer *pBuffer);

    ResourceViewDesc013217d0 desc; /* +0x40 */
    Texture01499fa0 texture;       /* +0x58 */
    Buffer013032d0 buffer;         /* +0x78 */
};

#endif
