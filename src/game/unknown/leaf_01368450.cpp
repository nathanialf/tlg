/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object0135e680.h"
#include "tlg_game_vector.h"
#include "tlg_libc.h"
#include "tlg_math.h"

/* derived name: the point the shape stands at where the segment was stopped: the segment's own at
 * its result's fraction, or the path's at the picked entry's while the entries are in use
 * (+0x1c4), moved on along the way by the sphere's radius (the direction normalised, 0 when the way
 * is too short); w the start's. Handed back by value (FUN_007204d0 copies each of its four answers
 * out of a slot of its own: 0x722067, 0x72237f, 0x7226ea); that no `mov rax, rdi` stands here is
 * the link's doing (INFERRED), which drops it from a function local to the module. */
// NONMATCHING: 327 bytes against 333, 5/69 (round 2000S, 5 compiles, as a function that writes
// through a pointer): the loads and the subtractions in each arm are the base's; left: the start's
// w. The base loads it in each arm (`mov eax, [rsi+0xbc]` at 0x13684ae, `[rsi+0x2c]` at 0x13684e5)
// where InstCombine's FoldPHIArgLoadIntoPHI here makes one load from a phi of the two addresses
// (`lea rax` in each arm), after which BranchFolder merges the two arms' identical products (the
// base keeps the three `vmulss` by the fraction in each arm, its tail merged from 0x1368501). The
// fold is refused only when the load has a second use or a store follows it in its block
// (InstCombinePHI.cpp:247-282, 318-326): the lead is what else read or wrote there.
template <> Float4A Object016cb318::FUN_01368450() const
{
    Float4 start;
    Float4 direction;
    Float4 along; /* derived name */
    if (unknown1c4) {
        const Object0135f390 &path = statea0.path10;
        const float fraction = path.entries30.at(pick1d4.index).fraction;
        direction = Float4(path.unknown10.x - path.unknown0.x, path.unknown10.y - path.unknown0.y,
                           path.unknown10.z - path.unknown0.z, 0.0f);
        start = path.unknown0;
        along =
            Float4(direction.x * fraction, direction.y * fraction, direction.z * fraction, 0.0f);
    } else {
        const Part0134af20 &part = state10.part();
        const float fraction = part.result30.fraction;
        direction =
            Float4(part.rotation10.x - part.rotation0.x, part.rotation10.y - part.rotation0.y,
                   part.rotation10.z - part.rotation0.z, 0.0f);
        start = part.rotation0;
        along =
            Float4(direction.x * fraction, direction.y * fraction, direction.z * fraction, 0.0f);
    }
    const float dx = direction.x;
    const float dy = direction.y;
    const float dz = direction.z;
    const float lengthSquared = dx * dx + dy * dy + dz * dz;
    float scale = 0.0f;
    if (lengthSquared - VECTOR_EPSILON_SQ_VALUE > 0.0f)
        scale = 1.0f / sqrtf(lengthSquared);
    const float distance = radius();
    return Float4A(start.x + along.x + distance * (dx * scale),
                   start.y + along.y + distance * (dy * scale),
                   start.z + along.z + distance * (dz * scale), start.w);
}
