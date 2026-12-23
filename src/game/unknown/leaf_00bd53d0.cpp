/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_math.h"
#include "tlg_game_jsbuffer.h"
#include "tlg_game_jsdevicecontext.h"
#include "tlg_game_object00d6eeb0.h"
#include "tlg_game_object01388080.h"
#include "tlg_game_object016b7840.h"
#include "tlg_game_object016b8b70.h"

/* derived names: the custom shaders' constants, seven vectors */
struct Constants00bd53d0 { /* derived name */
    Float4A values[7];
};

/* derived names: the renderer (the object at 0x5835fb0) as FUN_00bd53d0
 * reads it: the custom shaders' constant buffer at +0xe80 */
struct Object05835fb0 { /* derived name */
    u8 unknown0[0xe80];
    JsConstants<Constants00bd53d0> customConstants; /* +0xe80 */
};

extern Object05835fb0 *D_5835fb0;

/* derived names: what a drawn object's own binding fills: the constants and
 * the eight textures */
struct Bindings00bd53d0 { /* derived name */
    Float4A *constants;
    JsShaderResourceView **textures;
};

/* derived names: what a drawn object binds itself: slot 11 fills the
 * bindings for the material and returns the stages the textures go to, 0
 * for the material's own */
class Binder00bd53d0 /* derived name */
{
  public:
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual void slot9();
    virtual void slot10();
    virtual int slot11(Bindings00bd53d0 *bindings, Object016b8b70 *material, int pass);
};

/* derived name: the renderer's texture for an asset (leaf_00dfa570.cpp) */
Object016b7840 *FUN_00bafb90(Object05835fb0 *renderer, Object00d6eeb0 *asset);

/* derived name: the view of an asset's texture, none when it has no texture
 * (the test and the load at 0xbd5433, 0xbd5607 and 0xbd5630) */
static inline JsShaderResourceView *textureView(Object00d6eeb0 *asset)
{
    Object016b7840 *texture = FUN_00bafb90(D_5835fb0, asset);
    return texture ? texture->shared48 : nullptr;
}

/* derived names: the constants and the textures of a custom shader bound for
 * a draw: every texture the game's default at first, then what the drawn
 * object's binder fills, or else the material's: up to seven vectors, and
 * under the textures' lock up to eight textures (the game's other default
 * for one with no view). The textures go to slots 24 to 31 of stage 1 and 56
 * to 63 of stage 0 as the usage says, the constants to slot 12 of both. A
 * material with no custom shader and no name at +0x1bc drawn without a
 * binder binds nothing. */
void FUN_00bd53d0(Object05835fb0 *renderer, JsDeviceContext *context, Object016b8b70 *material,
                  Binder00bd53d0 *binder)
{
    if (!binder && !material->customDefinition.index && !material->CustomShader.get())
        return;
    JsShaderResourceView *view = textureView(D_5938c40->unknown38->textures.whiteTexture.get());
    JsShaderResourceView *textures[8];
    for (int i = 0; i < 8; ++i)
        textures[i] = view;
    Bindings00bd53d0 bindings = {renderer->customConstants.data.values, textures};
    int usage = binder ? binder->slot11(&bindings, material, 0) : 0;
    if (!usage) {
        usage = material->customTextureUsage;
        const unsigned given = material->customParamArray.size();
        const unsigned params = given < 7 ? given : 7;
        const Float4A *values = material->customParamArray.begin();
        for (unsigned i = 0; i < params; ++i)
            bindings.constants[i] = values[i];
        material->customTextures.lock.lock();
        const unsigned kept = material->customTextures.size();
        const unsigned count = kept < 8 ? kept : 8;
        for (int i = 0; i < count; ++i) {
            JsShaderResourceView *own =
                textureView(static_cast<Object00d6eeb0 *>(material->customTextures.at(i).get()));
            if (!own)
                own = textureView(D_5938c40->unknown38->textures.blackTexture.get());
            bindings.textures[i] = own;
        }
        material->customTextures.lock.unlock();
    }
    if (usage & 1)
        context->SetShaderResources(1, 24, 8, textures);
    if (usage & 2)
        context->SetShaderResources(0, 56, 8, textures);
    renderer->customConstants.update(context);
    JsBuffer *const buffer = renderer->customConstants.getBuffer();
    context->SetConstantBuffers(0, 12, 1, &buffer);
    context->SetConstantBuffers(1, 12, 1, &buffer);
}
