/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_sce_kernel.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016b7840.h"
#include "tlg_game_object05945a38.h"

/* derived names: an image the asset is made from: its pixels, their bytes,
 * a row's pitch, the width and the height */
struct Image00dfa570 { /* derived name */

    void setSize(u32 newWidth, u32 newHeight) /* derived name */
    {
        width = newWidth;
        height = newHeight;
    }

    const void *pixels; /* +0x0 */
    u32 size;           /* +0x8 */
    u32 pitch;          /* +0xc */
    u32 width;          /* +0x10 */
    u32 height;         /* +0x14 */
    u8 unknown18[0x8];
};

/* the default image's 4x4 pixels (64 bytes; not typed, D18) */
extern const u32 D_179ec90[16];

/* derived name: the image an asset with none points at; its size is the
 * renderer's default texture's once an asset falls back to it */
static Image00dfa570 D_57ac878 = {D_179ec90, 0x40, 0x10, 4, 4};

/* derived names: the renderer (the object at 0x5835fb0): its default
 * texture at +0x87a0 */
struct Object05835fb0 { /* derived name */
    u8 unknown0[0x87a0];
    Object016b7840 *defaultTexture; /* +0x87a0 */
};

extern Object05835fb0 *D_5835fb0;

/* derived names: a texture asset: the flag 2 at +0x16 set once it is
 * released to this thread (FUN_00cbd050), its flags at +0x20 (slot 5 run
 * for any), the texture made from it at +0x38, its data at +0x40, a format
 * at +0x50 and its image at +0x68 */
class Asset00dfa570 : public Object016b9108 /* derived name */
{
  public:
    virtual void slot5(); /* derived name: not traced */

    u8 unknown24[0x38 - 0x24];
    Object016b7840 *texture; /* +0x38 */
    void *data;              /* +0x40 */
    u8 unknown48[0x8];
    int format; /* +0x50 */
    u8 unknown54[0x68 - 0x54];
    Image00dfa570 *image; /* +0x68 */
};

void FUN_00cbd050(Object05945a38 *self); /* derived name (leaf_00cbd050.cpp) */
/* derived names: the texture loaded from the asset (JsTex.cpp; zero on
 * failure), then registered for it */
int FUN_00bd8dd0(Object016b7840 *texture, Asset00dfa570 *asset);  /* derived name */
void FUN_00bdae10(Object016b7840 *texture, Asset00dfa570 *asset); /* derived name */

/* derived name: the renderer's texture for the asset, null for no asset or
 * a failed load: FUN_00dfa570's making of it without the wait (its caller
 * holds the asset released), the renderer's default texture read again
 * after each store (called by FUN_00df2f80 and FUN_00c2ec20) */
Object016b7840 *FUN_00bafb90(Object05835fb0 *renderer, Asset00dfa570 *asset) /* derived name */
{
    if (!asset)
        return 0;
    Object016b7840 *texture = asset->texture;
    if (asset->flags)
        asset->slot5();
    if (!texture) {
        if (asset->image == &D_57ac878 && !asset->data) {
            asset->texture = renderer->defaultTexture;
            D_57ac878.setSize(renderer->defaultTexture->width, renderer->defaultTexture->height);
            asset->format = 0x57;
            return renderer->defaultTexture;
        }
        texture = new Object016b7840;
        if (!FUN_00bd8dd0(texture, asset)) {
            delete texture;
            return 0;
        }
        asset->texture = texture;
        FUN_00bdae10(texture, asset);
    }
    return texture;
}

/* derived name: the asset's texture's view (+0x48), null for no asset or a
 * failed load: waits until the asset is released to this thread, runs slot
 * 5 for an asset with flags, then makes the texture once: an asset with
 * the default image and no data takes the renderer's default texture
 * (format 0x57) and gives the default image its size; any other is loaded
 * into a new texture (called by FUN_00df9f50) */
JsUnknown *FUN_00dfa570(Asset00dfa570 *asset) /* derived name */
{
    if (!asset)
        return 0;
    while (!(asset->flags16 & 2)) {
        FUN_00cbd050(D_5945a38);
        sceKernelUsleep(1000);
    }
    Object016b7840 *texture = asset->texture;
    if (asset->flags)
        asset->slot5();
    if (!texture) {
        if (asset->image == &D_57ac878 && !asset->data) {
            texture = D_5835fb0->defaultTexture;
            asset->texture = texture;
            D_57ac878.setSize(texture->width, texture->height);
            asset->format = 0x57;
            return texture->shared48;
        }
        texture = new Object016b7840;
        if (!FUN_00bd8dd0(texture, asset)) {
            delete texture;
            return 0;
        }
        asset->texture = texture;
        FUN_00bdae10(texture, asset);
    }
    return texture->shared48;
}
