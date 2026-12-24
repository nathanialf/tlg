/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_constraint.h"
#include "tlg_game_curve00517a50.h"
#include "tlg_game_log.h"
#include "tlg_game_object016c7020.h"
#include "tlg_game_object016d1dc0.h"
#include "tlg_game_physicsshapemesh.h"
#include "tlg_game_rigidbodyext.h"
#include "tlg_game_vector.h"
#include "tlg_game_words00c90d90.h"
#include "tlg_libc.h"

/* derived names: FUN_00ce2e60 is this file's static initializer. It builds
 * the vector constants of tlg_game_vector.h into the file's own copies
 * (config/header_statics.base.txt), then three Object016c7020
 * (tlg_game_object016c7020.h), each registered with its complete destructor
 * (0x1331ee0), then an Object016d1dc0, its vtable alone, never registered
 * (its destructor is empty; cookbook 1195; the constructor is written, so
 * the vtable is stored at run time; tlg_game_object016d1dc0.h). The three's
 * readers are not traced. */

Object016c7020 D_59460d0;
Object016c7020 D_59461f0;
Object016c7020 D_5946310;
Object016d1dc0 D_5946430;

extern Type00503fb0 *D_5939080; /* derived name: the node's type */
extern Type00503fb0 *D_5945c00; /* derived name: CharacterProxyExt's type */
extern Type00503fb0 *D_5945c18; /* derived name: Constraint's type */
extern Type00503fb0 *D_5945c58; /* derived name: the ball and socket's type */
extern Type00503fb0 *D_5945d10; /* derived name: ConstraintFixed's type */
extern Type00503fb0 *D_5945de0; /* derived name: ConstraintRagdoll's type */
extern Type00503fb0 *D_5945de8; /* derived name: the stiff spring's type */
extern Type00503fb0 *D_5945fa0; /* derived name: OverlapSensorExt's type */
extern Type00503fb0 *D_5946600; /* derived name: VolumeExt's type */
extern Type00503fb0 *D_5946a58; /* derived name: RigidBodyExt's type */
extern Type00503fb0 *D_5946cb0; /* derived name: PhysicsShapeBox's type */
extern Type00503fb0 *D_5946cc8; /* derived name: PhysicsShapeCapsule's type */
extern Type00503fb0 *D_5946ce0; /* derived name: PhysicsShapeCompound's type */
extern Type00503fb0 *D_5946d10; /* derived name: PhysicsShapeCylinder's type */
extern Type00503fb0 *D_5946d30; /* derived name: PhysicsShapeMesh's type */
extern Type00503fb0 *D_5946d70; /* derived name: PhysicsShapeSphere's type */
extern Type00503fb0 *D_5948f08; /* derived name: a shape component's type */
extern Type00503fb0 *D_5a8d750; /* derived name: CharacterBodyExt's type */
extern Type00503fb0 *D_5a8d768; /* derived name: ConstraintHinge's type */
extern Type00503fb0 *D_5a8d780; /* derived name: ConstraintLimitedHinge's type */
extern Type00503fb0 *D_5a8d798; /* derived name: ConstraintPrismatic's type */

/* derived name: the entity of a name, null when the name's object may not
 * be used here or is no entity; the name is still held while the object's
 * type is walked (0x13b10ff to 0x13b1133, in front of its release at
 * 0x13b1224) */
static inline Object016b85e0 *entityNamed(const Name &name)
{
    Object016b9108 *object = usableNamed(name);
    return static_cast<Object016b85e0 *>(object && object->isKindOf(D_5939080) ? object : 0);
}

/* derived names: half the size of an entity's local bounds and their
 * centre. The lower corner is the difference's and the sum's second
 * operand, a copy, read ahead of the upper one (0x13b1284 to 0x13b12b6).
 * Inferred from the order in which FUN_013b0f00 chooses between these lanes
 * and the cube's (half.x, the centre's w, z, y, x, the rest of the half
 * size: 0x13b1327 to 0x13b1397): the compiler gives that order when the
 * half size is made first and no temporary of the sum is left in the
 * caller, so the two are functions of their own; no other place of the base
 * holds them. */
static inline Float4A localHalfSize(const Object016b85e0 &entity)
{
    return (entity.localMax - entity.localMin) * 0.5f;
}

static inline Float4A localCentre(const Object016b85e0 &entity)
{
    return (entity.localMax + entity.localMin) * 0.5f;
}

/* derived name: the length of a vector's first three lanes. A function of
 * its own: the sphere's sum adds y's square to x's though x is read and
 * squared first (0x13b18b7 to 0x13b18cc), the order the compiler gives this
 * body from its loads before it is taken in line; the same bytes come from
 * the same function in FUN_0101e120 (0x101e1c7) and its four copies. The
 * cylinder's and the capsule's two squares stay in the order written. */
static inline float lengthOf(const Float4A &v)
{
    return sqrtf(v.x * v.x + v.y * v.y + v.z * v.z);
}

/* the command "physics create <entity> <type> <shape> <options>" (the
 * messages are the executable's): a constraint made on the entity, or a
 * shape measured from the options or else from the entity's local bounds
 * and a volume that takes it, put in the place of the volume the entity has
 * unless it is a trigger. Always 1. */
// NONMATCHING: FUN_013b0f00 (round 2362S, a mini of 108 units): the base's 5949 bytes and 1237 instructions, 1222 of
// 1248 equal, every jump to the base's place. Left: one order of the allocator (half.x and the centre's w in each
// other's register, 0x13b12f2 to 0x13b1333, and half.y and half.z after it, 0x13b1360 on: the base takes the w before
// half.x) and one instruction moved each at 0x13b2267 and 0x13b23de.
int Object016d1dc0::run(const char *command)
{
    Words00c90d90 words(command);
    if (words.count == 1) {
        FUN_00c831d0(this, "physics <command> <parameters>\n");
        FUN_00c831d0(this, "\tsupported commands are:\n");
        FUN_00c831d0(this, "\t- create : create physics for the entity and it's children\n");
        FUN_00c831d0(this, "\t- debug : toggle debugger\n");
        return 1;
    }
    if (strcmp("create", words[1]) != 0) {
        FUN_00c831d0(this, "ERROR: unknown or unimplemented physics command\n");
        return 1;
    }
    if (words.count >= 4) {
        const char *name = words[2];
        Object016b85e0 *entity = entityNamed(Name(Name::intern(name)));
        if (!entity) {
            FUN_00c831d0(this, "ERROR: entity %s is not found\n", name);
            return 1;
        }
        const char *type = words[3];
        const char *shape = words[4];
        if (strcmp(type, "constraint") == 0) {
            if (!shape) {
                FUN_00c831d0(this, "ERROR: contraint type not selected\n");
                return 1;
            }
            ConstraintData *data = 0;
            if (strcmp("fixed", shape) == 0)
                data = static_cast<ConstraintData *>(FUN_00cbc5a0(D_5945a38, D_5945d10, Name(), 0));
            else if (strcmp("ball_socket", shape) == 0)
                data = static_cast<ConstraintData *>(FUN_00cbc5a0(D_5945a38, D_5945c58, Name(), 0));
            else if (strcmp("stiff_spring", shape) == 0)
                data = static_cast<ConstraintData *>(FUN_00cbc5a0(D_5945a38, D_5945de8, Name(), 0));
            else if (strcmp("limited_hinge", shape) == 0)
                data = static_cast<ConstraintData *>(FUN_00cbc5a0(D_5945a38, D_5a8d780, Name(), 0));
            else if (strcmp("hinge", shape) == 0)
                data = static_cast<ConstraintData *>(FUN_00cbc5a0(D_5945a38, D_5a8d768, Name(), 0));
            else if (strcmp("prismatic", shape) == 0)
                data = static_cast<ConstraintData *>(FUN_00cbc5a0(D_5945a38, D_5a8d798, Name(), 0));
            else if (strcmp("ragdoll", shape) == 0)
                data = static_cast<ConstraintData *>(FUN_00cbc5a0(D_5945a38, D_5945de0, Name(), 0));

            if (data) {
                Constraint *constraint =
                    static_cast<Constraint *>(FUN_00cbc5a0(D_5945a38, D_5945c18, Name(), 0));
                constraint->setData(data);
                WorldWriteLock05938c40 lock;
                entity->addChild(constraint);
            }
            return 1;
        }
        if (!shape) {
            FUN_00c831d0(this, "ERROR: physics object type not selected\n");
            return 1;
        }
        /* a cube of 1 around the origin for bounds with no thickness */
        Float4A halfSize = localHalfSize(*entity);
        Float4A centre = localCentre(*entity);
        if (halfSize.x < 0.00001f || halfSize.y < 0.00001f || halfSize.z < 0.00001f) {
            halfSize.set(0.5f, 0.5f, 0.5f, 0.5f);
            centre.set(0.0f, 0.0f, 0.0f, 0.0f);
        }
        AtomicRef0045c470<PhysicsShape> physicsShape;
        if (strcmp("sphere", shape) == 0) {
            float radius;
            if (words.count >= 6)
                radius = atof(words[5]);
            else
                radius = lengthOf(halfSize);
            PhysicsShapeSphere *sphere =
                static_cast<PhysicsShapeSphere *>(FUN_00cbc5a0(D_5945a38, D_5946d70, Name(), 0));
            sphere->setRadius(radius);
            physicsShape.set(sphere);
        } else if (strcmp("box", shape) == 0) {
            if (words.count >= 8) {
                halfSize.x = atof(words[5]);
                halfSize.y = atof(words[6]);
                halfSize.z = atof(words[7]);
            }
            PhysicsShapeBox *box =
                static_cast<PhysicsShapeBox *>(FUN_00cbc5a0(D_5945a38, D_5946cb0, Name(), 0));
            box->setHalfSize(halfSize);
            box->setTranslation(centre);
            physicsShape.set(box);
        } else if (strcmp("cylinder", shape) == 0) {
            float halfHeight, radius;
            if (words.count >= 7) {
                halfHeight = atof(words[5]);
                radius = atof(words[6]);
            } else {
                halfHeight = halfSize.y;
                radius = sqrtf(halfSize.x * halfSize.x + halfSize.z * halfSize.z);
            }
            PhysicsShapeCylinder *cylinder =
                static_cast<PhysicsShapeCylinder *>(FUN_00cbc5a0(D_5945a38, D_5946d10, Name(), 0));
            cylinder->setHalfHeight(halfHeight);
            cylinder->setRadius(radius);
            physicsShape.set(cylinder);
        } else if (strcmp("capsule", shape) == 0) {
            float halfHeight, radius;
            if (words.count >= 7) {
                halfHeight = atof(words[5]);
                radius = atof(words[6]);
            } else {
                halfHeight = halfSize.y;
                radius = sqrtf(halfSize.x * halfSize.x + halfSize.z * halfSize.z);
            }
            PhysicsShapeCapsule *capsule =
                static_cast<PhysicsShapeCapsule *>(FUN_00cbc5a0(D_5945a38, D_5946cc8, Name(), 0));
            capsule->setHalfHeight(halfHeight);
            capsule->setRadius(radius);
            physicsShape.set(capsule);
        } else if (strcmp("mesh", shape) == 0) {
            if (!entity->component(D_5948f08)) {
                Renderable008f3650 *renderable =
                    static_cast<Renderable008f3650 *>(entity->component(D_5948180));
                if (renderable && renderable->unknown34 == 0) {
                    PhysicsShapeMesh *mesh = static_cast<PhysicsShapeMesh *>(
                        FUN_00cbc5a0(D_5945a38, D_5946d30, Name(), 0));
                    mesh->RenderExt.set(renderable);
                    physicsShape.set(mesh);
                }
            }
        } else if (strcmp("compound", shape) == 0) {
            physicsShape.set(
                static_cast<PhysicsShapeCompound *>(FUN_00cbc5a0(D_5945a38, D_5946ce0, Name(), 0)));
        }
        if (physicsShape.get()) {
            /* the maker's result goes to `volume` in every arm, ahead of what is
             * set on it: behind a rigid body's setter the base tests neither
             * it nor `replaces` again (0x13b22a4, 0x13b22ba to 0x13b2408) */
            VolumeExt *volume = 0;
            int replaces = 1; /* derived name */
            if (strcmp("static", type) == 0) {
                volume = static_cast<RigidBodyExt *>(FUN_00cbc5a0(D_5945a38, D_5946a58, Name(), 0));
                static_cast<RigidBodyExt *>(volume)->setUnknownac(0);
            } else if (strcmp("dynamic", type) == 0) {
                volume = static_cast<RigidBodyExt *>(FUN_00cbc5a0(D_5945a38, D_5946a58, Name(), 0));
                static_cast<RigidBodyExt *>(volume)->setUnknownac(1);
            } else if (strcmp("kinematic", type) == 0) {
                volume = static_cast<RigidBodyExt *>(FUN_00cbc5a0(D_5945a38, D_5946a58, Name(), 0));
                static_cast<RigidBodyExt *>(volume)->setUnknownac(2);
            } else if (strcmp("ragdoll", type) == 0) {
                volume = static_cast<RigidBodyExt *>(FUN_00cbc5a0(D_5945a38, D_5946a58, Name(), 0));
                static_cast<RigidBodyExt *>(volume)->setUnknownac(3);
            } else if (strcmp("trigger", type) == 0) {
                volume =
                    static_cast<OverlapSensorExt *>(FUN_00cbc5a0(D_5945a38, D_5945fa0, Name(), 0));
                replaces = 0;
            } else if (strcmp("physics", type) == 0) {
                volume =
                    static_cast<CharacterProxyExt *>(FUN_00cbc5a0(D_5945a38, D_5945c00, Name(), 0));
            } else if (strcmp("character", type) == 0) {
                volume =
                    static_cast<CharacterBodyExt *>(FUN_00cbc5a0(D_5945a38, D_5a8d750, Name(), 0));
            }
            if (volume) {
                if (replaces) {
                    if (Object01343880 *replaced = entity->component(D_5946600)) {
                        WorldWriteLock05938c40 lock;
                        entity->removeChild(replaced);
                    }
                }
                volume->setPhysicsShape(physicsShape.get());
                WorldWriteLock05938c40 lock;
                entity->addChild(volume);
            }
        }
    } else {
        FUN_00c831d0(this, "physics create <entity> <type> <shape> <options>\n");
        FUN_00c831d0(this, "\tsupported types are:\n");
        FUN_00c831d0(this, "\t- static\n");
        FUN_00c831d0(this, "\t- dynamic\n");
        FUN_00c831d0(this, "\t- kinematic\n");
        FUN_00c831d0(this, "\t- trigger\n");
        FUN_00c831d0(this, "\tsupported shapes are:\n");
        FUN_00c831d0(this, "\t- sphere\n");
        FUN_00c831d0(this, "\t- box\n");
        FUN_00c831d0(this, "\t- cylinder\n");
        FUN_00c831d0(this, "\t- capsule\n");
        FUN_00c831d0(this, "\t- mesh\n");
        FUN_00c831d0(this, "\t- compound\n");
    }
    return 1;
}
