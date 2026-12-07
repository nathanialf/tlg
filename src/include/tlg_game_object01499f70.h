/* src/include/tlg_game_object01499f70.h: a render target view over a
 * resource (game region; docs/TARGETS.md): its description laid out as
 * D3D11's and the render target FUN_0131f630 (render/ps4/
 * JsRenderTargetView.cpp, its reports' file) makes from it, again whenever
 * the resource's serial is not the one the view saw (FUN_01499f70, slot 3
 * of the vtable at 0x16d7ff8). The first 0x30 bytes are not traced (the
 * view released through JsUnknown, tlg_game_jsdesc.h's View0131f910, is
 * likely the same object). Every name here is derived. */
#ifndef TLG_GAME_OBJECT01499F70_H
#define TLG_GAME_OBJECT01499F70_H

#include "tlg_types.h"
#include "tlg_game_gnm.h"
#include "tlg_game_object016c3be0.h"

/* the view dimensions (D3D11_RTV_DIMENSION's values; the jump table at
 * 0x155cc1c covers 1 to 8) */
enum { /* derived names */
       JS_RTV_DIMENSION_BUFFER = 1,
       JS_RTV_DIMENSION_TEXTURE1D = 2,
       JS_RTV_DIMENSION_TEXTURE1DARRAY = 3,
       JS_RTV_DIMENSION_TEXTURE2D = 4,
       JS_RTV_DIMENSION_TEXTURE2DARRAY = 5,
       JS_RTV_DIMENSION_TEXTURE2DMS = 6,
       JS_RTV_DIMENSION_TEXTURE2DMSARRAY = 7,
       JS_RTV_DIMENSION_TEXTURE3D = 8,
};

struct RenderTargetViewDesc01499f70 { /* derived name: D3D11_RENDER_TARGET_VIEW_DESC */
    unsigned Format;                  /* +0x0 */
    unsigned ViewDimension;           /* +0x4 */

    union {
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
            unsigned FirstArraySlice;
            unsigned ArraySize;
        } Texture2DMSArray;

        struct {
            unsigned MipSlice;
            unsigned FirstWSlice;
            unsigned WSize;
        } Texture3D;
    };
};

struct Object01499f70 { /* derived name */
    u8 unknown0[0x30];
    Object016c3be0 *resource;          /* +0x30 */
    long serial;                       /* +0x38: the resource's serial the target was made at */
    RenderTargetViewDesc01499f70 desc; /* +0x40 */
    RenderTarget0149a070 target;       /* +0x54 */
};

/* the render target made from the description (JsRenderTargetView.cpp) */
void FUN_0131f630(Object01499f70 *view); /* derived name */

/* the resource's render target for a mip level and a run of slices, by
 * value (0x131fea0, JsRenderTargetView.cpp's next function) */
RenderTarget0149a070 FUN_0131fea0(const Object016c3be0 *resource, u32 mipSlice, u32 firstSlice,
                                  u32 sliceCount); /* derived name */

#endif
