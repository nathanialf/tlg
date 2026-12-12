/* src/game/anzu/engine_src/render/ps4/JsRenderTargetView.cpp: the render
 * target view of the render device (D:\trico\engine\anzu\engine_src\render\
 * ps4\JsRenderTargetView.cpp, as its reports name it). */
#include "tlg_types.h"
#include "tlg_libc.h"

#include "tlg_game_gnm.h"
#include "tlg_game_jstexture.h"
#include "tlg_game_object01499f70.h"

#define JS_RENDER_TARGET_VIEW_CPP /* derived name */                                               \
    "D:\\trico\\engine\\anzu\\engine_src\\render\\ps4\\JsRenderTargetView.cpp"

/* derived names: the view's render target made from its description: the
 * resource's clear word in both of the target's, then by the view dimension
 * the resource's target for the mip level and slices (a multisampled 2D
 * view: the resource's own target over all its slices); a buffer, or a
 * resource whose dimension is not the view's, is reported and left. The
 * view keeps the resource's serial. */
void FUN_0131f630(Object01499f70 *view)
{
    Object016c3be0 *resource = view->resource;
    const u32 clearWord = resource->clearWord150;
    view->target.clearWord0 = clearWord;
    view->target.clearWord1 = clearWord;
    const RenderTargetViewDesc01499f70 &desc = view->desc;
    const int dimension = resource->state124;
    switch (desc.ViewDimension) {
    case JS_RTV_DIMENSION_BUFFER:
        printf("%s(%d): ERROR : JsGraphics :BufferからRenderTagetViewは現状作れない\n",
               JS_RENDER_TARGET_VIEW_CPP, 32);
        break;
    case JS_RTV_DIMENSION_TEXTURE1D:
        if (dimension != JS_RESOURCE_DIMENSION_TEXTURE1D) {
            printf("%s(%d): ERROR : JsGraphics :Resourceのdimensionと "
                   "DESCで指定されたdimensionが異なる\n",
                   JS_RENDER_TARGET_VIEW_CPP, 41);
            break;
        }
        view->target = resource->FUN_0131fea0(desc.Texture1D.MipSlice, 0, 1);
        break;
    case JS_RTV_DIMENSION_TEXTURE1DARRAY:
        if (dimension != JS_RESOURCE_DIMENSION_TEXTURE1D) {
            printf("%s(%d): ERROR : JsGraphics :Resourceのdimensionと "
                   "DESCで指定されたdimensionが異なる\n",
                   JS_RENDER_TARGET_VIEW_CPP, 55);
            break;
        }
        view->target = resource->FUN_0131fea0(desc.Texture1DArray.MipSlice,
                                              desc.Texture1DArray.FirstArraySlice,
                                              desc.Texture1DArray.ArraySize);
        break;
    case JS_RTV_DIMENSION_TEXTURE2D:
        if (dimension != JS_RESOURCE_DIMENSION_TEXTURE2D) {
            printf("%s(%d): ERROR : JsGraphics :Resourceのdimensionと "
                   "DESCで指定されたdimensionが異なる\n",
                   JS_RENDER_TARGET_VIEW_CPP, 71);
            break;
        }
        view->target = resource->FUN_0131fea0(desc.Texture2D.MipSlice, 0, 1);
        break;
    case JS_RTV_DIMENSION_TEXTURE2DARRAY:
        if (dimension != JS_RESOURCE_DIMENSION_TEXTURE2D) {
            printf("%s(%d): ERROR : JsGraphics :Resourceのdimensionと "
                   "DESCで指定されたdimensionが異なる\n",
                   JS_RENDER_TARGET_VIEW_CPP, 85);
            break;
        }
        view->target = resource->FUN_0131fea0(desc.Texture2DArray.MipSlice,
                                              desc.Texture2DArray.FirstArraySlice,
                                              desc.Texture2DArray.ArraySize);
        break;
    case JS_RTV_DIMENSION_TEXTURE2DMS: {
        if (dimension != JS_RESOURCE_DIMENSION_TEXTURE2D) {
            printf("%s(%d): ERROR : JsGraphics :Resourceのdimensionと "
                   "DESCで指定されたdimensionが異なる\n",
                   JS_RENDER_TARGET_VIEW_CPP, 101);
            break;
        }
        RenderTarget0149a070 target = resource->target;
        target.setArrayView(0, 0);
        view->target = target;
        break;
    }
    case JS_RTV_DIMENSION_TEXTURE2DMSARRAY:
        if (dimension != JS_RESOURCE_DIMENSION_TEXTURE2D) {
            printf("%s(%d): ERROR : JsGraphics :Resourceのdimensionと "
                   "DESCで指定されたdimensionが異なる\n",
                   JS_RENDER_TARGET_VIEW_CPP, 113);
            break;
        }
        view->target = resource->FUN_0131fea0(0, desc.Texture2DMSArray.FirstArraySlice,
                                              desc.Texture2DMSArray.ArraySize);
        break;
    case JS_RTV_DIMENSION_TEXTURE3D:
        if (dimension != JS_RESOURCE_DIMENSION_TEXTURE3D) {
            printf("%s(%d): ERROR : JsGraphics :Resourceのdimensionと "
                   "DESCで指定されたdimensionが異なる\n",
                   JS_RENDER_TARGET_VIEW_CPP, 128);
            break;
        }
        view->target = resource->FUN_0131fea0(desc.Texture3D.MipSlice, desc.Texture3D.FirstWSlice,
                                              desc.Texture3D.WSize);
        break;
    }
    view->serial = view->resource->serial;
}
