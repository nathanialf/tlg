/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their
 * translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_names05949950.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_record002033c0.h"

/* derived names: the creator and the deleter the registration hands the
 * registry when its caller gives none (leaf_00a73ff0.cpp, leaf_00a74140.cpp),
 * and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_00a73ff0(void *, const Name &name);
void FUN_00a74140(Object00cb65f0 *object);
Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, Array05943280<Record002033c0> *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* the registered type of Ai2ApproachData */
extern Type00503fb0 *D_5828c68;

/* derived names: guarded name statics (0x57c9dc8 (guard 0x57c9dc0), 0x57d4f38 (guard 0x57d4f30)),
 * each registered with Name's destructor 0x1331800 */
inline const Name &noTypeName() /* derived name */
{
    static Name D_57c9dc8;
    return D_57c9dc8;
}

inline const Name &ai2ApproachDataName() /* derived name */
{
    static Name D_57d4f38("Ai2ApproachData", false);
    return D_57d4f38;
}

/* derived names: the registration of the class "Ai2ApproachData" under "Object", the first of the
 * names at 0x5949950 (0x140 bytes), once, on the heap of the table's third owner (the thread's
 * heap switched and put back in line, as FUN_00d457d0): its fields, each set on one record and
 * appended to a locked local array under the array's lock: "destination" at +0x30 (kind 0x7, flags
 * 0); "destinationDir" at +0x40 (kind 0x7, flags 0); "pos" at +0x50 (kind 0x7, flags 0); "dir" at
 * +0x60 (kind 0x7, flags 0); "radius" at +0x70 (kind 0x4, flags 0); "minRadius" at +0x74 (kind
 * 0x4, flags 0); "maxRadius" at +0x78 (kind 0x4, flags 0); "centerAngle" at +0x7c (kind 0x4, flags
 * 0); "outMinRadius" at +0x80 (kind 0x4, flags 0); "outMaxRadius" at +0x84 (kind 0x4, flags 0);
 * "outCenterAngle" at +0x88 (kind 0x4, flags 0); "reachedAngle" at +0x8c (kind 0x4, flags 0);
 * "partitionNum" at +0x90 (kind 0x1, flags 0); "name" at +0x94 (kind 0xa, flags 0); "intrActName"
 * at +0x98 (kind 0xa, flags 0); "spActName" at +0x9c (kind 0xa, flags 0); "guideRadius" at +0xe0
 * (kind 0x4, flags 0); "guideCirclePos" at +0xf0 (kind 0x7, flags 0); "guideTangentPos" at +0x100
 * (kind 0x7, flags 0); "localPositions" at +0x110 (kind 0x7, flags 0x10000); "localDirs" at +0x128
 * (kind 0x7, flags 0x10000); "isProxy" at +0xa0 (kind 0x0, flags 0); "isProxyOff" at +0xb4 (kind
 * 0x0, flags 0); "isPredictProxy" at +0xb8 (kind 0x0, flags 0); "isUnsafe" at +0xa8 (kind 0x0,
 * flags 0); "isOnNavmesh" at +0xa4 (kind 0x0, flags 0); "isRelay" at +0xac (kind 0x0, flags 0);
 * "isOverwrite" at +0xb0 (kind 0x0, flags 0); "isDetour" at +0xbc (kind 0x0, flags 0);
 * "isExtBodyLength" at +0xc0 (kind 0x0, flags 0); "spRelayGoal" at +0xd0 (kind 0x7, flags 0); then
 * the registry's entry (0xa77207) */
// NONMATCHING: module only: 2647/2650 in the wide mini, the family's post-RA residual only
// (round 1850F, leaf_007b1760.cpp)
void FUN_00a74150(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags)
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0];
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2];
    if (!D_5828c68) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0x7, 0, Name("destination", false), noTypeName(), 0x30);
        fields.push(field);
        field.set(0x7, 0, Name("destinationDir", false), noTypeName(), 0x40);
        fields.push(field);
        field.set(0x7, 0, Name("pos", false), noTypeName(), 0x50);
        fields.push(field);
        field.set(0x7, 0, Name("dir", false), noTypeName(), 0x60);
        fields.push(field);
        field.set(0x4, 0, Name("radius", false), noTypeName(), 0x70);
        fields.push(field);
        field.set(0x4, 0, Name("minRadius", false), noTypeName(), 0x74);
        fields.push(field);
        field.set(0x4, 0, Name("maxRadius", false), noTypeName(), 0x78);
        fields.push(field);
        field.set(0x4, 0, Name("centerAngle", false), noTypeName(), 0x7c);
        fields.push(field);
        field.set(0x4, 0, Name("outMinRadius", false), noTypeName(), 0x80);
        fields.push(field);
        field.set(0x4, 0, Name("outMaxRadius", false), noTypeName(), 0x84);
        fields.push(field);
        field.set(0x4, 0, Name("outCenterAngle", false), noTypeName(), 0x88);
        fields.push(field);
        field.set(0x4, 0, Name("reachedAngle", false), noTypeName(), 0x8c);
        fields.push(field);
        field.set(0x1, 0, Name("partitionNum", false), noTypeName(), 0x90);
        fields.push(field);
        field.set(0xa, 0, Name("name", false), noTypeName(), 0x94);
        fields.push(field);
        field.set(0xa, 0, Name("intrActName", false), noTypeName(), 0x98);
        fields.push(field);
        field.set(0xa, 0, Name("spActName", false), noTypeName(), 0x9c);
        fields.push(field);
        field.set(0x4, 0, Name("guideRadius", false), noTypeName(), 0xe0);
        fields.push(field);
        field.set(0x7, 0, Name("guideCirclePos", false), noTypeName(), 0xf0);
        fields.push(field);
        field.set(0x7, 0, Name("guideTangentPos", false), noTypeName(), 0x100);
        fields.push(field);
        field.set(0x7, 0x10000, Name("localPositions", false), noTypeName(), 0x110);
        fields.push(field);
        field.set(0x7, 0x10000, Name("localDirs", false), noTypeName(), 0x128);
        fields.push(field);
        field.set(0x0, 0, Name("isProxy", false), noTypeName(), 0xa0);
        fields.push(field);
        field.set(0x0, 0, Name("isProxyOff", false), noTypeName(), 0xb4);
        fields.push(field);
        field.set(0x0, 0, Name("isPredictProxy", false), noTypeName(), 0xb8);
        fields.push(field);
        field.set(0x0, 0, Name("isUnsafe", false), noTypeName(), 0xa8);
        fields.push(field);
        field.set(0x0, 0, Name("isOnNavmesh", false), noTypeName(), 0xa4);
        fields.push(field);
        field.set(0x0, 0, Name("isRelay", false), noTypeName(), 0xac);
        fields.push(field);
        field.set(0x0, 0, Name("isOverwrite", false), noTypeName(), 0xb0);
        fields.push(field);
        field.set(0x0, 0, Name("isDetour", false), noTypeName(), 0xbc);
        fields.push(field);
        field.set(0x0, 0, Name("isExtBodyLength", false), noTypeName(), 0xc0);
        fields.push(field);
        field.set(0x7, 0, Name("spRelayGoal", false), noTypeName(), 0xd0);
        fields.push(field);
        fields.lock.unlock();
        D_5828c68 = FUN_00cbb0e0(D_5945a38, ai2ApproachDataName(), D_5949950[0].index, 0x140,
                                 &fields, flags, create ? create : FUN_00a73ff0,
                                 destroy ? destroy : FUN_00a74140, 0, 0);
    }
    D_16dc090 = saved;
}
