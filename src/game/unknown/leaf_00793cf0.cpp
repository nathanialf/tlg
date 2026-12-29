/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016ac7c8.h"
#include "tlg_game_object016ad610.h"

/* derived names: slot 17 of the vtable at 0x16ad610: the edge of the body's
 * path at +0x46d0 whose support is the first link's is handed to
 * FUN_007540e0 with the link's value at +0x120, the pose's rotation turned by
 * the body's, the pose's point moved by the body's (the body read again) and
 * the two flags of the pose's held object. The part's target then takes
 * whether a side of the first two is active, their flags and whether one of
 * the second two is; it is reset when the link's object has a zero at +0x58 */
void Object016ad610::slot17(Pose0077bac0 *pose)
{
    CustomProxyExt *body = unknown68;
    Object007540e0 &edges = body->edges4630;
    const int index = indexOfPoint(edges.path, link100.unknown0, link100.held8.get());
    /* its address is made behind the search, in both ways out of it (0x793d76, 0x793e1a) */
    Target007540e0 &target = edges.target;
    if (index != -1) {
        const PathPoint00b0bbf0 &edge = edges.path.at(index);
        Quaternion turn;
        FUN_013439c0(&turn.xyzw, &pose->rotationd0.xyzw, &body->rotDelta.xyzw);
        const Float4A point = pose->pointe0 + Vector0077bac0(unknown68->posDelta);
        const Held00773d80 *held = pose->unknown58;
        const int flags = held ? held->unknown90 : 0;
        const int otherFlags = held ? held->unknown94 : 0;
        edges.FUN_007540e0(&target, index, &edge, link100.unknown20, turn.xyzw, point,
                           link100.unknown20, flags, otherFlags);
    }
    /* the body is read again behind the call (0x793eef); its flag is read (0x793d88) before the
     * sides' address is made (0x793d8f) */
    const bool sidesAsked = (unknown68->edges4630.sensorFlags & 0x100000) != 0;
    const Object0136b4f0 &sides = edges.sidesd0;
    int active = 1;
    if (sidesAsked)
        active = sides.sides[0].active() || sides.sides[1].active();
    target.active = active;
    target.sideFlags = FUN_0136b4f0(&sides);
    target.otherActive = edges.sides260.sides[0].active() || edges.sides260.sides[1].active();
    if (link100.held8.get() && link100.held8.get()->unknown58 == 0)
        target.reset();
}
