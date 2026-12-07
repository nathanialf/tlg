/* src/game/anzu/engine_src/render/dev/RenderTarget.cpp: the render
 * library's render targets
 * (D:/trico/engine/anzu/engine_src/render/dev/RenderTarget.cpp, the file
 * its DirectX checks name; config/homes.base.txt). */
#include "tlg_types.h"
#include "tlg_game_jsunknown.h"
#include "tlg_game_object016b7840.h"
#include "tlg_game_string01331840.h"

/* derived name: a failed DirectX call reported: the file, the line and the
 * result formatted, the text not used further (the line is the original
 * source's, as the base passes it) */
#define DX_CHECK(line, call)                                                                       \
    do {                                                                                           \
        const int hr = (call);                                                                     \
        if (hr < 0) {                                                                              \
            String01331840 text;                                                                   \
            FUN_01331840(&text, "%s:%u DirectX call failed, hr=%08x\n",                            \
                         "D:\\trico\\engine\\anzu\\engine_src\\render\\dev\\RenderTarget.cpp",     \
                         line, hr);                                                                \
        }                                                                                          \
    } while (0)

/* derived names: the texture's maker (as leaf_00df3a10.cpp declares it):
 * the format index first of the arguments on the stack; nonzero when
 * made */
int FUN_00bd86d0(Object016b7840 *texture, u32 width, u32 height, u32 depth, int unknown4,
                 int unknown5, int format, int unknown7, const void *pixels, int unknown9,
                 int unknown10, const void *unknown11, int unknown12); /* derived name */

/* derived names: a depth stencil view's description, laid out as D3D11's
 * (the format 45 is D24_UNORM_S8_UINT; the dimension 3 a 2D texture's, 5
 * a multisampled one's; flag 1 a read-only depth) */
struct DepthStencilViewDesc01304dd0 { /* derived name */
    unsigned Format;
    unsigned ViewDimension;
    unsigned Flags;
    unsigned MipSlice;
};

struct View01304dd0; /* derived name: a depth stencil view */

/* derived name: the depth stencil view's maker (negative on failure, as an
 * HRESULT) */
int FUN_01304dd0(JsUnknown *resource, const DepthStencilViewDesc01304dd0 *desc,
                 View01304dd0 **view); /* derived name */

/* derived names: the multisampling's setting: none when 0 */
extern u16 D_5948908;

/* derived names: a depth target: its views (written and read-only) of the
 * texture and of the multisampled one, the two in use, the textures and
 * the size */
struct DepthTarget00bc42c0 { /* derived name */
    u8 unknown0[0x20];
    View01304dd0 *view;                  /* +0x20 */
    View01304dd0 *multisampledView;      /* +0x28 */
    View01304dd0 *currentView;           /* +0x30 */
    View01304dd0 *readOnlyView;          /* +0x38 */
    View01304dd0 *multisampledReadOnly;  /* +0x40 */
    View01304dd0 *currentReadOnly;       /* +0x48 */
    Object016b7840 *texture;             /* +0x50 */
    Object016b7840 *multisampledTexture; /* +0x58 */
    u32 width;                           /* +0x60 */
    u32 height;                          /* +0x64 */
};

/* derived names: the depth target made at the size given: its texture and
 * the texture's views, written and read-only, and with multisampling on
 * the same of a multisampled texture (two samples), whose views are then
 * the ones in use */
void FUN_00bc42c0(DepthTarget00bc42c0 *self, u32 width, u32 height) /* derived name */
{
    const u16 multisampling = D_5948908;
    const int samples = multisampling ? 2 : 1;
    self->texture = new Object016b7840;
    FUN_00bd86d0(self->texture, width, height, 0, 1, 0x40, 0x2c, 0x2e, 0, 1, 1, 0, 0);
    DepthStencilViewDesc01304dd0 desc;
    desc.Format = 45;
    desc.ViewDimension = 3;
    desc.Flags = 0;
    desc.MipSlice = 0;
    DX_CHECK(259, FUN_01304dd0(self->texture->shared40, &desc, &self->view));
    desc.Flags = 1;
    DX_CHECK(262, FUN_01304dd0(self->texture->shared40, &desc, &self->readOnlyView));
    if (multisampling) {
        self->multisampledTexture = new Object016b7840;
        FUN_00bd86d0(self->multisampledTexture, width, height, 0, 1, 0x40, 0x2c, 0x2e, 0, samples,
                     1, 0, 0);
        desc.ViewDimension = 5;
        desc.MipSlice = 0;
        desc.Flags = 0;
        DX_CHECK(276,
                 FUN_01304dd0(self->multisampledTexture->shared40, &desc, &self->multisampledView));
        desc.Flags = 1;
        DX_CHECK(278, FUN_01304dd0(self->multisampledTexture->shared40, &desc,
                                   &self->multisampledReadOnly));
        self->currentView = self->multisampledView;
        self->currentReadOnly = self->multisampledReadOnly;
    } else {
        self->currentView = self->view;
        self->currentReadOnly = self->readOnlyView;
    }
    self->width = width;
    self->height = height;
}
