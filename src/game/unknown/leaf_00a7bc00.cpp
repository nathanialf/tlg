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
// NONMATCHING: the member's address is made ahead of the reference's release and kept in a register of its own, spilled over the release; the base indexes the members with i * 0xb0 at the copy (0xa7be20)
void Object016b2430::setRays(Member013455b0 *members)
{
    static_assert(__builtin_offsetof(Object016b2430, unknowne4) == 0xe4 &&
                      __builtin_offsetof(Object016b2430, unknowne8) == 0xe8,
                  "Object016b2430::unknowne4");
    if (!members)
        return;
    const float step = 360.0f / (float)unknown28;
    for (unsigned i = 0; i < unknown28; ++i) {
        const float angle = (float)i * step;
        Object00206a90 rotation;
        FUN_00206950(&rotation, unknown30.x, unknown30.y, unknown30.z, angle);
        Float4A direction;
        FUN_01343bb0(&direction, unknown40, rotation.rotation);
        const float lengthSquared =
            direction.x * direction.x + direction.y * direction.y + direction.z * direction.z;
        const float x = direction.x;
        const float y = direction.y;
        const float z = direction.z;
        const float unit = lengthSquared + -1e-10f > 0.0f ? 1.0f / sqrtf(lengthSquared) : 0.0f;
        const float unitX = x * unit;
        const float unitY = y * unit;
        const float unitZ = z * unit;
        Member013455b0 &member = members[i];
        member.reset();
        member.rotation0 = unknown50;
        member.rotation10.set(unitX * unknown24 + unknown50.x, unitY * unknown24 + unknown50.y,
                              unitZ * unknown24 + unknown50.z, unknown50.w);
    }
    unknowne4 = 1;
    unknowne8 = 1;
}
