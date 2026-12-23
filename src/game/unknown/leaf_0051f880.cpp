/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016ab1d8.h"

int FUN_0051f880(Object016ab1d8 *path, float *distance, float *radius, int average, int flat,
                 float from, float to, float limit); /* derived name */

/* derived names: walks the path back from the point before its tail, the
 * distance along it taken down by each point's length (from the length
 * ahead less the tail's and +0x278); at each point between `from` and `to`
 * with both neighbours the radius of the curve there (FUN_0051f6a0), or with
 * `average` the mean of three running radii, is checked against `limit`:
 * below it the distance and the radius are written out and 0 is returned
 * at the end, else 1 */
int FUN_0051f880(Object016ab1d8 *path, float *distance, float *radius, int average, int flat,
                 float from, float to, float limit)
{
    int safe = 1;
    PathPoint0051b980 *tail = path->tail288;
    if (!tail)
        return safe;
    PathPoint0051b980 *point = static_cast<PathPoint0051b980 *>(tail->previous8);
    if (!point)
        return safe;
    float along = path->FrontRest - tail->length10 - path->unknown278;
    if (average) {
        float after = 0.0f;
        if (point->previous8 && point->next0) {
            float curve = 3.40282347e+38f;
            FUN_0051f6a0(&curve, point, flat);
            after = curve;
        }
        float here = after;
        float before = after;
        for (; point; point = static_cast<PathPoint0051b980 *>(point->previous8)) {
            along -= point->length10;
            if (along >= from && along <= to) {
                const ListNode0051b980 *previous = point->previous8;
                const ListNode0051b980 *next = point->next0;
                if (previous && next) {
                    if (previous->previous8) {
                        float curve = 3.40282347e+38f;
                        FUN_0051f6a0(&curve, static_cast<const PathPoint0051b980 *>(previous),
                                     flat);
                        after = curve;
                    }
                    const float mean = (before + here + after) * (1.0f / 3.0f);
                    if (limit > mean) {
                        safe = 0;
                        *distance = along;
                        *radius = mean;
                    }
                    before = here;
                    here = after;
                }
            }
        }
    } else {
        for (; point; point = static_cast<PathPoint0051b980 *>(point->previous8)) {
            along -= point->length10;
            if (along >= from && along <= to) {
                const ListNode0051b980 *previous = point->previous8;
                const ListNode0051b980 *next = point->next0;
                if (previous && next) {
                    float curve = 3.40282347e+38f;
                    FUN_0051f6a0(&curve, point, flat);
                    if (limit > curve) {
                        safe = 0;
                        *distance = along;
                        *radius = curve;
                    }
                }
            }
        }
    }
    return safe;
}
