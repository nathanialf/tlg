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
// NONMATCHING: 13/142, 581 bytes for 577 (86 of 137 aligned; 564 before the links were the node's): the tests, the calls and the mean are
// the base's; left: a neighbour test that finds no point before this one leaves the walk at once here
// (threaded to the return, `je` to the end) where the base goes on to the walk's own reload of +0x8 and test,
// so the base's blocks and registers differ from the first loop on (both values of the range kept in stack
// slots, the three radii in xmm6/xmm5/xmm3); a do-while walk is larger (592)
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
    float curve;
    if (average) {
        float before = 0.0f;
        if (point->previous8 && point->next0) {
            curve = 3.40282347e+38f;
            FUN_0051f6a0(&curve, point, flat);
            before = curve;
        }
        float here = before;
        float after = before;
        for (; point; point = static_cast<PathPoint0051b980 *>(point->previous8)) {
            along -= point->length10;
            if (along >= from && along <= to && point->previous8 && point->next0) {
                if (point->previous8->previous8) {
                    curve = 3.40282347e+38f;
                    FUN_0051f6a0(&curve, static_cast<PathPoint0051b980 *>(point->previous8), flat);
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
    } else {
        for (; point; point = static_cast<PathPoint0051b980 *>(point->previous8)) {
            along -= point->length10;
            if (along >= from && along <= to && point->previous8 && point->next0) {
                curve = 3.40282347e+38f;
                FUN_0051f6a0(&curve, point, flat);
                if (limit > curve) {
                    safe = 0;
                    *distance = along;
                    *radius = curve;
                }
            }
        }
    }
    return safe;
}
