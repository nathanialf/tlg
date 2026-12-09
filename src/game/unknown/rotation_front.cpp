/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_front0042da30.h"

/* derived names: the direction a rotation turns the z axis to: the third row
 * of the matrix FUN_01343890 builds (leaf_01343890.cpp), each entry divided
 * by the rotation's squared length, as a point (w 1). It has no address of
 * its own: the link inlines it at both of its calls (FUN_0042da30 and
 * FUN_004affb0, the same 40 instructions), and the y entry, which neither
 * caller reads, is gone there. Out of line in its own unit, its result is in
 * memory at the callers' unit stage, which is what their bytes show: the
 * squared length of the flattened direction is z * z + x * x with x's
 * square made first (Reassociate ranks two loads by their order; two values
 * computed in line tie and stay x * x + z * z, round 1674E's last
 * instruction), and the negated x square is made at the third entry
 * (FUN_01343890's own body, with its two other rows, has it right after the
 * square: `vxorps` at 0x13438b7 against 0x42daae), so the body in line is
 * not the whole matrix's (round 1676E: both measured on the link-stage IR
 * through the code generator alone). */
Float4A rotationFront(const Float4A &q) /* derived name */
{
    const float inv = 1.0f / (q.x * q.x + q.y * q.y + q.z * q.z + q.w * q.w);
    return Float4A(2.0f * (q.x * q.z + q.w * q.y) * inv, 2.0f * (q.y * q.z - q.w * q.x) * inv,
                   (q.z * q.z - q.x * q.x - q.y * q.y + q.w * q.w) * inv, 1.0f);
}
