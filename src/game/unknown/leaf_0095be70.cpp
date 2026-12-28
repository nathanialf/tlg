/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_constants01376390.h"
#include "tlg_game_difference.h"
#include "tlg_game_multibase.h"
#include "tlg_game_object013b3a80.h"
#include "tlg_game_object016ba730.h"
#include "tlg_game_record0095be70.h"
#include "tlg_game_vector.h"
#include "tlg_libc.h"

/* derived name: slot 9 of the vtable at 0x16b0fb0: the record filled by the base's slot 9, then this
 * class's fields (+0x204 on) put in the record and in its material; 0 when the base's has nothing to
 * draw. The compiler emits beside it the thunk 0x95c370 for the base at +0x120. */
// NONMATCHING: 1,261 bytes for 1,270, 270 of 280 instructions aligned in a mini (round 2848S)
int Object016b0fb0::FUN_00959ad0(Record0095be70 *record)
{
    if (!Object016c7b78::FUN_00959ad0(record))
        return 0;

    const int bits = unknown1f4;
    const int blended = (bits & 0x18) != 0;
    const int additive = (bits & 0x10) != 0;
    record->unknown20 = blended;
    record->unknown24 = additive;
    if (unknown1f4 & 0x18) {
        if (Object016b91f0 *material = record->particleMaterial) {
            material->unknown2c4 = 0;
            record->unknown28 = 0;
        }
    } else if (unknown1f4 & 0x20) {
        if (Object016b91f0 *material = record->particleMaterial) {
            material->unknown2c4 = 1;
            record->unknown28 = 1;
        }
    } else {
        if (Object016b91f0 *material = record->particleMaterial) {
            material->unknown2c4 = 0;
            record->unknown28 = 0;
        }
    }
    if (record->material) {
        const int kind = unknown20c;
        record->material->flags78 &= ~7;
        switch (kind) {
        case 0:
            record->material->flags78 |= 2;
            break;
        case 1:
            record->material->flags78 |= 4;
            break;
        case 2:
            record->material->flags78 |= 1;
            break;
        }
    }
    if (Object016b91f0 *material = record->particleMaterial)
        material->unknown2c8 = unknown210;
    if (Object016b91f0 *material = record->particleMaterial) {
        material->unknown260[0] = unknown220[0];
        material->unknown260[1] = unknown220[1];
    }
    if (Object016b91f0 *material = record->particleMaterial) {
        const float from = unknown220[2];
        const float to = unknown220[3];
        if (difference(from, to) < 1e-5f) {
            material->unknown260[6] = from;
            material->unknown260[7] = to;
            material->unknown280 = 0.0f;
        } else {
            const float scale = 1.0f / (to - from);
            material->unknown260[6] = from;
            material->unknown260[7] = to;
            material->unknown280 = scale;
        }
    }
    record->unknown2c = unknown238 != 0;
    record->unknown30 = unknown240 != 0;
    record->unknown3c = unknown238 == 2;
    record->unknown34 = unknown294 != 0;
    const int options = unknown284;
    record->unknown60 = options;
    if (options & 4) {
        if (Object016b91f0 *material = record->particleMaterial)
            material->unknown2bc = 1;
    } else {
        if (Object016b91f0 *material = record->particleMaterial)
            material->unknown2bc = 0;
    }
    if (Object016b91f0 *material = record->particleMaterial)
        material->unknown284 = unknown24c[1];
    if (Object016b91f0 *material = record->particleMaterial)
        material->unknown288[0] = unknown24c[2];
    const float value = unknown24c[3];
    if (Object016b91f0 *material = record->particleMaterial) {
        record->unknown38 = value != 0.0f;
        material->unknown288[1] = value;
    }
    if (Object016b91f0 *material = record->particleMaterial)
        material->unknown288[2] = unknown24c[4];
    if (Object016b91f0 *material = record->particleMaterial)
        material->unknown288[3] = unknown24c[5];
    if (Object016b91f0 *material = record->particleMaterial)
        material->unknown288[4] = unknown24c[6];
    if (Object016b91f0 *material = record->particleMaterial) {
        const float count = float(unknown26c);
        material->unknown260[2] = unknown24c[7];
        material->unknown260[3] = count;
    }
    if (Object016b91f0 *material = record->particleMaterial)
        material->unknown2a8 = unknown270;
    if (Object016b91f0 *material = record->particleMaterial) {
        if (unknown230 >= 0.0f) {
            const float power = unknown234;
            material->unknown260[4] = 1.0f / powf(unknown230 > 1e-5f ? unknown230 : 1e-5f, power);
            material->unknown260[5] = power;
            record->unknown48 = unknown230 != 0.0f;
        }
    }
    const float least = unknown24c[0];
    if (Object016b91f0 *material = record->particleMaterial)
        material->unknown288[5] = least < 0.0f ? 0.0f : least;
    record->unknown40 = unknown274 != 0;
    record->unknown4c = unknown214;
    record->unknown50 = unknown218;
    if (Object016b91f0 *material = record->particleMaterial) {
        const int kept = unknown1f0;
        material->unknown5b8 = kept;
        record->unknown6c = kept;
    }
    if (Object016b91f0 *material = record->particleMaterial)
        _mm_store_ps(material->unknown540, Vector4(unknown288.x, unknown288.y, 0.0f, 0.0f).v);
    if (Object016b91f0 *material = record->particleMaterial)
        material->roughnessScale = unknown290;
    record->unknown78 = unknown298;
    if (Object016b91f0 *material = record->particleMaterial)
        material->unknown5c0 = unknown29c;
    if (Object016b91f0 *material = record->particleMaterial)
        material->unknown5bc = unknown2a4;
    if (D_5938c40->unknownf38 != 1 && (lightingOp & 0xe))
        unknown104 = D_5835fb0->record45f0.FUN_00b88760(this);
    record->unknown74 = lightingOp;
    /* both read ahead of the two tests (0x95c2ff, 0x95c306) */
    Value00cca970 *held = held2a8.get();
    Object016b91f0 *drawn = record->particleMaterial;
    if (held && drawn)
        FUN_00cca970(drawn, held);
    if (record->particleMaterial && record->particleMaterial->owned5b0) {
        Constants01376390 *constants = record->particleMaterial->owned5b0;
        constants->surface.values.parameters.x = unknown27c;
        constants->surface.values.parameters.y = unknown280;
        constants->setSurface(constants->surface.values);
    }
    return 1;
}
