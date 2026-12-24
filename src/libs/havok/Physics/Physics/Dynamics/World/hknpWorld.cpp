/* src/libs/havok/Physics/Physics/Dynamics/World/hknpWorld.cpp:
 * the file its assert names (config/homes.base.txt, FUN_0004d0a0). */
#include "tlg_hk_reflect.h"

/* derived name: sets the world's gravity, the vector at +0x630 (called at
 * 0x16eff1 and by the game at 0xe99dd1). */
void hknpWorld::FUN_0004bcb0(const Vec4 &newGravity) /* derived name */
{
    gravity = newGravity;
}

/* derived name: sets the world's collision filter, held by the object at
 * +0x1b8 (the world's own constructor does the same at 0x4a1a7; the game
 * calls this at 0xea98cc). FUN_0004bcc0 sits between the constructor
 * FUN_00048b20 and the homed FUN_0004d0a0, all three on the same object. */
void hknpWorld::FUN_0004bcc0(hknpCollisionFilter *filter) /* derived name */
{
    modifierManager->FUN_000667b0(filter);
}

/* derived name: the signal of a world event type for one body, from the
 * event dispatcher at +0x6c8. */
hknpEventSignal *hknpWorld::FUN_0004fbd0(int eventType, int bodyId) /* derived name */
{
    return eventDispatcher->FUN_0006bdf0(hknpEventType::Enum(eventType), bodyId);
}

/* derived name: the signal of a world event type, from the event dispatcher
 * at +0x6c8. */
hknpEventSignal *hknpWorld::FUN_0004fbe0(int eventType) /* derived name */
{
    return eventDispatcher->FUN_0006bf60(hknpEventType::Enum(eventType));
}

/* derived name: the pointer at +0x10 of the world's object at +0x1d0
 * (called at 0x177435). */
Elements000760c0 *hknpWorld::FUN_00051610() const /* derived name */
{
    return object1d0->elements;
}

/* A constraint created (0x4d0a0): refused with a warning where its type is not
 * supported or its two bodies are one; a free id taken and set up, the created
 * signal fired; the added signal too when the constraint is to be added at
 * once. The constraint is read by the manager's accessor: its address is made
 * ahead of the created signal's walk (the shift at 0x4d2fd). derived name. */
u32 hknpWorld::FUN_0004d0a0(const hknpConstraintCinfo &cinfo, hkBool32 keepInactive)
{
    if (cinfo.constraintData->unknownVirtual5() == 3) {
        HK_WARN(0xa32e5834, HK_NP_WORLD_CPP, 1318,
                "Attempted to create an unsupported constraint type. Skipping creation of the "
                "constraint.");
        return 0x7fffffff;
    }
    if (cinfo.bodyA == cinfo.bodyB) {
        HK_WARN(0x4c873b15, HK_NP_WORLD_CPP, 1323,
                "Attempted to constrain a body to itself. Skipping creation of the constraint.");
        return 0x7fffffff;
    }
    if (constraintManager.firstFreeConstraintId == 0x7fffffff) {
        signals.constraintBufferFullSignal.fire(this, &constraintManager);
    }
    const u32 constraintId = constraintManager.FUN_0016db90();
    constraintManager.FUN_0016dc90(constraintId, cinfo);
    const hknpConstraint &constraint = constraintManager.getConstraint(constraintId);
    signals.constraintCreatedSignal.fire(this, cinfo, constraintId);
    if (!(constraint.flags & 4)) {
        FUN_0004d400(&constraint, keepInactive);
        signals.constraintAddedSignal.fire(this, constraintId);
    }
    return constraintId;
}
