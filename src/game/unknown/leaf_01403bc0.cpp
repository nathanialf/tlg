/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_aim010c25d0.h"
#include "tlg_game_axis01353470.h"
#include "tlg_game_ease01401530.h"
#include "tlg_game_object016d4d28.h"
#include "tlg_game_rotation.h"
#include "tlg_libc.h"

/* derived names: slot 11 of the vtable at 0x16d5760 (and, the same bytes,
 * of seven more track classes): the current entry's last frame held to a
 * twist. The third frame's rotation taken under the last key's frame
 * `unknownc4` gives the axes the last frame should keep: its x axis the
 * forward one, its y axis the up one. The last frame turned so that its x
 * axis is the forward one, the angle (degrees) between the up axes; past
 * twistStart it is held softly toward twistEnd, and the last frame is set
 * to the twist about x that takes the difference back, its sense from the
 * side the turned up axis lies on. */
// NONMATCHING: 223/228, 1113 bytes = 1113, in the mini {leaf_01401f60, leaf_013439c0,
// func_004cd040, leaf_00fbd3b0, leaf_013d0100, func_00f509e0} (round 2024C; not single-unit: the
// module's knowledge that FUN_01401f60 does not write `forward` keeps its y and z in r12/r13 from
// the axis words, as the base). `current` is the getter's returned object itself, so its lanes
// are copied straight out of the getter's Float4A and its second qword is read after the first
// two stores, as the base (0x1403ca9..0x1403cd1). Left, in order: (1) forward's z made a float
// before its y in the base (`vmovd xmm12, r13d` then `vmovd xmm14, r12d`, 0x1403dac): the link's
// GVN materialises the forwarded lanes at the entry's end in the order it forwards them; here, in
// iteration 0, forward.x's store is past MemoryDependenceAnalysis's block scan limit (100) and y
// and z are forwarded in that order (r2024/t/n1.gvn.txt: the stores at 99, 96 and 93 instructions
// from the entry's end, r2024/t/s11_pregvn.ll). z first with x still from memory asks for y
// beyond the scan in iteration 0 and within it in iteration 1: an entry longer after the stores,
// shortened by GVN's own first iteration. Reading z first gives the registers but moves the sum's
// tree (round 2022C probe p3, 220/228). Read again in round 2156F: a copy's loads are forwarded
// twice, once by the unit's own pipeline and once at the link, so z alone could come from the
// first; but the unit forwards none of them while FUN_01401f60 is opaque to it, and both y and z
// with its body and FUN_013d0100's in the unit (the stores at 100, 97 and 94). (2) one operand
// order of the Hermite's sum (0x1403edf `vaddss xmm2, xmm5, xmm2`, the m1 term first): the ease
// header's weight since writes that order (the link's IR; not compiled). The Hermite inside the soft limit gives the
// base's phi order (r2020/m2r.py: PromoteMem2Reg's order, checked on the rowed FUN_00f6ed30);
// written as a separate inline it does not.
void Object016d5760::slot11()
{
    const Float4A relative = product(entries.at(unknowne8).frames[2].unknown10.xyzw,
                                     sets28.at(4).frames.at(unknownc4).unknown10.xyzw);
    Float4 forward;
    setAxis(forward, axisX(relative));
    const AxisValue01353470 up = axisY(relative);
    Float4A turn;
    const AxisValue01353470 current = axisX(entries.at(unknowne8).frames[3].unknown10.xyzw);
    FUN_01401f60(&turn, &current, forward);
    turn = product(turn, entries.at(unknowne8).frames[3].unknown10.xyzw);
    const AxisValue01353470 turnedUp = axisY(turn);
    const float cosine = up.x * turnedUp.x + up.y * turnedUp.y + up.z * turnedUp.z;
    const float angle = acosf(cosine < -1.0f ? -1.0f : cosine > 1.0f ? 1.0f : cosine) * 57.29578f;
    if (angle > twistStart) {
        const float back = softLimit01403bc0(angle, twistStart, twistEnd) - angle;
        const float x = up.y * turnedUp.z - up.z * turnedUp.y;
        const float y = up.z * turnedUp.x - up.x * turnedUp.z;
        const float z = up.x * turnedUp.y - up.y * turnedUp.x;
        const float side = x * forward.x + y * forward.y + z * forward.z;
        const float radians = (side < 0.0f ? -back : back) * 0.017453292f;
        FUN_00fbd3b0(&entries.at(unknowne8).frames[3].unknown10.xyzw, sinf(radians), cosf(radians),
                     0);
    }
}
