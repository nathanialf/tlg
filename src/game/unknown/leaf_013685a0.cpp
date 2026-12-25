/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_hits013685a0.h"
#include "tlg_game_object01343880.h"
#include "tlg_game_result013685a0.h"
#include "tlg_math.h"

/* derived names: the three classes a hit's object is told apart by
 * (kinds 1, 3 and 2, tested in that order) */
extern Type00503fb0 *D_5946a58; /* derived name */
extern Type00503fb0 *D_5945e10; /* derived name */
extern Type00503fb0 *D_5948180; /* derived name */

void Result013685a0::setKind()
{
    /* the object read once (rcx from 0x13da942 to 0x13da9cb, r8 from
     * 0x13685f3 to 0x13686f8) */
    Object016b9108 *hit = object;
    if (hit) {
        if (hit->isKindOf(D_5946a58))
            kind = 1;
        else if (hit->isKindOf(D_5945e10))
            kind = 3;
        else if (hit->isKindOf(D_5948180))
            kind = 2;
        if (kind)
            node = static_cast<Object01343880 *>(hit)->node;
    }
}

Result013685a0::Result013685a0(const Hits013685a0 &hits, int index)
{
    clear();
    if (hits.entries.size() == 0)
        return;
    found = 1;
    const Entry013685a0 &entry = hits.entries.at(index);
    const Ray013685a0 &ray = hits.rays.at(entry.ray);
    object = hits.objects.at(entry.object);
    const float distance = entry.unknown0.w;
    point = Float4A(ray.origin.x + ray.direction.x * distance,
                    ray.origin.y + ray.direction.y * distance,
                    ray.origin.z + ray.direction.z * distance, ray.origin.w);
    unknown40 = entry.unknown0;
    unknown50 = entry.unknown10;
    pair60.unknown0 = entry.unknown70;
    pair60.unknown4 = entry.unknown60;
    unknown68 = entry.unknown64;
    setKind();
}
