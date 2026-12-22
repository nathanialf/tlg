/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016be878.h"

/* derived name: whether a body is valid in a world and in its broad phase (the test of
 * leaf_00eb2f70.cpp) */
static inline bool bodyInWorld(const hknpWorld &world, int bodyId)
{
    return world.isBodyValid(bodyId) && world.bodyManager.bodies[bodyId].broadPhaseId != u32(-1);
}

/* derived name: the same of the body the object holds for a world */
static inline bool bodyInWorld(const hknpWorld &world, const Object00cef230 *body, u32 index)
{
    return body &&
           bodyInWorld(world, static_cast<const Object00eb2af0 *>(body)->bodyIds[index].value);
}

/* derived name: whether an id names a constraint in use (a free slot keeps the invalid id in
 * its first body's) */
static inline bool constraintInUse(const hknpWorld &world, u32 constraintId)
{
    return constraintId != 0x7fffffff && constraintId < u32(world.constraintManager.capacity) &&
           world.constraintManager.constraints[constraintId].bodyIdA != 0x7fffffff;
}

/* derived name: an end's body taken into a constraint's description: whether it is another than
 * the description's, and whether it is in the world; an end without a body leaves all three */
static inline void takeBody(const hknpWorld &world, const RigidBodyExt *end, u32 index,
                            u32 &descriptionBody, hkBool &changed, hkBool32 &valid)
{
    if (!end)
        return;
    const Object00eb2af0 *body = static_cast<const Object00eb2af0 *>(end->body);
    if (!body)
        return;
    const u32 bodyId = body->bodyIds[index].value;
    changed = descriptionBody != bodyId;
    descriptionBody = bodyId;
    valid = bodyInWorld(world, bodyId);
}

/* derived names: the constraint brought up to its component under the
 * record's lock: made again when the component's data or a body is not what
 * it was made from (the comparisons are with a fresh description, whose
 * bodies are the invalid id and whose data is null: any end's body and any
 * data count as a change), without effect (flag 4) unless the component is
 * active and both bodies are in the world; otherwise enabled or disabled by
 * the same. Its user data is this object, and its motors follow its data. */
// NONMATCHING: two instructions of 279 trade places (round 2158C, seven compiles): the base compares
// the description's data with the component's before it tests `changed` (0xeb1e13, 0xeb1e1a), this
// build after. The rest is equal.
void Object016be878::synchronize()
{
    Record00eb2af0 *record = record28;
    ScopedLock00eb1bd0 guard(record->lock);
    const Constraint *constraint = owner();
    hkpConstraintData *data = 0;
    if (const ConstraintData *source = constraint->data.get())
        data = source->peer40->constraintData;
    hknpConstraintCinfo cinfo;
    const RigidBodyExt *endA = constraint->bodyA();
    const RigidBodyExt *endB = constraint->bodyB();
    const u32 index = unknown30;
    hknpWorld &world = record->world[index];
    hkBool32 validA = false;
    hkBool32 validB = false;
    hkBool changed = false;
    takeBody(world, endA, index, cinfo.bodyA, changed, validA);
    takeBody(world, endB, index, cinfo.bodyB, changed, validB);
    const bool create = cinfo.constraintData.pntr != data || changed;
    const bool wanted = constraint->active != 0 && validA && validB;
    cinfo.constraintData = data;
    if (create) {
        disable(world);
        world.FUN_0004d4b0(&constraintId, 1);
        if (!wanted)
            cinfo.flags = 4;
        constraintId.value = world.FUN_0004d0a0(cinfo, false);
    } else if (wanted) {
        enable(world);
    } else {
        disable(world);
    }
    world.constraintManager.constraints[constraintId.value].userData = reinterpret_cast<u64>(this);
    switchMotors(false);
}

/* derived name: refreshes the object's view of its constraint: 0 when the argument's index is
 * below the object's world index; otherwise 1, with each end's body state and word taken while
 * the owner is live (its +0x58 set, its +0x88 clear) and whether the constraint is enabled */
int Object016be878::refresh(const Argument00eb2af0 *argument)
{
    const u32 index = unknown30;
    if (argument->index < index)
        return 0;
    bodyValid[0] = false;
    bodyValid[1] = false;
    bodyUnknown[0] = 0;
    bodyUnknown[1] = 0;
    const hknpWorld &world = record28->world[index];
    const Constraint *object = owner();
    if (object->active != 0 && object->broken == 0) {
        if (const RigidBodyExt *end = object->bodyA()) {
            bodyValid[0] = bodyInWorld(world, end->body, index);
            bodyUnknown[0] = end->unknownac;
        }
        if (const RigidBodyExt *end = object->bodyB()) {
            bodyValid[1] = bodyInWorld(world, end->body, index);
            bodyUnknown[1] = end->unknownac;
        }
    }
    const u32 id = constraintId.value;
    enabled = constraintInUse(world, id) && !(world.constraintManager.constraints[id].flags & 4);
    return 1;
}

/* derived names: the constraint kept enabled in the argument's world while
 * both ends' bodies are in it and one end's word is 1 or 3, disabled otherwise,
 * each change under the record's lock; an enabled one's motors are switched
 * again. 0 when the argument's index is below the object's world index */
int Object016be878::update(const Argument00eb2af0 *argument)
{
    const u32 index = argument->index;
    if (index < unknown30)
        return 0;
    Record00eb2af0 *record = record28;
    hknpWorld &world = record->world[index];
    if (bodyValid[0] && bodyValid[1]) {
        const bool wanted = bodyUnknown[0] == 1 || bodyUnknown[0] == 3 || bodyUnknown[1] == 1 ||
                            bodyUnknown[1] == 3;
        if (enabled) {
            if (!wanted) {
                ScopedLock00eb1bd0 guard(record->lock);
                disable(world);
            }
        } else if (wanted) {
            ScopedLock00eb1bd0 guard(record->lock);
            enable(world);
            switchMotors(true);
        }
    } else if (enabled) {
        ScopedLock00eb1bd0 guard(record->lock);
        disable(world);
    }
    return 1;
}
