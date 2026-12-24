/* src/libs/unknown/: library-region functions (below 0x1a3e00; docs/TARGETS.md) matched before their library is known. */
#include "tlg_lib_unknown.h"

/* Defined beside its callers in the world's file: the impulse below holds
 * it inline (0x5ede0 to 0x5ee22), 0x1562a0 calls it. */
void hknpWorld::FUN_0005b490(int firstBodyId, void *argument)
{
    const hknpBodyQualityLibrary *qualities = qualityLibrary;
    int bodyId = firstBodyId;
    do {
        hknpBody &body = bodyManager.bodies[bodyId];
        FUN_000cd040(&body, argument, &qualities->qualities[body.qualityId], &vector250,
                     &solverInfo, &intSpaceUtil);
        bodyId = body.nextAttachedBodyId;
    } while (bodyId != firstBodyId);
}

/* derived name: a body's motion set (0x5c470 calls it, with the motion made for a static body or
 * with none for a body made static). A static body is given the motion, and what its box touches is
 * paired with it or activated; a body left without one is made static and its box taken again; else
 * the body leaves its motion for the new one. */
void hknpWorld::FUN_0005b680(hknpBodyId bodyId, int motionId, int rebuildMode)
{
    hknpBody &body = getBody(bodyId.value);
    if (body.motionId == motionId) {
        return;
    }

    /* The pair's place in the frame (0x5b950, rbp - 0x100) is above the box's
     * (0x5b9de, rbp - 0x120): the static body's branch stands first. */
    if (body.motionId == 0) {
        body.flags =
            (body.flags & ~(hknpBody::IS_STATIC | hknpBody::IS_DYNAMIC)) | hknpBody::IS_DYNAMIC;
        if (body.broadPhaseId != u32(-1)) {
            object1e0->unknownVirtual4(&bodyId, 1, sizeof(hknpBodyId));
        }
        body.motionId = 0x7fffffff;
        FUN_0004c170(bodyId.value, motionId, HK_NULL);
        if (body.broadPhaseId != u32(-1)) {
            FUN_0004c5f0(bodyId.value, motionId);
            if (rebuildMode == 0) {
                FUN_0005bf80(bodyId.value);
            } else {
                hkInplaceArray<int, 32> bodyIds;
                BroadPhaseAabbQuery query;
                query.filter = HK_NULL;
                query.bodies = HK_NULL; /* 0x5b89f, ahead of the box; 0x4cbd6 is the same */
                query.aabb = body.aabb;
                query.bodies = bodyManager.bodies.data;
                object1e0->queryAabb(query, bodyIds);
                for (int i = 0; i < bodyIds.getSize(); i++) {
                    const int id = bodyIds[i];
                    if (u32(id) != bodyId.value) {
                        const u32 flags = bodyManager.bodies[id].flags;
                        if (flags & hknpBody::IS_STATIC) {
                            hknpBodyIdPair pair;
                            pair.bodyIdA = bodyId;
                            pair.bodyIdB = hknpBodyId(id);
                            FUN_0005c120(&pair, 1, 0);
                        } else if (!(flags & (hknpBody::IS_STATIC | hknpBody::IS_ACTIVE))) {
                            FUN_0004e0c0(id);
                        }
                    }
                }
            }
        }
        signals.bodyStaticChangedSignal.fire(this, bodyId.value, false);
        signals.bodyChangedSignal.fire(this, bodyId.value);
    } else if (motionId == 0) {
        if (!(body.flags & hknpBody::IS_ACTIVE)) {
            FUN_0004e0c0(bodyId.value);
        }
        body.flags =
            (body.flags & ~(hknpBody::IS_STATIC | hknpBody::IS_DYNAMIC | hknpBody::IS_KEYFRAMED)) |
            hknpBody::IS_STATIC;

        hkAabb aabb;
        body.shape->unknownVirtual7(reinterpret_cast<const Mat4 &>(body.transform), aabb);
        const Vec4 margin = _mm_mul_ps(D_14b2060[18], vector250);
        aabb.max = _mm_add_ps(margin, aabb.max);
        aabb.min = _mm_sub_ps(aabb.min, margin);
        /* The body found again from its id (0x5ba8b to 0x5bac2). */
        intSpaceUtil.convertAabb(aabb, bodyManager.bodies[bodyId.value].aabb);

        if (body.broadPhaseId != u32(-1)) {
            object1e0->unknownVirtual4(&bodyId, 1, sizeof(hknpBodyId));
            FUN_0004c720(&body);
        }
        FUN_0004c420(&body);
        body.motionId = 0;
        body.FUN_0003a920();
        if (body.broadPhaseId != u32(-1)) {
            if (rebuildMode == 0) {
                FUN_0005bf80(bodyId.value);
            } else {
                const hkAabb16 &previousAabb = bodyManager.previousAabbs[bodyId.value];
                if (!previousAabb.isEmpty() && !(previousAabb == body.aabb)) {
                    bodyManager.scheduleBodyChange(bodyId.value, 4);
                }
            }
        }
        body.flags &= ~hknpBody::IS_ACTIVE;
        signals.bodyStaticChangedSignal.fire(this, bodyId.value, true);
        signals.bodyChangedSignal.fire(this, bodyId.value);
    } else {
        if (body.broadPhaseId != u32(-1) &&
            !(body.flags & (hknpBody::IS_STATIC | hknpBody::IS_ACTIVE))) {
            FUN_0004e0c0(bodyId.value);
        }
        if (body.broadPhaseId != u32(-1)) {
            FUN_0004c720(&body);
        }
        FUN_0004c420(&body);
        FUN_0004c170(bodyId.value, motionId, HK_NULL);
        if (body.broadPhaseId != u32(-1)) {
            FUN_0004c5f0(bodyId.value, motionId);
            FUN_0005bf80(bodyId.value);
        }
        signals.bodyChangedSignal.fire(this, bodyId.value);
    }
}

/* derived name: a body's motion type set (0x5c470; the body manager's 0x16ee87 and the game call it).
 * The motion made for a static body is set up as 0x15b290 sets one up from a body's construction
 * info. */
void hknpWorld::FUN_0005c470(int bodyId, int motionType, int rebuildMode)
{
    hknpBody &body = getBody(bodyId);
    const int oldMotionType = body.getMotionType();
    if (oldMotionType == motionType) {
        return;
    }

    if (oldMotionType == hknpBody::MOTION_STATIC) {
        hknpMotionCinfo motionCinfo;
        hkDiagonalizedMassProperties properties;
        bodyManager.FUN_00161960(bodyId, properties);

        hkQTransform transform;
        transform.rotation.FUN_0001a1c0(body.transform.rotation);
        transform.translation = body.transform.translation;
        FUN_00010fe0(motionCinfo.centerOfMassWorld, transform, properties.centerOfMass);
        motionCinfo.orientation.setMul(transform.rotation, properties.majorAxisSpace);

        float inverseMass = 0.0f;
        if (properties.mass != 0.0f) {
            inverseMass = 1.0f / properties.mass;
        }
        motionCinfo.inverseMass = inverseMass;
        motionCinfo.inverseInertiaLocal =
            _mm_blend_ps(reciprocalOrZero(properties.inertiaTensor), D_14b2060[3], 8);
        if (motionType == hknpBody::MOTION_KEYFRAMED) {
            motionCinfo.inverseMass = 0.0f;
            motionCinfo.inverseInertiaLocal = _mm_setzero_ps();
        }

        motionCinfo.motionPropertiesId = u32(bodyId) < u32(bodyManager.bodyEntries.getSize())
                                             ? bodyManager.bodyEntries[bodyId].value
                                             : 0xffff;
        FUN_0005b680(hknpBodyId(bodyId), FUN_0004ce80(motionCinfo), rebuildMode);
        return;
    }

    switch (motionType) {
    case hknpBody::MOTION_STATIC:
        FUN_0005b680(hknpBodyId(bodyId), 0, rebuildMode);
        break;
    case hknpBody::MOTION_KEYFRAMED: {
        hknpMotion &motion = getMotion(body.motionId);
        for (int i = 0; i < 4; i++) {
            motion.inverseInertia[i].value = 0;
        }
        int id = bodyId;
        do {
            hknpBody &attached = getBody(id);
            attached.flags |= hknpBody::IS_KEYFRAMED;
            if (rebuildMode == 0) {
                FUN_0005bf80(id);
            }
            signals.bodyChangedSignal.fire(this, id);
            id = attached.nextAttachedBodyId;
        } while (id != bodyId);
        break;
    }
    case hknpBody::MOTION_DYNAMIC: {
        body.flags &= ~hknpBody::IS_KEYFRAMED;
        FUN_0004bcd0(body.motionId);
        int id = bodyId;
        do {
            hknpBody &attached = getBody(id);
            attached.flags &= ~hknpBody::IS_KEYFRAMED;
            if (rebuildMode == 0) {
                FUN_0005bf80(id);
            }
            signals.bodyChangedSignal.fire(this, id);
            id = attached.nextAttachedBodyId;
        } while (id != bodyId);
        break;
    }
    }
}

void hknpWorld::FUN_0005e780(int bodyId, const Vec4 &impulse)
{
    const hknpBody &body = bodyManager.bodies[bodyId];
    if (body.flags & 2) {
        if (!(body.flags & 9)) {
            FUN_0004e0c0(bodyId);
        }
        hknpMotion &motion = motionManager.motions[body.motionId];
        const Vec4 inverseInertia = loadHalves(motion.inverseInertia);
        const Vec4 inverseMass =
            _mm_shuffle_ps(inverseInertia, inverseInertia, _MM_SHUFFLE(3, 3, 3, 3));
        motion.linearVelocity = _mm_add_ps(_mm_mul_ps(inverseMass, impulse), motion.linearVelocity);
        FUN_0005b490(bodyId, &motion);
        signals.bodyChangedSignal.fire(this, bodyId);
    }
}

void hknpWorld::FUN_0005e910(int bodyId, const Vec4 &impulse)
{
    const hknpBody &body = bodyManager.bodies[bodyId];
    if (body.flags & 2) {
        if (!(body.flags & 9)) {
            FUN_0004e0c0(bodyId);
        }
        hknpMotion &motion = motionManager.motions[body.motionId];
        const Vec4 localImpulse = rotatedInverseDir(motion.orientation, impulse);
        motion.angularVelocity = _mm_add_ps(
            _mm_mul_ps(loadHalves(motion.inverseInertia), localImpulse), motion.angularVelocity);
        FUN_0005b490(bodyId, &motion);
        signals.bodyChangedSignal.fire(this, bodyId);
    }
}

void hknpWorld::FUN_0005ed40(int bodyId, const Vec4 &impulse, const Vec4 &position)
{
    const hknpBody &body = bodyManager.bodies[bodyId];
    if (body.flags & 2) {
        if (!(body.flags & 9)) {
            FUN_0004e0c0(bodyId);
        }
        hknpMotion &motion = motionManager.motions[body.motionId];
        motion.FUN_00157a20(impulse, position);
        FUN_0005b490(bodyId, &motion);
        signals.bodyChangedSignal.fire(this, bodyId);
    }
}

void hknpWorld::FUN_0005eb00(int bodyId, const Vec4 &impulse, const Vec4 &position)
{
    const hknpBody &body = bodyManager.bodies[bodyId];
    if (body.flags & 2) {
        if (!(body.flags & 9)) {
            FUN_0004e0c0(bodyId);
        }
        hknpMotion &motion = motionManager.motions[body.motionId];
        motion.applyPointImpulse(impulse, position);
        FUN_0005b490(bodyId, &motion);
        signals.bodyChangedSignal.fire(this, bodyId);
    }
}

/* Whether a comparison holds in x, y and z (hkVector4Comparison's
 * allAreSet on the three lanes). derived name. */
static inline bool allXYZ(const Vec4 &comparison) /* derived name */
{
    const __m128 xyz = _mm_blend_ps(_mm_setzero_ps(), _mm_castsi128_ps(_mm_set1_epi32(-1)), 7);
    return _mm_testc_si128(_mm_castps_si128(_mm_and_ps(comparison, xyz)), _mm_castps_si128(xyz));
}

void hknpWorld::FUN_0005dfc0(int bodyId, const Vec4 &velocity)
{
    const hknpBody &body = bodyManager.bodies[bodyId];
    if (body.flags & 2) {
        hknpMotion &motion = motionManager.motions[body.motionId];
        if (!allXYZ(_mm_cmple_ps(hkMath::quadFabs(_mm_sub_ps(velocity, motion.linearVelocity)),
                                 D_14b2060[35]))) {
            if (!(body.flags & 9)) {
                FUN_0004e0c0(bodyId);
            }
            motion.linearVelocity = velocity;
            FUN_0005b490(bodyId, &motion);
            signals.bodyChangedSignal.fire(this, bodyId);
        }
    }
}

/* derived name: a body's angular velocity set in the world's frame: nothing for a body without a
 * motion or when the motion's own, turned to the world, is within epsilon of it in x, y and z; else
 * the body activated and the velocity stored in the motion's frame. */
void hknpWorld::FUN_0005e1a0(int bodyId, const Vec4 &angularVelocity)
{
    const hknpBody &body = bodyManager.bodies[bodyId];
    if (body.flags & 2) {
        hknpMotion &motion = motionManager.motions[body.motionId];
        /* Read ahead of the test (0x5e1e9, the jump at 0x5e284); after the
         * activation the motion's own is read again (0x5e2b5). That it is a
         * local is inferred from the order of 0x5e1f5 to 0x5e239. */
        const hkQuaternion orientation = motion.orientation;
        if (!allXYZ(
                _mm_cmple_ps(hkMath::quadFabs(_mm_sub_ps(
                                 angularVelocity, rotatedDir(orientation, motion.angularVelocity))),
                             D_14b2060[35]))) {
            if (!(body.flags & 9)) {
                FUN_0004e0c0(bodyId);
            }
            motion.angularVelocity = rotatedInverseDir(motion.orientation, angularVelocity);
            FUN_0005b490(bodyId, &motion);
            signals.bodyChangedSignal.fire(this, bodyId);
        }
    }
}

/* derived name: a body's motion or its box brought up to date after its transform was set (0x5c900;
 * the two setters below, the shape's setter and 0x1562a0 call it). */
void hknpWorld::FUN_0005c900(hknpBodyId bodyId, const hkQuaternion *orientation, int pivot,
                             int activation) /* derived name */
{
    hknpBody &body = getBody(bodyId.value);
    const int motionId = body.motionId;
    if (motionId != 0) {
        hknpMotion &motion = getMotion(motionId);
        Vec4 angle = _mm_setzero_ps();
        Vec4 distance = _mm_setzero_ps();
        /* The body's centre of mass is in its rotation's w lanes. It is made
         * whatever the pivot (inferred from the order of 0x5c9cc to 0x5c9ee). */
        const hkMatrix3 &rotation = body.transform.rotation;
        const Vec4 x = broadcast<3>(rotation.getColumn(0));
        const Vec4 y = broadcast<3>(rotation.getColumn(1));
        const Vec4 z = broadcast<3>(rotation.getColumn(2));
        const Vec4 xy = _mm_add_ps(_mm_mul_ps(x, rotation.col0), _mm_mul_ps(y, rotation.col1));
        const Vec4 offset = _mm_add_ps(_mm_mul_ps(z, rotation.col2), xy);
        const Vec4 centerOfMass = _mm_add_ps(offset, body.transform.translation);
        if (pivot == 0) {
            distance = length3(_mm_sub_ps(centerOfMass, motion.centerOfMass));
            motion.centerOfMass = centerOfMass;
        }
        if (orientation) {
            const __m128i packed =
                _mm_loadl_epi64(reinterpret_cast<const __m128i *>(body.motionToBodyRotation));
            const __m128i bits = _mm_add_epi32(_mm_unpacklo_epi16(_mm_setzero_si128(), packed),
                                               _mm_castps_si128(D_14b41d0));
            hkQuaternion motionToBody;
            motionToBody.vec = _mm_mul_ps(_mm_cvtepi32_ps(bits), D_14b2060[49]);
            motionToBody.normalize();

            hkQuaternion newOrientation;
            newOrientation.setMul(*orientation, motionToBody);

            /* The rotation from the old orientation to the new one: its angle
             * is twice the length of the vector part, for a small angle. */
            const Vec4 from = motion.orientation.vec;
            const Vec4 to = newOrientation.vec;
            Vec4 turn = _mm_sub_ps(cross3(from, to), _mm_mul_ps(from, broadcast<3>(to)));
            turn = _mm_add_ps(_mm_mul_ps(to, broadcast<3>(from)), turn);
            turn = _mm_add_ps(turn, turn);
            const __m128i sign =
                _mm_slli_epi32(_mm_srli_epi32(_mm_castps_si128(_mm_dp_ps(to, from, 0xff)), 31), 31);
            motion.orientation = newOrientation;
            angle = length3(_mm_xor_ps(turn, _mm_castsi128_ps(sign)));
        }
        FUN_000cd4c0(motion, motionId);

        distance = _mm_mul_ps(distance, solverInfo.vector60);
        distance = _mm_min_ps(_mm_max_ps(distance, _mm_setzero_ps()), _mm_set1_ps(65535.0f));
        const u16 timDistance = u16(_mm_extract_epi16(_mm_cvttps_epi32(distance), 0));
        const int angleSteps = int(lane(angle, 0) * (255.0f / (HK_REAL_PI * 0.5f)) + 0.9999f);
        const u8 timAngle = u8(hkMath::clamp(angleSteps, 0, 255));

        const u32 firstBodyId = bodyId.value;
        u32 id = firstBodyId;
        do {
            FUN_000ce880(id);
            hknpBody &attached = bodyManager.bodies[id];
            attached.maxTimDistance += timDistance;
            attached.timAngle = u8(hkMath::min2(attached.timAngle + timAngle, 255));
            attached.flags |= 0x2000;
            id = attached.nextAttachedBodyId;
        } while (id != firstBodyId);
        FUN_0004c770(bodyId.value, activation);
        return;
    }

    body.FUN_0003a920();
    if (body.broadPhaseId != u32(-1)) {
        body.maxTimDistance = 0xffff;
        body.timAngle = 0xff;
        bodyManager.scheduleBodyChange(bodyId.value, 4);
    }

    const hkAabb16 oldAabb = body.aabb;
    hkAabb aabb;
    body.shape->unknownVirtual7(reinterpret_cast<const Mat4 &>(body.transform), aabb);
    const Vec4 margin = _mm_mul_ps(D_14b2060[18], vector250);
    aabb.max = _mm_add_ps(margin, aabb.max);
    aabb.min = _mm_sub_ps(aabb.min, margin);
    hkAabb16 newAabb;
    intSpaceUtil.convertAabb(aabb, newAabb);
    if (newAabb == body.aabb) {
        return;
    }

    body.aabb = newAabb;
    if (body.broadPhaseId != u32(-1)) {
        object1e0->unknownVirtual4(&bodyId, 1, sizeof(hknpBodyId));
        body.flags |= 0x1000;
        if (activation == 0) {
            /* The first query's ids are given back (0x5cf9a to 0x5cfc1)
             * before the second's are made, in the same place (0x5cfef). */
            {
                hkInplaceArray<int, 32> bodyIds;
                BroadPhaseAabbQuery query;
                query.filter = HK_NULL;
                query.aabb = oldAabb;
                query.bodies = bodyManager.bodies.data;
                object1e0->queryAabb(query, bodyIds);
                for (int i = 0; i < bodyIds.getSize(); i++) {
                    const int id = bodyIds[i];
                    if (!(bodyManager.bodies[id].flags & 9)) {
                        object4f8->FUN_000639b0(id);
                    }
                }
            }
            hkInplaceArray<int, 32> bodyIds;
            BroadPhaseAabbQuery query;
            query.filter = HK_NULL;
            query.bodies = HK_NULL; /* 0x5d02d, ahead of the box; 0x4cbd6 is the same */
            query.aabb = body.aabb;
            query.bodies = bodyManager.bodies.data;
            object1e0->queryAabb(query, bodyIds);
            for (int i = 0; i < bodyIds.getSize(); i++) {
                const int id = bodyIds[i];
                if (u32(id) != bodyId.value && !(bodyManager.bodies[id].flags & 9)) {
                    object4f8->FUN_000639b0(id);
                }
            }
        }
    }
}

/* derived name: a body turned to an orientation (0x5d330; the body manager's 0x16edc5 and the game
 * call it): nothing when the rotation is within epsilon of the body's, else the rotation taken; about
 * the centre of mass (pivot 1) the translation moved so the motion's centre of mass stays where it
 * is; then the transform's update, the static body moved signal for a body without a motion and the
 * body changed signal for any. */
void hknpWorld::FUN_0005d330(int bodyId, const hkQuaternion &orientation, int pivot,
                             int activation) /* derived name */
{
    hknpBody &body = bodyManager.bodies[bodyId];
    hkMatrix3 rotation;
    rotation.FUN_0000bd30(orientation);
    hkTransform transform = body.transform;
    const Vec4 epsilon = D_14b2060[35];
    if (FUN_0001add0(transform.rotation, rotation, epsilon)) {
        return;
    }

    transform.rotation = rotation;
    if (pivot == 1) {
        const hknpMotion &motion = motionManager.motions[body.motionId];
        const hkMatrix3 &bodyRotation = body.transform.rotation;
        const Vec4 centerOfMassLocal = setFromScalars(
            broadcast<3>(bodyRotation.getColumn(0)), broadcast<3>(bodyRotation.getColumn(1)),
            broadcast<3>(bodyRotation.getColumn(2)), broadcast<3>(bodyRotation.getColumn(2)));
        Vec4 centerOfMass;
        FUN_00010f50(centerOfMass, transform, centerOfMassLocal);
        transform.translation =
            _mm_add_ps(_mm_sub_ps(motion.centerOfMass, centerOfMass), transform.translation);
    }
    body.setTransformKeepingW(transform);
    FUN_0005c900(hknpBodyId(bodyId), &orientation, pivot, activation);

    if (body.motionId == 0) {
        signals.staticBodyMovedSignal.fire(this, bodyId);
    }
    signals.bodyChangedSignal.fire(this, bodyId);
}

void hknpWorld::FUN_0005dc50(int bodyId, const Vec4 &linearVelocity, const Vec4 &angularVelocity)
{
    const hknpBody &body = bodyManager.bodies[bodyId];
    if (body.flags & 2) {
        hknpMotion &motion = motionManager.motions[body.motionId];
        if (!allXYZ(
                _mm_cmple_ps(hkMath::quadFabs(_mm_sub_ps(linearVelocity, motion.linearVelocity)),
                             D_14b2060[35])) ||
            !allXYZ(_mm_cmple_ps(
                hkMath::quadFabs(_mm_sub_ps(
                    angularVelocity, rotatedDir(motion.orientation, motion.angularVelocity))),
                D_14b2060[35]))) {
            if (!(body.flags & 9)) {
                FUN_0004e0c0(bodyId);
            }
            motion.linearVelocity = linearVelocity;
            motion.angularVelocity = rotatedInverseDir(motion.orientation, angularVelocity);
            FUN_0005b490(bodyId, &motion);
            signals.bodyChangedSignal.fire(this, bodyId);
        }
    }
}

/* The old shape is held until both signals are fired: the first hands it to
 * its slots. */
void hknpWorld::FUN_0005f5a0(int bodyId, const hknpShape *shape)
{
    hknpBody &body = bodyManager.bodies[bodyId];
    if (!(body.flags & 9)) {
        FUN_0004e0c0(bodyId);
    }

    const hkRefPtr<const hknpShape> heldShape(body.shape);
    if (body.shape->unknownVirtual8()) {
        shapeWatchers.FUN_00156110(&body);
    }
    body.setShape(shape);
    if (body.shape->unknownVirtual8()) {
        shapeWatchers.FUN_00155ea0(&body);
    }

    FUN_0005bf80(bodyId);
    if (body.motionId) {
        hknpMotion &motion = getMotion(body.motionId);
        body.FUN_0003a820(motion.centerOfMass);
        FUN_0005b490(bodyId, &motion);
    } else {
        FUN_0005c900(hknpBodyId(bodyId), HK_NULL, 1, 0);
    }
    signals.bodyShapeChangedSignal.fire(this, bodyId, heldShape);
    signals.bodyChangedSignal.fire(this, bodyId);
}

// NONMATCHING: 154 of 192 (810 bytes, the size equal; the blocks the base's). Left: the registers
// of the body array, its index and the offset (r15, r13, rbx in the base from 0x5fdec; r13, rbx,
// r15 here); the look-ahead distance's store, from the translation's address in the base (0x5fe63,
// 0x5fe68) and from the lane's here; the block at 0x5feba, where the base makes two of the
// update's three addresses ahead of the velocity's load (0x5fed2) and the third between it and its
// shift (0x5fed6), and takes the second half before the third (0x5fef8, 0x5ff01), and this makes
// the three after the packing; and in the sweep the operands of one product (0x5fff6).
void hknpWorld::FUN_0005fdd0(int bodyId, float distance, const Vec4 &tempExpansionVelocity)
{
    hknpBody &body = getBody(bodyId);
    if (distance == body.lookAheadDistance()) {
        const Vec4 xyz = _mm_blend_ps(_mm_setzero_ps(), _mm_castsi128_ps(_mm_set1_epi32(-1)), 7);
        if (_mm_testc_si128(_mm_castps_si128(_mm_and_ps(
                                _mm_cmpeq_ps(tempExpansionVelocity, _mm_setzero_ps()), xyz)),
                            _mm_castps_si128(xyz))) {
            return;
        }
    }
    if (body.flags & hknpBody::IS_STATIC) {
        return;
    }
    if (!(body.flags & (hknpBody::IS_STATIC | hknpBody::IS_ACTIVE))) {
        FUN_0004e0c0(bodyId);
    }

    if (distance > 0.0f) {
        body.lookAheadDistance() = distance;
        hknpMotion &motion = getMotion(body.motionId);
        const float maxDistance = getBody(bodyId).lookAheadDistance();
        hkHalf maxStep;
        if (maxDistance > 0.0f) {
            maxStep.setReal(hkMath::min2(maxDistance, 1.84467265e19f));
        } else {
            maxStep.value = 0x5f7f; /* the largest half */
        }
        motion.maxLinearAccelerationDistancePerStep = maxStep;
        const __m128i halves =
            _mm_packs_epi32(_mm_srai_epi32(_mm_castps_si128(tempExpansionVelocity), 16),
                            _mm_srai_epi32(_mm_castps_si128(tempExpansionVelocity), 16));
        const u64 cage = _mm_cvtsi128_si64(halves);
        motion.linearVelocityCage[0].value = s16(cage);
        motion.linearVelocityCage[1].value = s16(cage >> 16);
        motion.linearVelocityCage[2].value = s16(cage >> 32);
        FUN_0005b490(bodyId, &motion);
    } else {
        const Vec4 sweep = _mm_mul_ps(solverInfo.vector20, tempExpansionVelocity);
        int id = bodyId;
        do {
            hknpBody &attached = getBody(id);
            hkAabb aabb;
            intSpaceUtil.restoreAabb(attached.aabb, aabb);
            aabb.max = _mm_max_ps(_mm_add_ps(sweep, aabb.max), aabb.max);
            aabb.min = _mm_min_ps(_mm_add_ps(sweep, aabb.min), aabb.min);
            intSpaceUtil.convertAabb(aabb, attached.aabb);
            id = attached.nextAttachedBodyId;
        } while (id != bodyId);
    }
    signals.bodyChangedSignal.fire(this, bodyId);
}
