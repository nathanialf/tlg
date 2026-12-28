/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b91f0.h"
#include "tlg_game_constants01376390.h"
#include "tlg_game_object01388080.h"
#include "tlg_game_object013b3a80.h"

/* derived name: the game's zero vector (float4_points.cpp), aligned: its copy is a memcpy until
 * the link evaluates that unit's constructor (func_00afd100.cpp) */
extern const Float4A FLOAT4A_ZERO;

/* derived names: the material of a particle: its values given one by one, the
 * matrices the identity, the texture at +0x60 the game's default one
 * (Member05938c40_38's +0x38, in place of the base's +0x48), then one entry
 * in each array */
Object016b91f0::Object016b91f0(const Name &name) : Object016b8b70(name)
{
    unknown260[0] = 0.0f;
    unknown260[1] = 0.0f;
    unknown260[2] = 1.0f;
    unknown260[3] = 1.0f;
    unknown260[4] = 0.0f;
    unknown260[5] = 2.0f;
    unknown260[6] = 0.0f;
    unknown260[7] = 0.0f;
    unknown280 = 0.0f;
    unknown284 = 1.0f;
    unknown288[0] = 0.0f;
    unknown288[1] = 0.0f;
    unknown288[2] = 1.0f;
    unknown288[3] = 1.0f;
    unknown288[4] = 1.0f;
    unknown288[5] = 1.0f;
    unknown288[6] = 0.0f;
    unknown288[7] = 0.0f;
    unknown2a8 = 1.0f;
    unknown2b4 = 4;
    unknown2b8 = 1;
    unknown2bc = 0;
    unknown2c0 = 4;
    unknown2cc = 0;
    const IndexedWeight016b91f0 none = {-1, 1.0f};
    unknown520 = none;
    matrix310.setIdentity();
    matrix350.setIdentity();
    matrix390.setIdentity();
    matrix3d0.setIdentity();
    matrix410.setIdentity();
    memset(unknown450, 0, sizeof(unknown450));
    unknown4cc = 0;
    fov = 90.0f;
    unknown4d4 = 21.65f;
    unknown4d8 = 90.0f;
    unknown4dc = 21.65f;
    zoom = 1.0f;
    aspect = 1.0f;
    minz = 1.0f;
    maxz = 100.0f;
    unknown4b0 = FLOAT4A_ZERO;
    screenOffset = Float2Data();
    unknown4f0 = -1;
    unknown538 = 0;
    owned5b0 = 0;
    unknown5bc = 0;
    unknown5c0.x = 0.0f;
    unknown5c0.y = 0.0f;
    unknown540[0] = 0.0f;
    unknown540[1] = 0.0f;
    unknown540[2] = 0.0f;
    unknown540[3] = 0.0f;
    unknown550 = 1.0f;
    unknown554[0] = 1.0f;
    unknown554[1] = 1.0f;
    unknown554[2] = 0.0f;
    unknown554[3] = 0.0f;
    unknown564 = 0.0f;
    for (int i = 0; i < 4; ++i)
        for (int j = 0; j < 4; ++j)
            matrix570[i][j] = i == j ? 1.0f : 0.0f;
    for (int i = 0; i < 4; ++i)
        for (int j = 0; j < 4; ++j)
            matrix2d0[i][j] = i == j ? 1.0f : 0.0f;
    reference60.set(D_5938c40->unknown38->textures.blackTexture.get());
    FUN_00cca460(this, 1);
}

Object016b91f0::~Object016b91f0()
{
    array1e8.clear(0);
    array200.clear(0);
    array218.clear(0);
    array230.clear(0);
    array248.clear(0);
    delete owned5b0;
}
