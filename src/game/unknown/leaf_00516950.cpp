/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_direction.h"
#include "tlg_game_mesh00912740.h"
#include "tlg_game_object0134a810.h"
#include "tlg_game_object016ab1d8.h"
#include "tlg_game_request00912740.h"
#include "tlg_libc.h"

/* derived names: the path's list made again from `count` points moved by
 * `offset`, a point of the list for each segment (its start, its direction
 * and its length), made as FUN_00516460 makes them in `mode`: the point
 * numbered `current` becomes the current one, BasePos and BaseDir set to
 * its start and direction, and the lengths are added up behind it into
 * BackRest and from it on into FrontRest. With `onNavmesh` each segment's
 * ends are put on the navigation mesh first (searched within 0.01 to each
 * side and 8 in height) and the line between them is asked for: an end not
 * found or a line that hits is a failure. Returns 0 in mode 1, else whether
 * the turn (FUN_00517010) was made and no segment failed. */
int FUN_00516950(Object016ab1d8 *path, const Float4A *points, unsigned count, unsigned current,
                 const Float4A &offset, int onNavmesh, const int &mode) /* derived name */
{
    path->unknown270 = 0;
    path->unknown278 = 0.0f;
    path->FrontRest = 0.0f;
    path->BackRest = 0.0f;
    path->unknown2a0 = 0;
    FUN_005154c0(path);
    FUN_00516460(path, count - 1, mode);
    int passed = 0;
    int failed = 0;
    PathPoint0051b980 *point = path->head280;
    for (unsigned i = 0; i < count - 1;
         ++i, point = static_cast<PathPoint0051b980 *>(point->next0)) {
        Float4A from = points[i] + offset;
        Float4A to = points[i + 1] + offset;
        /* the ends the direction is taken between: read before the line is
         * asked for on the mesh (0x516c95 to 0x516cdb), kept across it */
        Float4A start;
        Float4A end;
        if (onNavmesh && path->Navmesh.get()) {
            {
                static const Float4A D_57db040(0.01f, 8.0f, 0.01f, 1.0f);
                Object0134a810 first(from, D_57db040, 0);
                Object0134a810 second(to, D_57db040, 0);
                FUN_00912740(static_cast<Mesh00912740 *>(path->Navmesh.get()), &first);
                FUN_00912740(static_cast<Mesh00912740 *>(path->Navmesh.get()), &second);
                if (first.unknown44Value())
                    from.unaligned() = first.hit;
                else
                    failed = 1;
                if (second.unknown44Value())
                    to.unaligned() = second.hit;
                else
                    failed = 1;
            }
            Object016c7368 line(from, to);
            start = from;
            end = to;
            FUN_00912740(static_cast<Mesh00912740 *>(path->Navmesh.get()), &line);
            if (line.found)
                failed = 1;
        } else {
            start = from;
            end = to;
            failed = 0;
        }
        float length;
        const Float4 direction = directionBetween(start, end, length);
        point->length10 = length;
        static_cast<Float4A &>(point->point) = from;
        point->direction30 = direction;
        point->step14 = sqrtf(direction.x * direction.x + direction.z * direction.z) * length;
        if (i == current) {
            path->BasePos = from;
            path->BaseDir = direction;
            path->unknown270 = point;
            path->unknown278 = 0.0f;
            passed = 1;
        }
        if (passed)
            path->FrontRest += length;
        else
            path->BackRest += length;
    }
    if (mode == 1)
        return 0;
    const int turned = FUN_00517010(path, 0.0f, 0);
    return !failed && turned;
}
