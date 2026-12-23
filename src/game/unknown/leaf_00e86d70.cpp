/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object01388080.h"
#include "tlg_game_object016b8a10.h"
#include "tlg_game_object016b8b70.h"
#include "tlg_game_object016b9108_inline.h"
#include "tlg_game_object016ba158.h"
#include "tlg_game_object016ba190.h"
#include "tlg_game_object016be130.h"

/* derived names: the material of a renderable's first batch made to show an
 * emitter: its blend mode, the first texture of each of the emitter's two
 * lists (white and the default one for an empty list), and its tiling from
 * the keyframes and the orientations of the texture's animation. Called by
 * FUN_00cc8100. */
void FUN_00e86d70(Object016ba190 *renderable, Object016be130 *emitter) /* derived name */
{
    Member05938c40_38 *defaults = D_5938c40->unknown38;
    const AtomicRef0045c470<Object016b9108> batch = renderable->references68.at(0);
    Object016b8a10 *material =
        static_cast<Object016b8a10 *>(static_cast<Object016ba158 *>(batch.get())->held50.get());
    material->flags78 &= ~7;
    switch (emitter->blendMode) {
    case 0:
        material->flags78 |= 2;
        break;
    case 1:
        material->flags78 |= 4;
        break;
    case 2:
        material->flags78 |= 1;
        break;
    }
    if (emitter->objects2a8.size())
        material->held40 = emitter->objects2a8.at(0);
    else
        material->held40.set(defaults->textures.whiteTexture.get());
    if (emitter->objects2c0.size())
        material->held48 = emitter->objects2c0.at(0);
    else
        material->held48.set(defaults->textures.normalTexture.get());
    if (const Object016d3168 *animation =
            static_cast<Object016d3168 *>(emitter->reference2f8.get())) {
        const unsigned keyframes = animation->numKeyframes;
        const unsigned orientations = animation->numOrientations;
        const float columns = keyframes == 0 ? 1.0f : float(keyframes);
        const float rows = orientations == 0 ? 1.0f : float(orientations);
        static_cast<Object016b8b70 *>(material->definition.get())->texTilePan =
            Float4A(1.0f / columns, 1.0f / rows, columns, rows);
    } else {
        static_cast<Object016b8b70 *>(material->definition.get())->texTilePan =
            Float4A(1.0f, 1.0f, 1.0f, 1.0f);
    }
}
