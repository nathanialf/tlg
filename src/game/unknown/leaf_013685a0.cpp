/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_object01343880.h"
#include "tlg_game_result013685a0.h"
#include "tlg_math.h"

/* derived names: the three classes a hit's object is told apart by
 * (kinds 1, 3 and 2, tested in that order) */
extern Type00503fb0 *D_5946a58; /* derived name */
extern Type00503fb0 *D_5945e10; /* derived name */
extern Type00503fb0 *D_5948180; /* derived name */

/* derived names: a ray of the hits: its origin and its direction, the hit's
 * point the origin plus the direction scaled by the hit's distance */
struct Ray013685a0 {  /* derived name */
    Float4 origin;    /* +0x0 */
    Float4 direction; /* +0x10 */
};

/* derived names: one hit, 0x80 bytes: two vectors (the first's w the
 * distance along the ray), three ints, the object's and the ray's indices
 * and an int at +0x70 */
struct Entry013685a0 { /* derived name */
    Float4A unknown0;  /* +0x0 */
    Float4A unknown10; /* +0x10 */
    u8 unknown20[0x40];
    int unknown60;   /* +0x60 */
    float unknown64; /* +0x64 */
    int object;      /* +0x68 */
    int ray;         /* +0x6c */
    int unknown70;   /* +0x70 */
    u8 unknown74[0xc];
};

/* derived names: a set of hits: the rays at +0x10, the objects at +0x28 and
 * the hits at +0x58 (arrays of 0x18 bytes) */
struct Hits013685a0 { /* derived name */
    u8 unknown0[0x10];
    Array05943280<Ray013685a0> rays;         /* +0x10 */
    Array05943280<Object016b9108 *> objects; /* +0x28 */
    u8 unknown40[0x18];
    Array05943280<Entry013685a0> entries; /* +0x58 */
};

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
        else
            return;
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
