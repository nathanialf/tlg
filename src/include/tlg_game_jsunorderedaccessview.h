/* src/include/tlg_game_jsunorderedaccessview.h: the render's unordered
 * access view, named by its source file (render/ps4/JsUnorderedAccessView.cpp,
 * the home of its creator FUN_01324860 in config/homes.base.txt). The creator
 * stores the vtables of JsUnknown, Object0130acb0 and then 0x16d8090 (its own,
 * the row _ZTV21JsUnorderedAccessView, config/vtables.derived.base.txt), sets
 * the count at +0x8 to 1 and hands the view back through its third argument
 * (`mov [r14], r15`). The render units' device makers (tlg_game_jsdesc.h)
 * hand back this class; the contexts bind it and read its initial count at
 * +0x88. */
#ifndef TLG_GAME_JSUNORDEREDACCESSVIEW_H
#define TLG_GAME_JSUNORDEREDACCESSVIEW_H

#include "tlg_types.h"

#include "tlg_game_buffer013032d0.h"
#include "tlg_game_gnm.h"
#include "tlg_game_jsview.h"

/* the view dimensions (D3D11_UAV_DIMENSION's; the maker's table 0x155cd2c
 * covers 0 to 6, the three dimensional one 6, 0x1324e01) */
enum { /* derived names */
       JS_UAV_DIMENSION_UNKNOWN = 0,
       JS_UAV_DIMENSION_BUFFER = 1,
       JS_UAV_DIMENSION_TEXTURE1D = 2,
       JS_UAV_DIMENSION_TEXTURE1DARRAY = 3,
       JS_UAV_DIMENSION_TEXTURE2D = 4,
       JS_UAV_DIMENSION_TEXTURE2DARRAY = 5,
       JS_UAV_DIMENSION_TEXTURE3D = 6,
};

/* a buffer view's flags (D3D11_BUFFER_UAV_FLAG's) */
enum { /* derived names */
       JS_BUFFER_UAV_FLAG_RAW = 1,
       JS_BUFFER_UAV_FLAG_APPEND = 2,
};

struct AccessViewDesc01324860 { /* derived name: D3D11_UNORDERED_ACCESS_VIEW_DESC */
    unsigned Format;            /* +0x0 */
    unsigned ViewDimension;     /* +0x4 */

    union {
        struct {
            unsigned FirstElement;
            unsigned NumElements;
            unsigned Flags;
        } Buffer;

        struct {
            unsigned MipSlice;
        } Texture1D;

        struct {
            unsigned MipSlice;
            unsigned FirstArraySlice;
            unsigned ArraySize;
        } Texture1DArray;

        struct {
            unsigned MipSlice;
        } Texture2D;

        struct {
            unsigned MipSlice;
            unsigned FirstArraySlice;
            unsigned ArraySize;
        } Texture2DArray;

        struct {
            unsigned MipSlice;
            unsigned FirstWSlice;
            unsigned WSize;
        } Texture3D;
    };
};

class JsBuffer;

class JsUnorderedAccessView : public JsView
{
  public:
    /* the kind 0x19 (0x13248bb) */
    JsUnorderedAccessView() : JsView(0x19) {}

    /* slot 3 (0x149acd0), defined in JsUnorderedAccessView.cpp with the
     * keyword there (Initialize, in that file, names it without the vtable,
     * 0x1324f33). The base has no direct call or jump to 0x149acd0: the
     * slot is its only user. */
    virtual long UpdateResourceAddress();

    /* derived names: the view set up over its resource, which it takes a
     * reference of (the maker inlines it, 0x1324e66 to 0x1324f8d); false
     * for a description the resource cannot have. Its buffer's part:
     * 0x1324fbc to 0x1325219. */
    inline bool Initialize(Object016c3be0 *resource, const AccessViewDesc01324860 *pDesc);
    inline bool InitializeBuffer(const JsBuffer *pBuffer);

    AccessViewDesc01324860 desc; /* +0x40 */
    Texture01499fa0 texture;     /* +0x54 */
    Buffer013032d0 buffer;       /* +0x74 */
    u32 counterSlot;  /* derived name; +0x84: the index of its count (JsDeviceContext's slot 16) */
    u32 initialCount; /* derived name; +0x88 */
};

#endif
