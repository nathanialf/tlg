/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b2388.h"

/* derived name: the constructor (FUN_00a773b0, C1; called by the creator
 * FUN_00a73ff0): the base built from the name, the vptr, the names empty,
 * the arrays empty (each lock word stored apart); then the body: the four
 * vectors, floats and the count from +0x30 cleared (one memset of the stores), the three names released (each reloaded: the
 * arrays' lock words are atomic stores), the ints and the aligned value
 * after them cleared */
Object016b2388::Object016b2388(const Name &name) : Object016b9108(name)
{
    destination.set(0.0f, 0.0f, 0.0f, 0.0f);
    destinationDir.set(0.0f, 0.0f, 0.0f, 0.0f);
    pos.set(0.0f, 0.0f, 0.0f, 0.0f);
    dir.set(0.0f, 0.0f, 0.0f, 0.0f);
    radius = 0;
    minRadius = 0;
    maxRadius = 0;
    centerAngle = 0;
    outMinRadius = 0;
    outMaxRadius = 0;
    outCenterAngle = 0;
    reachedAngle = 0;
    partitionNum = 0;
    name94.release();
    name98.release();
    name9c.release();
    isProxy = 0;
    isOnNavmesh = 0;
    isUnsafe = 0;
    isRelay = 0;
    isOverwrite = 0;
    isProxyOff = 0;
    isPredictProxy = 0;
    isDetour = 0;
    isExtBodyLength = 0;
    spRelayGoal.set(0.0f, 0.0f, 0.0f, 0.0f);
    guideRadius = 0;
    guideCirclePos.set(0.0f, 0.0f, 0.0f, 0.0f);
    guideTangentPos.set(0.0f, 0.0f, 0.0f, 0.0f);
}

/* derived name: the complete destructor: the body is empty; the members are released, last first, then the base's destructor
 * is inlined (its vptr store, then the two names). FUN_00a77730, slot 1, is
 * the deleting one. The destructor is the class's key function, so this file
 * emits the vtable. */
Object016b2388::~Object016b2388() {}

/* derived name: the copy (FUN_00a77750): the base's part left as it is, the
 * fields from +0x30 copied one by one in the order of the stores (the ints
 * from +0xa0 as 0xa77909 to 0xa77974 take them), the three names, then the
 * two arrays (one test of the same object for both, `cmp rbx, r14` at
 * 0xa77910) */
Object016b2388 &Object016b2388::operator=(const Object016b2388 &other)
{
    destination = other.destination;
    destinationDir = other.destinationDir;
    pos = other.pos;
    dir = other.dir;
    radius = other.radius;
    minRadius = other.minRadius;
    maxRadius = other.maxRadius;
    centerAngle = other.centerAngle;
    outMinRadius = other.outMinRadius;
    outMaxRadius = other.outMaxRadius;
    outCenterAngle = other.outCenterAngle;
    reachedAngle = other.reachedAngle;
    partitionNum = other.partitionNum;
    name94 = other.name94;
    name98 = other.name98;
    name9c = other.name9c;
    isProxy = other.isProxy;
    isProxyOff = other.isProxyOff;
    isDetour = other.isDetour;
    isPredictProxy = other.isPredictProxy;
    isOnNavmesh = other.isOnNavmesh;
    isUnsafe = other.isUnsafe;
    isRelay = other.isRelay;
    isOverwrite = other.isOverwrite;
    isExtBodyLength = other.isExtBodyLength;
    spRelayGoal = other.spRelayGoal;
    guideRadius = other.guideRadius;
    guideCirclePos = other.guideCirclePos;
    guideTangentPos = other.guideTangentPos;
    localPositions.assignOwned(other.localPositions);
    localDirs.assignOwned(other.localDirs);
    return *this;
}
