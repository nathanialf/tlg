/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_libc.h"
#include "tlg_game_gamecamera.h"
#include "tlg_game_jointpoint.h"
#include "tlg_game_links002e1b30.h"
#include "tlg_game_name.h"
#include "tlg_game_soldiers00481ec0.h"
#include "tlg_game_vector.h"

/* derived names: FUN_00654910 is this file's static initializer. It builds
 * the vector constants of tlg_game_vector.h into the file's own copies
 * (config/header_statics.base.txt), then 2 names from strings, in this order,
 * each registered with Name's destructor (0x1331800). */

extern const char D_15cb5dd[9];
extern const char D_15cb5e6[13];

Name D_58114c0(D_15cb5dd, false);
Name D_58114c4(D_15cb5e6, false);

extern const char D_15ca367[8]; /* "jt_Root" */

/* derived names: the soldiers' share of the camera: the two vectors made
 * this file's VECTOR_W and the five floats from +0x2620 cleared; then, when
 * the range at +0x2160 is on (bit 0), every soldier of the world (the
 * holder at +0x900 of the world) as far from the player's "jt_Root" joint
 * as from the range's near distance to its far one counts with 1 less that
 * fraction, kept to [0, 1]: its share of the range's weight (less the
 * camera's float at +0x31d8, none for a negative weight) added up at
 * +0x2620. With a soldier counted the range's two angles (in degrees) are
 * added at +0x262c and +0x2630 in radians and the sum, the two vectors'
 * first three lanes and +0x2624 and +0x2628 divided by the count (called
 * twice by FUN_00638080) */
void GameCamera::FUN_00654580()
{
    unknown2600 = Float4(reinterpret_cast<const Float4Data &>(VECTOR_W));
    unknown2610 = Float4(reinterpret_cast<const Float4Data &>(VECTOR_W));
    unknown2620 = 0.0f;
    unknown2624 = 0.0f;
    unknown2628 = 0.0f;
    angle262c = 0.0f;
    angle2630 = 0.0f;
    const Float4A root = jointPoint(cameras28, 0, Name(D_15ca367));
    const GameCameraParamNearSoldier *range = nearSoldier;
    if (!(range->flags & 1))
        return;
    const float nearDistance = range->minDist;
    const float farDistance = range->maxDist;
    const float weight = range->addRodDist < 0.0f ? 0.0f : range->addRodDist - unknown31d8;
    Object00481ec0 *holder = D_57c9390->world38->soldiers900;
    int count = 0;
    for (Ref00503fb0<Object00431030> *soldier = holder->soldiers.begin(),
                                     *last = holder->soldiers.end();
         soldier != last; ++soldier) {
        const Float4A &position = soldier->get()->node->unknown120;
        const float dx = position.x - root.x;
        const float dy = position.y - root.y;
        const float dz = position.z - root.z;
        const float distance = sqrtf(dx * dx + dy * dy + dz * dz);
        float t = (distance - nearDistance) / (farDistance - nearDistance);
        t = t < 0.0f ? 0.0f : (t < 1.0f ? t : 1.0f);
        const float share = 1.0f - t;
        if (share > 0.0f) {
            unknown2620 += share * weight;
            ++count;
        }
    }
    if (!count)
        return;
    angle262c += range->addRangePitchDeg * (3.14159265f / 180.0f);
    angle2630 += range->addRangeYawDeg * (3.14159265f / 180.0f);
    if (count > 0) {
        const float scale = 1.0f / count;
        unknown2620 *= scale;
        unknown2600 = Float4(unknown2600.x * scale, unknown2600.y * scale, unknown2600.z * scale,
                             unknown2600.w);
        unknown2624 *= scale;
        unknown2628 *= scale;
        unknown2610 = Float4(unknown2610.x * scale, unknown2610.y * scale, unknown2610.z * scale,
                             unknown2610.w);
    }
}
