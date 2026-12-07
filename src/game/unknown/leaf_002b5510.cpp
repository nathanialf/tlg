/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016a7ea8.h"
#include "tlg_libc.h"

/* derived name: a path's point nearest to `point` written to `nearest`, the
 * path's points placed by the origin and turned by the rotation, either of
 * which may be absent (1,641 bytes, not written; no result in rax: an out
 * parameter, not a return by value) */
void FUN_002b5750(Float4Data &nearest, const Array05943280<Float4> *points, const Float4A *origin,
                  const Float4A *rotation, const Float4 &point);

/* derived name: the point of the object's paths nearest to `point`, each
 * path's own nearest point placed by the first referenced node's position
 * and the held node's +0x140, a nearer one replacing the kept one; zero when
 * there is no path or no reference. `nearest` is the first argument and the
 * object the second, and nothing is returned in rax (the caller FUN_002b62a0
 * passes its frame, its object and the node's +0x120). */
// NONMATCHING: 17/136 (588 bytes for 571), the loop and its counter the base's (unsigned i,
// at(int): movsxd in each pass); the base keeps the list in r14 and spills the object, and loads
// found's four fields once after the call (x, y, z floats, w an int) for both arms, where the
// build copies found as one vector in the i == 0 arm.
void FUN_002b5510(Float4 &nearest, Object016a7f18 *object, const Float4 &point)
{
    nearest = Float4(0.0f, 0.0f, 0.0f, 0.0f);
    Paths002b5510 *paths = object->held498.get();
    if (paths) {
        Array05943280<Path002b5510 *> &list =
            paths->first.size() != 0 && paths->first[0]->points.size() != 0 ? paths->first
                                                                            : paths->second;
        if (object->refs4a0.size() != 0) {
            unsigned count = list.size();
            float best = 100.0f;
            for (unsigned i = 0; i < count; ++i) {
                const Object016b85e0 *origin =
                    static_cast<Object016b85e0 *>(object->refs4a0[0].get());
                Float4Data found;
                FUN_002b5750(found, &list.at(i)->points, &origin->position,
                             &object->held450.get()->unknown140, point);
                if (i == 0) {
                    nearest = found;
                    float x = point.x - found.x, y = point.y - found.y, z = point.z - found.z;
                    best = sqrtf(x * x + y * y + z * z);
                } else {
                    float x = point.x - found.x, y = point.y - found.y, z = point.z - found.z;
                    float distance = sqrtf(x * x + y * y + z * z);
                    if (distance < best) {
                        nearest = found;
                        best = distance;
                    }
                }
            }
        }
    }
}
