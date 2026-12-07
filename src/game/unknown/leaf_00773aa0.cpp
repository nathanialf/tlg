/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016accb0.h"

/* derived name: the class's own step before slot 17 hands its fields to
 * the body (not written) */
void FUN_0076f970(Object016accb0 *self, Context0079c700 *context);

/* derived names: slot 17 of the vtable at 0x16accb0: when slot 22 allows
 * it, after FUN_0076f970, the body at +0x68 is given the member the int at
 * +0x130 picks in the group the int at +0x10c picks (whether it is the
 * group's first and its last, then the member itself by exchange), the
 * class's fields from +0x134 and its two Names, whether a side of the
 * body's object at +0x5c70 is active (asked only when bit 0x10 of +0x5bf2
 * is set), that object's flags and the float at +0x160 */
void Object016accb0::slot17(Context0079c700 *context)
{
    if (!slot22())
        return;
    FUN_0076f970(this, context);
    Body0077bac0 *body = unknown68;
    const Group00773aa0 *group = body->groups5c18[unknown10c];
    Object016b9108 *member = group->members[unknown130];
    body->first5e58 = unknown130 == 0;
    body->last5e5c = unknown130 == group->count - 1;
    body->unknown5e60 = unknown144;
    body->unknown5e6c = unknown134[1];
    body->unknown5e64 = unknown134[2];
    body->unknown5e68 = unknown134[3];
    body->name5e84 = name148;
    body->name5e88 = name14c;
    body->member5e90.set(member);
    const Object0136b4f0 &object = body->unknown5c70;
    int active = 1;
    if (body->flags5bf2 & 0x10)
        active = object.sides[0].active() || object.sides[1].active();
    body->unknown5ea0 = active;
    body->unknown5ea4 = FUN_0136b4f0(&object);
    body->unknown5ea8 = unknown154[3];
}
