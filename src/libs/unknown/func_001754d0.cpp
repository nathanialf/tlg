/* src/libs/unknown/: library-region functions (below 0x1a3e00; docs/TARGETS.md) matched before their library is known. */
#include "tlg_lib_unknown.h"

/* What a constraint takes from its data's info: the atoms, the type (the
 * wrapped data's for a breakable or malleable one), the atoms' and schemas'
 * sizes and the solver temps. The three set-up functions run the same steps
 * behind the bodies' ids (0x1755a4, 0x1757d5, 0x175974) and part after them. */
static void setInfo(hknpConstraint *constraint,
                    hkpConstraintData *constraintData) /* derived name */
{
    hkpConstraintData::ConstraintInfo info;
    constraintData->unknownVirtual6(info);
    constraint->atoms = const_cast<void *>(info.atoms);
    if (constraintData->unknownVirtual5() == hkpConstraintData::CONSTRAINT_TYPE_BREAKABLE ||
        constraintData->unknownVirtual5() == hkpConstraintData::CONSTRAINT_TYPE_MALLEABLE) {
        constraint->type = u8(static_cast<const hkpWrappedConstraintData *>(constraintData)
                                  ->getWrappedConstraintData()
                                  ->unknownVirtual5());
    } else {
        constraint->type = u8(constraintData->unknownVirtual5());
    }
    constraint->sizeOfAtoms = u16(info.sizeOfAllAtoms);
    constraint->sizeOfSchemas = u16(info.sizeOfSchemas + info.unknown1c);
    constraint->numSolverElemTemps = u8(info.numSolverElemTemps);
}

void hknpConstraint::FUN_001754d0(BodyKey0016e040 keyA, BodyKey0016e040 keyB,
                                  hkpConstraintData *constraintData, u32 constraintId,
                                  u8 constraintFlags)
{
    data = constraintData;
    unknown0 = u32(keyA.key);
    bodyIdA = u32(keyA.key >> 32);
    unknown8 = u32(keyB.key);
    bodyIdB = u32(keyB.key >> 32);
    setInfo(this, constraintData);
    id = constraintId;
    immediateId = 0xffff;
    flags = constraintFlags & ~2;
    if (constraintData->unknownVirtual5() == hkpConstraintData::CONSTRAINT_TYPE_BREAKABLE) {
        flags |= 0x81;
    }

    ConstraintRuntimeInfo runtimeInfo;
    constraintData->unknownVirtual20(flags & 1, runtimeInfo);
    numSolverResults = u8(runtimeInfo.numSolverResults);
    runtime = HK_NULL;
    const int size = runtimeInfo.sizeOfExternalRuntime;
    if (size) {
        runtime = D_16dc070->temp58->blockAlloc(size);
        hkString::memSet4(runtime, 0, u32(size) >> 2);
    }
    runtimeSize = u16(size);
}

void hknpConstraint::FUN_00175710(u64 bodyUidA, u64 bodyUidB, hkpConstraintData *constraintData)
{
    data = constraintData;
    unknown0 = u32(bodyUidA);
    bodyIdA = u32(bodyUidA >> 32);
    unknown8 = u32(bodyUidB);
    bodyIdB = u32(bodyUidB >> 32);
    setInfo(this, constraintData);
    id = 0x7fffffff;
    immediateId = 0xffff;
    flags = 2;
    numSolverResults = 0;
    runtimeSize = 0;
    runtime = HK_NULL;
}

void hknpConstraint::FUN_001758a0(u64 bodyUidA, u64 bodyUidB, hkpConstraintData *constraintData,
                                  hknpImmediateConstraintId constraintImmediateId)
{
    data = constraintData;
    unknown0 = u32(bodyUidA);
    bodyIdA = u32(bodyUidA >> 32);
    unknown8 = u32(bodyUidB);
    bodyIdB = u32(bodyUidB >> 32);
    setInfo(this, constraintData);
    id = 0x7fffffff;
    immediateId = constraintImmediateId.value;
    flags = 3;
    numSolverResults = 0;
    runtimeSize = 0;
    /* 1: a runtime to be made; the destructor frees only a pointer above
     * it (tlg_lib_unknown.h). */
    runtime = reinterpret_cast<void *>(1);
}
