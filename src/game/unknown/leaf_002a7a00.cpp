/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_libc.h"

#include "tlg_game_object016a7c90.h"

/* derived name: a new grid asked for, under the array's lock: unless forced
 * (force 1), nothing changes while the position is within 0.1 of the last,
 * the direction within 5 degrees of it and the size and the counts (each
 * made odd) the same; otherwise the position, the direction made of unit
 * length, the size and the counts are kept, the request raised and the
 * result cleared, and the elements made as many as the grid's cells and
 * each reset (the array's clear, 0x134a8c0, called where the number
 * differs) */
// NONMATCHING: 321/329 single and in the mini {this, leaf_002a63d0, leaf_0134aa10, leaf_00c5a000,
// leaf_0139e0d0, leaf_00cb65f0, leaf_013455b0} (1553 B both). Left: (1) the update's three products
// take the direction's lane first (`vmulss xmm0, xmm0, xmm4`), the base the scale first (0x2a7cfb to
// 0x2a7d07: `vmulss xmm0, xmm4, xmm0`); `scale * direction.x` gives the same, and the direction copied
// whole and scaled in place keeps the 16-byte copy; (2) the lock's address is reloaded before the
// `xor eax, eax` of the try-lock in the wait loop and before the release's `xor ecx, ecx; mov eax, 1`,
// the base after them (0x2a7b0f, 0x2a7fd7).
void Object016a7c90::request(const Float4A &position, const Float4A &direction, float size,
                             int countZ, int countX, int force)
{
    elements78.lock.lock();
    bool unchanged = false;
    if (force != 1) {
        const float dx = unknown40.x - position.x;
        const float dy = unknown40.y - position.y;
        const float dz = unknown40.z - position.z;
        if (sqrtf(dx * dx + dy * dy + dz * dz) <= 0.1f) {
            const float x = direction.x, y = direction.y, z = direction.z;
            const float lengthSquared = x * x + y * y + z * z;
            const float scale = lengthSquared - 1e-10f > 0.0f ? 1.0f / sqrtf(lengthSquared) : 0.0f;
            const float cosine =
                x * scale * unknown50.x + y * scale * unknown50.y + z * scale * unknown50.z;
            const float angle =
                acosf(cosine < -1.0f ? -1.0f : (cosine < 1.0f ? cosine : 1.0f)) * 57.29578f;
            unchanged = angle <= 5.0f && size == gridSize && gridCountZ == unsigned(countZ | 1) &&
                        gridCountX == unsigned(countX | 1);
        }
    }
    if (!unchanged) {
        unknown40 = position;
        const float lengthSquared =
            direction.x * direction.x + direction.y * direction.y + direction.z * direction.z;
        const float scale = lengthSquared - 1e-10f > 0.0f ? 1.0f / sqrtf(lengthSquared) : 0.0f;
        unknown50 =
            Float4A(direction.x * scale, direction.y * scale, direction.z * scale, direction.w);
        gridSize = size;
        gridCountZ = countZ | 1;
        gridCountX = countX | 1;
        isRequest = 1;
        isReady = 0;
        const unsigned count = gridCountZ * gridCountX;
        if (count != 0) {
            if (count != elements78.size())
                elements78.setSize(count);
            for (unsigned i = 0; i < count; ++i)
                elements78.at(i).reset();
        }
    }
    elements78.lock.unlock();
}
