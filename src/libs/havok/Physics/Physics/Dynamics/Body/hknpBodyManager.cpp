/* src/libs/havok/Physics/Physics/Dynamics/Body/hknpBodyManager.cpp:
 * the file its report names (config/homes.base.txt, FUN_001607c0). */
#include "tlg_hk_freelist.h"
#include "tlg_lib_unknown.h"

u32 hknpBodyManager::FUN_001607c0()
{
    const u32 bodyId = firstFreeBodyId;
    if (bodyId == 0x7fffffff) {
        HK_ERROR(0x506609a5, HK_NP_BODY_MANAGER_CPP, 258, "Body buffer is full.");
        return 0x7fffffff;
    }
    firstFreeBodyId = bodies[bodyId].nextFreeBodyId();
    numBodies98++;
    peakBodyId = hkMath::max2(peakBodyId, bodyId);
    const u8 generation = bodies[bodyId].byte7f;
    hkString::memSet16(&bodies[bodyId], &D_14b2060[2], sizeof(hknpBody) / 16);
    bodies[bodyId].byte7f = generation + 1;
    bodies[bodyId].id = bodyId;
    activeBodyCellIndices[bodyId] = 0xff;
    fieldMap.FUN_001997d0(bodyId);
    return bodyId;
}

/* A new body set up from its construction info (0x160930): the body's own
 * fields from the info, its quality the default of its kind when the info
 * leaves it invalid (3 for a body with a motion, 0 for a static one, whose
 * motion is the static motion 0), then its name, mass, motion properties
 * and mass distribution recorded by its id, a record taken from the free
 * list (grown by eight, or doubled) when the body has none. */
// NONMATCHING: 649 bytes of 928, 170 instructions against 246, 153 of one shape. The base holds the mass's
// and the motion properties' sets in line (0x1609a1, 0x160a51) and calls the name's; here all three are
// calls. Their costs counted to the end are 270, 235 and 495, against a limit of 225. Left beside them: the
// growth's exit value at 0x160be2, as in 0x5eec0.
void hknpBodyManager::FUN_00160930(hknpBody *body, u32 bodyId, const hknpBodyCinfo &cinfo, int kind)
{
    body->FUN_0003aa60(bodyId, cinfo);
    const u8 qualityId = cinfo.qualityId;
    if (kind) {
        body->qualityId = qualityId != 0xff ? qualityId : 3;
        body->flags |= 2;
    } else {
        body->qualityId = qualityId != 0xff ? qualityId : 0;
        body->motionId = 0;
        body->flags |= hknpBody::IS_STATIC;
    }
    FUN_00160cd0(bodyId, cinfo.name.cString());
    FUN_00160e40(bodyId, cinfo.mass);
    FUN_00160f30(bodyId, cinfo.motionPropertiesId);
    if (const hknpRefMassDistribution *massDistribution = cinfo.massDistribution) {
        const hknpMassDistribution &distribution = massDistribution->massDistribution;
        PointerMap &map = recordIndices48;
        const PointerMap::Iterator it = map.FUN_00013ad0(hkUlong(bodyId));
        if (map.isValid(it)) {
            hknpMassDistributionId id;
            id.value = u32(map.getValue(it));
            massDistributions[id] = distribution;
        } else {
            const hknpMassDistributionId id = massDistributions.allocate(distribution);
            map.FUN_000138a0(hkContainerHeapAllocator::get(), hkUlong(bodyId), hkUlong(id.value));
        }
    }
}

void hknpBodyManager::FUN_00160cd0(u32 bodyId, const char *name)
{
    if (name && u32(bodyNames.getSize()) <= bodyId) {
        bodyNames.setSize(hkContainerHeapAllocator::get(), bodies.getCapacity(),
                          hkStringPtr(HK_NULL));
    }
    if (bodyId < u32(bodyNames.getSize())) {
        bodyNames[bodyId] = name;
    }
}

float hknpBodyManager::FUN_00160e40(u32 bodyId, float value)
{
    if (bodyId >= u32(bodyEntries.size)) {
        if (value < 0.0f) {
            return -1.0f;
        }
        bodyEntries.setSize(bodies.getCapacity());
    }
    bodyEntries[bodyId].half.setReal(value * (1.0f + 1.0f / 256.0f));
    return bodyEntries[bodyId].half.getReal();
}

void hknpBodyManager::FUN_00160f30(u32 bodyId, u16 value)
{
    if (bodyId >= u32(bodyEntries.size)) {
        if (value == 0xffff) {
            return;
        }
        bodyEntries.setSize(bodies.getCapacity());
    }
    bodyEntries[bodyId].value = value;
}

/* The record's constructor: no body, on no list, no flags (0x1618f0). */
hknpBodyManager::ScheduledBodyChange::ScheduledBodyChange()
    : bodyId(0x7fffffff), listIndex(0x7fffffff)
{
    flags = 0;
}

void hknpBodyManager::FUN_00161790(const hknpBodyId *bodyIds, int numBodyIds, u16 kind)
{
    hkArray<u32> *list = kind == 1 ? &bodiesOfChange1 : kind == 2 ? &bodiesOfChange2 : HK_NULL;
    for (int i = 0; i < numBodyIds; i++) {
        const u32 bodyId = bodyIds[i].value;
        int &index = scheduledBodyChangeIndices[bodyId];
        ScheduledBodyChange *change;
        if (index == 0x7fffffff) {
            index = scheduledBodyChanges.getSize();
            change = new (&scheduledBodyChanges.expandOneUnconstructed()) ScheduledBodyChange();
            change->bodyId = bodyId;
        } else {
            change = &scheduledBodyChanges[index];
        }
        change->listIndex = list->getSize();
        change->flags |= kind;
        list->pushBack(bodyId);
    }
}
