/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016ab1d8.h"

/* derived name: the path cut to its lengths: walking ahead from the current
 * point (by +0x0), the points past twice +0x338 and +0x330 taken out and
 * deleted, the length walked kept at +0x348; then behind it (by +0x8) to
 * twice +0x338 and +0x334, kept at +0x34c */
void FUN_0051b380(Object016ab1d8 *path)
{
    if (!path->unknown270)
        return;
    float ahead = 0.0f;
    const float aheadLimit = 2.0f * path->Interval + path->FrontLen;
    for (PathPoint0051b980 *point = path->unknown270; point;
         point = static_cast<PathPoint0051b980 *>(point->next0)) {
        if (ahead > aheadLimit) {
            while (point) {
                PathPoint0051b980 *next = static_cast<PathPoint0051b980 *>(point->next0);
                path->removePoint(point);
                delete point;
                point = next;
            }
            break;
        }
        ahead += point->length10;
    }
    path->FrontRest = ahead;
    float behind = 0.0f;
    const float behindLimit = 2.0f * path->Interval + path->BackLen;
    for (PathPoint0051b980 *point = static_cast<PathPoint0051b980 *>(path->unknown270->previous8);
         point; point = static_cast<PathPoint0051b980 *>(point->previous8)) {
        if (behind > behindLimit) {
            while (point) {
                PathPoint0051b980 *previous = static_cast<PathPoint0051b980 *>(point->previous8);
                path->removePoint(point);
                delete point;
                point = previous;
            }
            break;
        }
        behind += point->length10;
    }
    path->BackRest = behind;
}
