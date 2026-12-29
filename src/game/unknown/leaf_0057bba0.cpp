/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_quaternion.h"
#include "tlg_game_rotation.h"
#include "tlg_game_stretch013304f0.h"
#include "tlg_game_tangenttable.h"
#include "tlg_game_vector.h"
#include "tlg_math.h"

Float4A *FUN_0135b050(const Quaternion *rotation,
                      Float4A *point); /* derived name; leaf_0135b050.cpp */

/* FUN_0057bba0: the line of five points halfway between two others: each of its steps the mean of theirs, both turned
 * about y into the heading halfway between them */
// NONMATCHING: 64 of 283 instructions, 1341 of 1377 bytes. The base walks the three lines by pointers stepped
// each turn (0x57bdb0 to 0x57bdef, 0x57bff5) and counts down (0x57c04c), where this keeps one offset; it copies the
// constant (0, 0, 0, 1) as integers (0x57bce9, 0x57bd12 to 0x57bd2c), here one aligned vector.
void FUN_0057bba0(Float4 *out, const Float4 *from, const Float4 *to) /* derived name */
{
    const Float4 lead = from[1] - from[0];
    Quaternion heading(rotationY(angleOf(lead.x, lead.z)).xyzw);
    Quaternion turn(VECTOR_W);
    Float4 place = (to[0] + from[0]) * 0.5f;
    for (int i = 0; i < 4; ++i) {
        Float4A first(from[i + 1] - from[i]);
        Float4A second(to[i + 1] - to[i]);
        Float4A local(second);
        FUN_0135b050(&heading, &local);
        const Quaternion half = rotationY(angleOf(local.x, local.z) * 0.5f);
        rotateBy(turn.xyzw, half.xyzw);
        rotateBy(heading.xyzw, product(half.xyzw, half.xyzw));
        out[i] = place;
        FUN_0134b990(&turn.xyzw, &first);
        FUN_0135b050(&turn, &second);
        place = place + (first.unaligned() + second.unaligned()) * 0.5f;
    }
    out[4] = place;
}
