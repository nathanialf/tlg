/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016ac7c8.h"
#include "tlg_game_object016accb0.h"

/* derived name: the class's own step before slot 17 hands its fields to
 * the body (not written) */
void FUN_0076f970(Object016accb0 *self, Pose0077bac0 *pose);

/* derived names: slot 17 of the vtable at 0x16accb0: when slot 22 allows
 * it, after FUN_0076f970, the body at +0x68 is given the member the int at
 * +0x130 picks in the group the int at +0x10c picks (whether it is the
 * group's first and its last, then the member itself by exchange), the
 * class's fields from +0x134 and its two Names, whether a side of the
 * body's object at +0x5c70 is active (asked only when bit 0x10 of +0x5bf2
 * is set), that object's flags and the float at +0x160 */
void Object016accb0::slot17(Pose0077bac0 *pose)
{
    if (!slot22())
        return;
    FUN_0076f970(this, pose);
    CustomProxyExt *body = unknown68;
    const Group00773aa0 *group = body->chainSensor.pointers.at(unknown10c);
    Object016b9108 *member = group->members[unknown130];
    body->chainSensor.record220.unknown40[2] = unknown130 == 0;
    body->chainSensor.record220.unknown40[3] = unknown130 == group->count - 1;
    body->chainSensor.record220.unknown50 = unknown144;
    body->chainSensor.record220.unknown5c = unknown134[1];
    body->chainSensor.record220.distance54 = unknown134[2];
    body->chainSensor.record220.distance58 = unknown134[3];
    body->chainSensor.record220.name74 = name148;
    body->chainSensor.record220.name78 = name14c;
    body->chainSensor.record220.held80.set(member);
    const Object0136b4f0 &object = body->chainSensor.object80;
    int active = 1;
    if (body->chainSensor.unknown0 & 0x100000)
        active = object.sides[0].active() || object.sides[1].active();
    body->chainSensor.record220.unknown90 = active;
    body->chainSensor.record220.unknown94 = FUN_0136b4f0(&object);
    body->chainSensor.record220.distance98 = unknown154[3];
}
