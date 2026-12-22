/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016addb8.h"
#include "tlg_game_object01388080.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_physicsshape.h"

/* derived names: the types registered "Entity", "RigidBodyExt" and
 * "PhysicsShapeSphere" */
extern Type00503fb0 *D_5939080;
extern Type00503fb0 *D_5946a58;
extern Type00503fb0 *D_5946d70;

void FUN_00c57220(Object016b85e0 *node); /* derived name; leaf_00c57120.cpp */

/* 0x7aa1d0: Object016add18's body (0x7a8b20) with another target: the scene node and the body it carries made, the body a sphere
 * of a hundredth with a mass of 10 that no filter lets touch, added to the
 * node under the world's write lock; the node at the origin, the body the
 * constraint's second */
Object016addb8::Object016addb8(const Name &name) : RagdollNodeConstraint(name), object110(0, 0)
{
    target = 2;
    node48.set(static_cast<Object016b85e0 *>(D_5945a38->object(Name(), D_5939080)));
    heldf8.set(static_cast<RigidBodyExt *>(D_5945a38->object(Name(), D_5946a58)));
    PhysicsShapeSphere *sphere =
        static_cast<PhysicsShapeSphere *>(D_5945a38->object(Name(), D_5946d70));
    sphere->flags16 |= 1;
    sphere->flags16 |= 2;
    sphere->setRadius(0.01f);
    heldf8.get()->flags16 |= 1;
    heldf8.get()->flags16 |= 2;
    heldf8.get()->setUnknownac(2);
    heldf8.get()->setPhysicsShape(sphere);
    heldf8.get()->setSelfFilter(0);
    heldf8.get()->setTargetFilter(0);
    heldf8.get()->setMass(10.0f);
    node48.get()->flags16 |= 1;
    node48.get()->unknown24 |= 2;
    Object016b85e0 *node = node48.get();
    RigidBodyExt *body = heldf8.get();
    D_5938c40->world->lockWrite();
    node->addChild(body);
    D_5938c40->world->unlockWrite();
    node48.get()->setPosition(Float4A(0.0f, 0.0f, 0.0f, 1.0f));
    node48.get()->setRotation(Float4A(0.0f, 0.0f, 0.0f, 1.0f));
    constraint.get()->setBody(1, heldf8.get());
}

/* derived name: the complete destructor: the scene node at +0x48 handed to
 * FUN_00c57220 and the object at +0xf8 to FUN_00c5a160, then the constraint
 * at +0xb0 let go as the base's destructor does, then the members destroyed,
 * the last first, and the base's destructor FUN_007a7960 run as a tail
 * call. FUN_007aa8e0, slot 1, is the deleting one. The destructor is the
 * class's key function, so this file emits the vtable. */
Object016addb8::~Object016addb8()
{
    FUN_00c57220(node48.get());
    FUN_00c5a160(heldf8.get());
    constraint.get()->clearBody(0);
    constraint.get()->clearBody(1);
    if (constraint.get()->node)
        FUN_00c5a160(constraint.get());
}
