/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_sce_kernel.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016b7840.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_object00d6eeb0.h"

/* the default image's 4x4 pixels (64 bytes; not typed, D18) */
extern const u32 D_179ec90[16];

/* the level an asset with none points at (tlg_game_object00d6eeb0.h); the
 * pixels are not its own (depth 0) */
Level00d6eeb0 D_57ac878 = {(u8 *)D_179ec90, 0x40, 0x10, 4, 4};

/* derived names: the renderer (the object at 0x5835fb0): its default
 * texture at +0x87a0 */
struct Object05835fb0 { /* derived name */
    u8 unknown0[0x87a0];
    Object016b7840 *defaultTexture; /* +0x87a0 */
};

extern Object05835fb0 *D_5835fb0;

void FUN_00cbd050(Object05945a38 *self); /* derived name (leaf_00cbd050.cpp) */
/* derived names: the texture loaded from the asset (JsTex.cpp; zero on
 * failure), then registered for it */
int FUN_00bd8dd0(Object016b7840 *texture, Object00d6eeb0 *asset);  /* derived name */
void FUN_00bdae10(Object016b7840 *texture, Object00d6eeb0 *asset); /* derived name */

/* derived name: the renderer's texture for the asset, null for no asset or
 * a failed load: FUN_00dfa570's making of it without the wait (its caller
 * holds the asset released), the renderer's default texture read again
 * after each store (called by FUN_00df2f80 and FUN_00c2ec20) */
Object016b7840 *FUN_00bafb90(Object05835fb0 *renderer, Object00d6eeb0 *asset) /* derived name */
{
    if (!asset)
        return 0;
    Object016b7840 *texture = asset->texture();
    if (asset->Object016b9108::flags)
        asset->slot5();
    if (!texture) {
        if (asset->levels == &D_57ac878 && !asset->data) {
            asset->setObject(renderer->defaultTexture);
            D_57ac878.setSize(renderer->defaultTexture->width, renderer->defaultTexture->height);
            asset->format = 0x57;
            return renderer->defaultTexture;
        }
        texture = new Object016b7840;
        if (!FUN_00bd8dd0(texture, asset)) {
            delete texture;
            return 0;
        }
        asset->setObject(texture);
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
JsUnknown *FUN_00dfa570(Object00d6eeb0 *asset) /* derived name */
{
    if (!asset)
        return 0;
    while (!(asset->flags16 & 2)) {
        FUN_00cbd050(D_5945a38);
        sceKernelUsleep(1000);
    }
    Object016b7840 *texture = asset->texture();
    if (asset->Object016b9108::flags)
        asset->slot5();
    if (!texture) {
        if (asset->levels == &D_57ac878 && !asset->data) {
            texture = D_5835fb0->defaultTexture;
            asset->setObject(texture);
            D_57ac878.setSize(texture->width, texture->height);
            asset->format = 0x57;
            return texture->shared48;
        }
        texture = new Object016b7840;
        if (!FUN_00bd8dd0(texture, asset)) {
            delete texture;
            return 0;
        }
        asset->setObject(texture);
        FUN_00bdae10(texture, asset);
    }
    return texture->shared48;
}
