/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_mover0059d4e0.h"
#include "tlg_game_object016acb20.h"
#include "tlg_game_pointrotation.h"
#include "tlg_game_record0136a480.h"
#include "tlg_game_rotationaxis.h"
#include "tlg_game_rotationproduct.h"

/* derived name: slot 19 (the word at 0x16acbc8 of the vtable at 0x16acb20): when slot 22 says so,
 * the step of the character is asked of what it is on. The step is the pose's point at +0x90, moved
 * by the body's at +0x13d0 while its int at +0x1330 is set, times the body's scale (0x76769a to
 * 0x767710). With a body stood on, a request to it of the fall's step at the place stood on
 * (0x767718 to 0x76778c); then one to the state held at +0x3c8 (0x7678c7 to 0x76795d): the
 * character's rotation, turned with the step from its own up to the up at +0x430 where the body's
 * flag says so (0x7677e6 to 0x7678bf), at the point of the second hit, or of the first without it.
 * The step is added up in the body at +0x2390.
 * NONMATCHING: 166 instructions for 164, 913 bytes for 899, 162 of them in the base's order (round
 * 2802F, in a mini). Left: the up at +0x430 is read y last (0x767893), the registers of the up made of
 * the rotation (0x767803 to 0x76788f), and the loads of two constants (0x7677c7, 0x7678b7, 0x7678ed). */
void Object016acb20::slot19(Pose0077bac0 *pose)
{
    if (!slot22())
        return;
    Vector0077bac0 moved(0.0f, 0.0f, 0.0f);
    if (unknown68->unknown1330)
        moved = Vector0077bac0(unknown68->unknown13d0);
    /* the scale is read behind the sum (0x7676d3; it stands first in the products, 0x7676f4 to
     * 0x7676fc) */
    const Float4A reached = pose->point90 + moved; /* derived name */
    const Float4A step = unknown68->unknownd0 * reached;
    unknown24.requested = 0;
    if (pose->ground) {
        const Float4A fall = unknown68->unknownd0 * pose->fallStep;
        Record0136a480 request = {0,
                                  Float4A(0.0f, 0.0f, 0.0f, 1.0f),
                                  Float4A(0.0f, 0.0f, 0.0f, 1.0f),
                                  Float4A(0.0f, 0.0f, 0.0f, 1.0f),
                                  0,
                                  0};
        request.unknown0 = pose->ground;
        request.unknown20 = pose->standing;
        request.unknown30 = fall;
        request.unknown40 = 1;
        request.unknown44 = 0;
        unknown70->arrayb0.add(request);
        unknown24.requested = 1;
    }
    const Float4A &standing = pose->rotationd0.xyzw;
    Float4A offset = step;
    Float4A rotation(0.0f, 0.0f, 0.0f, 1.0f);
    if (unknown68->flagsae4 & 8) {
        rotation = Object0020d4b0(upOf(standing), unknown430).rotation.xyzw;
        offset = turnedPoint(offset, rotation);
    }
    const Result013685a0 *hits = unknown100.records130;
    /* the first values of a request (0x7678c7 to 0x7678e8; FUN_0079f570 stores the same ones whole,
     * 0x79f8a7 to 0x79f8b9) */
    Record0136a480 request = {0,
                              Float4A(0.0f, 0.0f, 0.0f, 1.0f),
                              Float4A(0.0f, 0.0f, 0.0f, 1.0f),
                              Float4A(0.0f, 0.0f, 0.0f, 1.0f),
                              0,
                              0};
    request.unknown0 = unknown3c8.get();
    Float4A turned;
    FUN_013439c0(&turned, &rotation, &standing);
    request.unknown10 = turned;
    request.unknown20 = (hits[1].found ? hits[1] : hits[0]).point;
    request.unknown30 = offset;
    request.unknown40 = 0;
    request.unknown44 = 2;
    unknown70->arrayb0.add(request);
    unknown24.requested = 1;
    unknown68->unknown2390 = unknown68->unknown2390 + Vector0077bac0(step);
}
