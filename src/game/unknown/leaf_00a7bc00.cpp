/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_mover0059d4e0.h"
#include "tlg_game_object016b2430.h"
#include "tlg_libc.h"

/* derived name: FUN_00a7bc00 (called three times by FUN_00a7eaa0): one ray
 * for each of the count's members, its direction the vector at +0x40 turned
 * about the axis at +0x30 by its share of 360 degrees, made unit (zero when
 * too short), from the point at +0x50 to the length at +0x24 along it; each
 * member reset first. Then the two flags at +0xe4 and +0xe8 set; nothing
 * without members. */
// NONMATCHING: single-unit 26/156 (the thread flag of the reference's release is a general-dynamic TLS call single-unit, 30 bytes of the 709 for 679): the count's conversion gets a `mov eax, eax` the base does not have; the length squared is reassociated to (x*x + z*z) + y*y where the base adds (x*x + y*y) + z*z; the member's address is kept in a spilled register where the base indexes r12 + r14 (i * 0xb0) after the release. The angle, the rotation calls, the unit scale before the reset and the stores are the base's.
void Object016b2430::setRays(Member013455b0 *members)
{
    static_assert(__builtin_offsetof(Object016b2430, unknowne4) == 0xe4 &&
                      __builtin_offsetof(Object016b2430, unknowne8) == 0xe8,
                  "Object016b2430::unknowne4");
    if (!members)
        return;
    if (unknown28 != 0) {
        const float step = 360.0f / (float)unknown28;
        for (unsigned i = 0; i < unknown28; ++i) {
            const float angle = (float)i * step;
            Object00206a90 rotation;
            FUN_00206950(&rotation, unknown30.x, unknown30.y, unknown30.z, angle);
            Float4A direction;
            FUN_01343bb0(&direction, unknown40, rotation.rotation);
            const float lengthSquared =
                direction.x * direction.x + direction.y * direction.y + direction.z * direction.z;
            const float unit = lengthSquared + -1e-10f > 0.0f ? 1.0f / sqrtf(lengthSquared) : 0.0f;
            const float x = direction.x * unit;
            const float y = direction.y * unit;
            const float z = direction.z * unit;
            Member013455b0 &member = members[i];
            member.reset();
            member.rotation0 = unknown50;
            member.rotation10.set(x * unknown24 + unknown50.x, y * unknown24 + unknown50.y,
                                  z * unknown24 + unknown50.z, unknown50.w);
        }
    }
    unknowne4 = 1;
    unknowne8 = 1;
}
