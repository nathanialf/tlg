/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01368c90.h"
#include "tlg_game_boxquery013398d0.h"
#include "tlg_game_direction.h"
#include "tlg_game_triangle0021e060.h"
#include "tlg_libc.h"
#include "tlg_math.h"

// NONMATCHING: 1,826 bytes of 1,826. The answer's slots stand in another order in the frame (0x21f98f to 0x21f9df), and with
// them the moves where no cell is touched (0x21fe1d to 0x21fe8d).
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
        /* counted once: the loop ends by equality (0x21fe0e), where the one over the results reads
         * their count again each time (0x21fb34) */
        const unsigned count = ids.size();
        for (unsigned i = 0; i < count; ++i) {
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
