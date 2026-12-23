/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_command003e4440.h"
#include "tlg_game_object016a7ea8.h"
#include "tlg_libc.h"

/* derived name: a path's point nearest to `point` written to `nearest`, the
 * path's points placed by the origin and turned by the rotation, either of
 * which may be absent (1,641 bytes, not written; no result in rax: an out
 * parameter, not a return by value) */
void FUN_002b5750(Float4Data &nearest, const Array05943280<Float4> *points, const Float4A *origin,
                  const Float4A *rotation, const Float4A &point);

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
void FUN_002b5510(Float4 &nearest, Object016a7f18 *object, const Float4A &point)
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
                             &object->held450.get()->unknown140.xyzw, point);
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

extern Type00503fb0 *D_57cb398; /* derived name: the volume's type */

/* derived names: a script C function: when its first argument is a volume
 * (of the type D_57cb398 points to) whose state bit 1 at +0x288 is set and
 * the node its second argument names (of the type D_5939080 points to) is
 * usable, pushes the distance from the node's point at +0x120 to the
 * nearest point of the volume's paths (FUN_002b5510, called at 0x2b643d)
 * and returns 1, else returns 0; the name is read before the volume is
 * tested (0x2b6336), the name's index before the node's type (0x2b6372) */
int FUN_002b62a0(lua_State *state) /* derived name */
{
    Object016b9108 *object = 0;
    ArgumentReader00c8c290 reader(state);
    FUN_00c8c290(&reader, &object);
    Name name;
    ArgumentReader00c8c290 second(state, 1);
    FUN_00c91140(&second, &name);
    if (object && object->isKindOf(D_57cb398) && name.index) {
        Object016a7f18 *volume = static_cast<Object016a7f18 *>(object);
        Object016b85e0 *node = findNamed<Object016b85e0>(name, D_5939080);
        if (node && (volume->flags288 & 1)) {
            Float4 nearest;
            FUN_002b5510(nearest, volume, node->unknown120);
            const float dx = node->unknown120.x - nearest.x;
            const float dy = node->unknown120.y - nearest.y;
            const float dz = node->unknown120.z - nearest.z;
            pushNumber(state, sqrtf(dx * dx + dy * dy + dz * dz));
            return 1;
        }
    }
    return 0;
}
