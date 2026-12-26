/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_foothits.h"

/* A mark for each ray: bit 0 where the ray itself hit an object, bit 1 and the hit's index where the
 * set has one for it. In line in FUN_01035ba0 (0x10377a2 to 0x1037875); the base holds it at no
 * address. INFERRED, that it is a function of another file: the count compared as it stands in the
 * object (0x103781c) and the first turn ahead of the hits' loop (0x1037836 to 0x103784e) are what a
 * loop keeps that was simplified whole in its own unit, ahead of the link. */
FootHits::FootHits(const Member013455b0 *rays, unsigned count, const Hits013685a0 *hits)
    : rays(rays), count(count), hits(hits), marks(new FootMark[count])
{
    /* the ray walked beside the index (0x1037814, 0x1037816) */
    const Member013455b0 *ray = this->rays;
    for (unsigned i = 0; i < this->count; ++i, ++ray) {
        const Record00503860 &result = ray->record20;
        if (0.0f > result.unknown10 || result.unknown10 > 1.0f)
            continue;
        const Object01343880 *object = static_cast<const Object01343880 *>(result.unknown78.get());
        if (object && object->unknown30)
            mark(i).flags |= 1;
    }
    if (this->hits) {
        const unsigned hitCount = this->hits->entries.size();
        for (unsigned i = 0; i < hitCount; ++i) {
            FootMark &found = mark(this->hits->entries.at(i).ray);
            found.flags |= 2;
            found.index = i;
        }
    }
}
