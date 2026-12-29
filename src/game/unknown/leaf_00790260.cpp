/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016ac7c8.h"
#include "tlg_game_gameobjectext.h"
#include "tlg_game_object016ad548.h"

extern Name D_5818360; /* derived name: func_00790530.cpp's */

Object01343880 *FUN_0075d110(Object016b85e0 *node, const Name &name, int active); /* derived name */

/* derived names: slot 17 of the vtable at 0x16ad548 (0x16ad5e0): the edge of
 * the body's walker whose support is the link's is walked from the record's
 * point moved by the body's, with the record's rotation turned by the
 * body's; the answers go to the walker's member at +0x1c0. The member's name
 * is the subtype of the component D_5818360 names under the held object's
 * node, when it has one; its ints at +0xb8 and +0xbc say whether a side of
 * the walker's is active and with which flags (as Object016accb0's slot 17
 * does for +0x5c70); an object with a zero at +0x58 resets it */
void Object016ad548::slot17(Pose0077bac0 *pose)
{
    /* both taken from the record before the product is made (0x790286,
     * 0x790297 to 0x7902af). The rotation is copied whole with a float alignment (`vmovups`) out of a
     * member Object016ad7a0 hands on by its address (FUN_00799560): inferred to be read as
     * the four-byte aligned vector, as the readers at 0x4d1be6 and 0x757fd1 do */
    Quaternion rotation;
    rotation.xyzw = pose->rotationd0.xyzw.unaligned();
    const Float4A offset = pose->pointe0;
    Quaternion turn;
    FUN_013439c0(&turn.xyzw, &rotation.xyzw, &unknown68->rotDelta.xyzw);
    /* the point twice in the frame (-0x60 and -0x70, 0x790308 to 0x790329) */
    const Float4A point = offset + Vector0077bac0(unknown68->posDelta);
    const Float4A last = point;
    const Target00777cb0 *held = link100.held8.get();
    const int index = unknown68->walker53c0.route.indexOfEdge(link100.unknown0, link100.held8);
    /* the walker's address is made behind the search, for the call alone (0x790494), the member's in
     * both arms (0x790376, 0x790484) */
    Object01367690 &walker = unknown68->walker53c0;
    Member01367690 &member = walker.member1c0;
    if (index != -1)
        walker.FUN_00759270(&member, index, &walker.route.edges[index], point, turn.xyzw, point,
                            last);
    const GameObjectExt *component =
        static_cast<const GameObjectExt *>(FUN_0075d110(held->node, D_5818360, 1));
    if (component && component->name58.index != 0)
        member.name5c = component->name58;
    /* the body is read again behind the name (0x790414) and behind the store
     * (0x7904d3) */
    int active = 1;
    if (unknown68->walker53c0.sensorFlags & 0x100000) {
        const Object0136b4f0 &sides = unknown68->walker53c0.sides30;
        active = sides.sides[0].active() || sides.sides[1].active();
    }
    member.unknownb8 = active;
    member.unknownbc = FUN_0136b4f0(&unknown68->walker53c0.sides30);
    if (held->unknown58 == 0)
        member.reset();
}
