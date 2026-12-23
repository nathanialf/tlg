/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object00d6eeb0.h"
#include "tlg_game_object016b8b70.h"
#include "tlg_game_object016bda38.h"

/* FUN_00c9ac00 (tlg_game_object016b8b70.h) */
Object016b8b70::Object016b8b70(const Name &name) : Object016ba268(name), unknown1e0(0)
{
    Member05938c40_38 *defaults = D_5938c40->unknown38;
    reference50.set(defaults->textures.whiteTexture.get());
    reference58.set(defaults->textures.normalTexture.get());
    reference60.set(defaults->textures.nonmetalSpecular.get());
    reference68.set(defaults->textures.whiteTexture.get());
    reference70.set(defaults->textures.blackTexture.get());
    reference78.set(defaults->textures.blackTexture.get());
    reference80.set(defaults->textures.normalTexture.get());
    reference88.set(defaults->textures.blackTexture.get());
    texTilePan = Float4A(1.0f, 1.0f, 0.0f, 0.0f);
    detailTilePan = Float4A(1.0f, 1.0f, 0.0f, 0.0f);
    detailBumpScale = 1.0f;
    detailUvSelect = 0;
    uvSelect = 0;
    uvScrollSpeed = Float4A(0.0f, 0.0f, 0.0f, 0.0f);
    uvScrollSnap = Float4A(1.0f, 1.0f, 1.0f, 1.0f);
    color.color = 0xffffffff;
    color.scale = 1.0f;
    specularIntensity = 0.04f;
    roughnessScale = 1.0f;
    bumpScale = 1.0f;
    emissiveIntensity = 1.0f;
    alphaThreshold = 0.5f;
    refractionAmount = 0.3f;
    refractionScale = 0.05f;
    incidenceAngleRampIntensity = 0.0f;
    incidenceAngleMaxIntensity = -1.0f;
    incidenceAngleRampRange = 0.0f;
    incidenceAngleYupCutoff = 0.0f;
    bloomIntensityOffset = 0.0f;
    materialFlags = 0;
    extStreamFlags = 0;
    twoSidedFlip = 0;
    parallax = Float2(0.0f, 0.0f);
    blendType = 0;
    renderPass = 0;
    renderPriority = 0;
    shaderFlags = 0;
    unknown168 = 0;
    customParamArray.clear();
    customTextures.clear();
    customTextureUsage = 1;
    color2.index = -1;
    color2.weight = 1.0f;
    color3.index = -1;
    color3.weight = 1.0f;
    unknown1b8 = 0;
    number = 0xffffffff;
    wetSpecularIntensity = 0.04f;
    wetRoughnessScale = 1.0f;
    wetBumpScale = 1.0f;
    compiled = 0;
    connectedToBatch = 0;
}

/* _ZN14Object016b8b70D1Ev, the complete destructor (tlg_game_object016b8b70.h):
 * the object taken out of the table at 0x593b140 under its lock, the last
 * entry moved into its place and given its number; the members'
 * destructors and the base's follow. FUN_00c9bef0, slot 1, is the deleting
 * one. */
/* The number is read once: the base keeps it in eax across the store of the
 * last entry into its slot (0xc9b7f3 to 0xc9b805). The array at +0x190 is
 * torn down by the shared destructor (0x134f620) and the block at +0x178
 * released in line where the link sees their units (leaf_0134f620.cpp,
 * leaf_00ebf3f0.cpp). */
Object016b8b70::~Object016b8b70()
{
    D_593b138.lock();
    const u32 index = number;
    if (index != 0xffffffff) {
        const u32 last = D_593b13c - 1;
        if (index < last) {
            D_593b140[index] = D_593b140[last];
            D_593b140[last]->number = index;
        }
        D_593b13c = last;
        D_593b140[last] = nullptr;
    }
    D_593b138.unlock();
}
