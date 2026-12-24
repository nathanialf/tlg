/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01368c90.h"
#include "tlg_game_boxquery013398d0.h"
#include "tlg_game_direction.h"
#include "tlg_game_triangle0021e060.h"
#include "tlg_libc.h"
#include "tlg_math.h"

// In one unit with FUN_00220d00: the array it fills is known not to be kept by it, so the loop over the ids holds their
// count and their block (0x21fc04, 0x21fc1d), ends by equality (0x21fe15) and passes the release's null test (0x21fe1b);
// FUN_00fab090, whose array is filled by a function of its own unit, does the same (0xfab23b, 0xfab248).
void Object0021e350::FUN_0021f8b0(Hit0021f8b0 *hit, const Float4A *from, const Float4A *to,
                                  int mask) const
{
    float distance = FLT_MAX;
    int index = -1;
    /* both begin as the origin (0x21f985 to 0x21f9df, 0x21fc2e to 0x21fc88) */
    Float4A point(FLOAT4_POINT_ORIGIN);
    Float4A normal(FLOAT4_POINT_ORIGIN);
    int triangle = -1;
    if (cells) {
        /* the triangles of the cells the way's box touches (0x21f8ee to 0x21fbff) */
        Box013398d0 box;
        box.extend(from->x, from->y, from->z);
        box.extend(to->x, to->y, to->z);
        Array01343a80<u32> ids(heap0); /* with its lock, made free (0x21fbc2) */
        FUN_00220d00(&ids, size, cells, box.low.x - low.x, box.low.y - low.y, box.low.z - low.z,
                     box.high.x - low.x, box.high.y - low.y, box.high.z - low.z);
        for (unsigned i = 0; i < ids.size(); ++i) {
            const int id = ids.at(i);
            const Record00220c10 &found = results.at(id);
            if (!(found.mark.mask & mask))
                continue;
            const int foundIndex = found.mark.index;
            Float4A met;
            if (!FUN_0021e060(&found.corners[0], &found.corners[1], &found.corners[2], &found.plane,
                              from, to, &met, 1))
                continue;
            const Float4A way = met - *from;
            const float length = sqrtf(way.x * way.x + way.y * way.y + way.z * way.z);
            if (length < distance) {
                distance = length;
                index = foundIndex;
                point = met;
                normal = Float4A(found.plane.x, found.plane.y, found.plane.z, 0.0f);
                triangle = id;
            }
        }
    } else {
        for (unsigned i = 0; i < results.size(); ++i) {
            const Record00220c10 &found = results.at(i);
            if (!(found.mark.mask & mask))
                continue;
            const int foundIndex = found.mark.index;
            Float4A met;
            if (!FUN_0021e060(&found.corners[0], &found.corners[1], &found.corners[2], &found.plane,
                              from, to, &met, 1))
                continue;
            const Float4A way = met - *from;
            const float length = sqrtf(way.x * way.x + way.y * way.y + way.z * way.z);
            if (length < distance) {
                distance = length;
                index = foundIndex;
                point = met;
                normal = Float4A(found.plane.x, found.plane.y, found.plane.z, 0.0f);
                triangle = i;
            }
        }
    }
    hit->distance = distance;
    hit->index = index;
    hit->point = point;
    hit->normal = normal;
    hit->triangle = triangle;
}

/* derived names: every id of every cell from the box's lower corner to its
 * upper one, z then y then x, added to `ids` unless it is there already */
void FUN_00220d00(Array05943280<u32> *ids, const u32 size[3], Cell0021f190 **cells, float x0,
                  float y0, float z0, float x1, float y1, float z1)
{
    const unsigned fromX = cellOf(x0, size[0]);
    const unsigned fromY = cellOf(y0, size[1]);
    const unsigned fromZ = cellOf(z0, size[2]);
    const unsigned toX = cellOf(x1, size[0]);
    const unsigned toY = cellOf(y1, size[1]);
    const unsigned toZ = cellOf(z1, size[2]);
    for (unsigned z = fromZ; z <= toZ; ++z) {
        for (unsigned y = fromY; y <= toY; ++y) {
            for (unsigned x = fromX; x <= toX; ++x) {
                Cell0021f190 *cell = cells[(size[1] * z + y) * size[0] + x];
                if (!cell)
                    continue;
                for (unsigned i = 0; i < cell->ids.size(); ++i) {
                    const u32 id = cell->ids.at(i);
                    if (!ids->contains(id))
                        ids->push(id);
                }
            }
        }
    }
}
