/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_lib_unknown.h"

/* derived names: the argument of the slot (leaf_00eb2f70.cpp's): an index at +0xc */
struct Argument00eb1ff0 { /* derived name */
    u8 unknown0[0xc];
    u32 unknownC; /* +0xc */
};

/* derived names: the physics record at +0x28 (leaf_00eb1a20.cpp): its worlds at +0x38 */
struct Record00eb1ff0 { /* derived name */
    u8 unknown0[0x38];
    hknpWorld *worlds; /* +0x38 */
};

/* derived names: the object that holds a body id per world from +0x34 (leaf_00eb2f70.cpp) */
struct Bodies00eb1ff0 { /* derived name */
    u8 unknown0[0x34];
    int bodyIds[1]; /* +0x34 */
};

/* derived names: one end of the constraint: its bodies at +0x48 and a word at +0xac */
struct End00eb1ff0 { /* derived name */
    u8 unknown0[0x48];
    Bodies00eb1ff0 *bodies; /* +0x48 */
    u8 unknown50[0x5c];
    u32 unknownAc; /* +0xac */
};

/* derived names: the owner at +0x20 (leaf_00eadb10.cpp's, whose int at +0x88 that one sets):
 * its two ends at +0x68 */
struct Owner00eb1ff0 { /* derived name */
    u8 unknown0[0x58];
    int unknown58; /* +0x58 */
    u8 unknown5c[0xc];
    End00eb1ff0 *ends[2]; /* +0x68 */
    u8 unknown78[0x10];
    int unknown88; /* +0x88 */
};

/* derived names: the constraint object of leaf_00eb1a20.cpp (its constraint id at +0x34), with
 * what this slot refreshes after it */
struct Object00eb1ff0 { /* derived name */
    u8 unknown0[0x20];
    Owner00eb1ff0 *owner;   /* +0x20 */
    Record00eb1ff0 *record; /* +0x28 */
    u32 worldIndex;         /* +0x30 */
    u32 constraintId;       /* +0x34 */
    bool enabled;           /* +0x38: the constraint exists and is not disabled */
    bool endInWorld[2];     /* +0x39: each end's body is in the world */
    u32 endValue[2];        /* +0x3c: each end's word at +0xac */
};

/* derived name: whether the body the object holds for a world is valid there and in its broad
 * phase (the test of leaf_00eb2f70.cpp) */
static inline bool bodyInWorld(const hknpWorld &world, const Bodies00eb1ff0 *bodies, u32 index)
{
    if (!bodies)
        return false;
    const int bodyId = bodies->bodyIds[index];
    return world.isBodyValid(bodyId) && world.bodyManager.bodies[bodyId].broadPhaseId != u32(-1);
}

/* derived name: whether an id names a constraint in use (a free slot keeps the invalid id in
 * its first body's) */
static inline bool constraintInUse(const hknpWorld &world, u32 constraintId)
{
    return constraintId != 0x7fffffff && constraintId < u32(world.constraintManager.capacity) &&
           world.constraintManager.constraints[constraintId].bodyIdA != 0x7fffffff;
}

/* derived name: refreshes the object's view of its constraint: 0 when the argument's index is
 * below the object's world index; otherwise 1, with each end's body state and word taken while
 * the owner is live (its +0x58 set, its +0x88 clear) and whether the constraint is enabled */
int FUN_00eb1ff0(Object00eb1ff0 *self, const Argument00eb1ff0 *argument) /* derived name */
{
    const u32 index = self->worldIndex;
    if (argument->unknownC < index)
        return 0;
    self->endInWorld[0] = false;
    self->endInWorld[1] = false;
    self->endValue[0] = 0;
    self->endValue[1] = 0;
    const hknpWorld &world = self->record->worlds[index];
    const Owner00eb1ff0 *owner = self->owner;
    if (owner->unknown58 != 0 && owner->unknown88 == 0) {
        if (const End00eb1ff0 *end = owner->ends[0]) {
            self->endInWorld[0] = bodyInWorld(world, end->bodies, index);
            self->endValue[0] = end->unknownAc;
        }
        if (const End00eb1ff0 *end = owner->ends[1]) {
            self->endInWorld[1] = bodyInWorld(world, end->bodies, index);
            self->endValue[1] = end->unknownAc;
        }
    }
    const u32 constraintId = self->constraintId;
    self->enabled = constraintInUse(world, constraintId) &&
                    !(world.constraintManager.constraints[constraintId].flags & 4);
    return 1;
}
