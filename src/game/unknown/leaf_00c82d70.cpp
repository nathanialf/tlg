/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_math.h"
#include "tlg_game_mutex.h"

/* derived names: an Object016b8828 as this unit reads it (for the header
 * pass, tlg_game_object016b8fd0.h): bit 0 of the byte at +0x24 set while it
 * is live, the rows of its rotation at +0x190, a vector at +0x240, a
 * direction at +0x260 and the same turned by the rotation at +0x270 (w 1),
 * bit 6 of the byte at +0x2a0, and two vectors at +0x2b0 and +0x2c0. */
struct Node00c82d70 { /* derived name */
    u8 unknown0[0x24];
    u8 flags; /* +0x24 */
    u8 unknown25[0x16b];
    Float4A rows[3]; /* +0x190 */
    u8 unknown1c0[0x80];
    Float4A unknown240; /* +0x240 */
    u8 unknown250[0x10];
    Float4A direction;      /* +0x260 */
    Float4A worldDirection; /* +0x270 */
    u8 unknown280[0x20];
    u8 flags2a0; /* +0x2a0 */
    u8 unknown2a1[0xf];
    Float4A unknown2b0; /* +0x2b0 */
    Float4A unknown2c0; /* +0x2c0 */
};

/* derived names: Registry0593a938 as this unit reads it (its mutex at
 * +0x28, its two lists at +0x58 and their counts at +0x68) */
struct Registry00c82d70 { /* derived name */
    u8 unknown0[0x28];
    Mutex013847e0 mutex; /* +0x28 */
    u8 unknown40[0x18];
    Node00c82d70 **lists[2]; /* +0x58 */
    unsigned listCounts[2];  /* +0x68 */
};

/* derived names: under the registry's mutex, every live object of both
 * lists has its direction turned by its rotation; one without bit 6 of
 * +0x2a0 also has +0x240 copied to +0x2b0 and +0x2c0 cleared. Called from
 * FUN_00d392f0. */
// NONMATCHING: 92/114 (580 bytes, as the base): only the turned direction's schedule: the base
// multiplies z by the first row's x before y's second and third products and adds (z in xmm8),
// here after them.
void FUN_00c82d70(Registry00c82d70 *registry) /* derived name */
{
    registry->mutex.lock();
    for (unsigned k = 0; k < 2; ++k) {
        Node00c82d70 **nodes = registry->lists[k];
        for (unsigned i = 0; i < registry->listCounts[k]; ++i) {
            Node00c82d70 *node = nodes[i];
            if (!(node->flags & 1))
                continue;
            const float x = node->direction.x;
            const float y = node->direction.y;
            const float z = node->direction.z;
            const float wx = x * node->rows[0].x + y * node->rows[1].x + z * node->rows[2].x;
            const float wy = x * node->rows[0].y + y * node->rows[1].y + z * node->rows[2].y;
            const float wz = x * node->rows[0].z + y * node->rows[1].z + z * node->rows[2].z;
            node->worldDirection.x = wx;
            node->worldDirection.y = wy;
            node->worldDirection.z = wz;
            node->worldDirection.w = 1.0f;
            if (!(node->flags2a0 & 0x40)) {
                node->unknown2b0 = node->unknown240;
                node->unknown2c0 = Float4A(0.0f, 0.0f, 0.0f, 0.0f);
            }
        }
    }
    registry->mutex.unlock();
}
