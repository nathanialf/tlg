/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <float.h>

#include "tlg_game_query01345900.h"
#include "tlg_libc.h"

/* derived names: the object whose float at +0x2b0 lowers the end of
 * FUN_00758bb0's query (called by FUN_00742080 and FUN_0078cff0) */
struct Self00758bb0 { /* derived name */
    u8 unknown0[0x2b0];
    float unknown2b0; /* +0x2b0 */
};

/* derived names: the owner FUN_00758bb0 takes the query's mask from: with
 * bit 9 of the word at +0xad8 set, the one at +0xafc, else the one at
 * +0xaf8 (FUN_0136abc0's owner, which ors +0xb00 in) */
struct Owner00758bb0 { /* derived name */

    int mask() const /* derived name */
    {
        return (flags & 0x200) == 0 ? unknownaf8 : unknownafc;
    }

    u8 unknown0[0xad8];
    u32 flags; /* +0xad8 */
    u8 unknownadc[0x1c];
    int unknownaf8; /* +0xaf8 */
    int unknownafc; /* +0xafc */
};

/* derived names: what a query hits, seen from here: an int at +0x30 that
 * must be set for the hit to count */
struct Hit00758bb0 : Object016b9108 { /* derived name */
    u8 unknown24[0xc];
    int unknown30; /* +0x30 */
};

/* derived names: the distance from the point to what the world's scene
 * hits on the way from the point to the point lowered by the self's float
 * at +0x2b0 (one query under the scene's reader count), FLT_MAX when the
 * query's fraction is outside 0 to 1 or nothing counted is hit */
float FUN_00758bb0(const Self00758bb0 *self, const Owner00758bb0 *owner,
                   const Float4A *point) /* derived name */
{
    Scene05938c40 *scene = D_5938c40->scene;
    /* the point assigned whole (its z and w one qword, 0x758be8, kept across
     * the query's constructor), then its y lowered */
    Float4A end;
    end = *point;
    end.y -= self->unknown2b0;
    Object01345900 query;
    query.member10.rotation0 = *point;
    query.member10.rotation10 = end;
    query.unknown0 = owner->mask();
    query.unknown4 = 0;
    FUN_01331c10(&scene->readers);
    scene->query(&query);
    __sync_fetch_and_sub(&scene->readers.count, 1);
    const float fraction = query.member10.record20.unknown10;
    if (fraction < 0.0f || fraction > 1.0f)
        return FLT_MAX;
    const Hit00758bb0 *hit =
        static_cast<const Hit00758bb0 *>(query.member10.record20.unknown78.get());
    if (!hit || hit->unknown30 == 0)
        return FLT_MAX;
    const float x = (query.member10.rotation10.x - query.member10.rotation0.x) * fraction;
    const float y = (query.member10.rotation10.y - query.member10.rotation0.y) * fraction;
    const float z = (query.member10.rotation10.z - query.member10.rotation0.z) * fraction;
    return sqrtf(x * x + y * y + z * z);
}
