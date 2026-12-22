/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_names05949950.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016c7020.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_record002033c0.h"

/* derived names: the creator and the deleter the registration hands the
 * registry when its caller gives none (leaf_00c20f80.cpp, leaf_00c21180.cpp),
 * and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_00c20f80(void *, const Name &name);
void FUN_00c21180(Object00cb65f0 *object);
Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, Array05943280<Record002033c0> *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* the registered type of ComputeFrameState */
extern Type00503fb0 *D_59383d0; /* derived name */

/* derived names: guarded name statics (0x57c9dc8 (guard 0x57c9dc0), 0x581b920 (guard 0x581b918), 0x59383e0 (guard 0x59383d8)), each registered with Name's destructor 0x1331800 */
inline const Name &noTypeName() /* derived name */
{
    static Name D_57c9dc8;
    return D_57c9dc8;
}

inline const Name &renderExtName() /* derived name */
{
    static Name D_581b920("RenderExt", false);
    return D_581b920;
}

inline const Name &computeFrameStateName() /* derived name */
{
    static Name D_59383e0("ComputeFrameState", false);
    return D_59383e0;
}

/* derived names: the registration of the class "ComputeFrameState" under "Object" (0xb0 bytes), once, on the heap
 * of the table's third owner (the thread's heap switched and put back in line, as FUN_00d457d0):
 * its fields, each set on one record and appended to a locked local array under the array's lock:
 * "aabb.numContexts" at +0x28 (kind 0x1); "aabb.numQueries" at +0x2c (kind 0x1); "aabb.numResults"
 * at +0x30 (kind 0x1); "aabb.maxResults" at +0x34 (kind 0x1); "aabb.percentResult" at +0x38 (kind
 * 0x1); "aabb.renderables" at +0x40 (kind 0xc, flags 0x10000); "ray.numContexts" at +0x58 (kind
 * 0x1); "ray.numQueries" at +0x5c (kind 0x1); "ray.numResults" at +0x60 (kind 0x1);
 * "ray.maxResults" at +0x64 (kind 0x1); "ray.percentResult" at +0x68 (kind 0x1); "ray.renderables"
 * at +0x70 (kind 0xc, flags 0x10000); "tracking.numContexts" at +0x88 (kind 0x1);
 * "tracking.numPoints" at +0x8c (kind 0x1); "tracking.numAabbQueries" at +0x90 (kind 0x1);
 * "tracking.numAabbResults" at +0x94 (kind 0x1); "tracking.maxAabbResults" at +0x98 (kind 0x1);
 * "tracking.percentAabbResult" at +0x9c (kind 0x1); "tracking.numRayQueries" at +0xa0 (kind 0x1);
 * "tracking.numRayResults" at +0xa4 (kind 0x1); "tracking.maxRayResults" at +0xa8 (kind 0x1);
 * "tracking.percentRayResult" at +0xac (kind 0x1); then the registry's entry (0xc23511) */
void FUN_00c21190(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags)
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_59383d0) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0x1, 0x0, Name("aabb.numContexts", false), noTypeName(), 0x28);
        fields.push(field);
        field.set(0x1, 0x0, Name("aabb.numQueries", false), noTypeName(), 0x2c);
        fields.push(field);
        field.set(0x1, 0x0, Name("aabb.numResults", false), noTypeName(), 0x30);
        fields.push(field);
        field.set(0x1, 0x0, Name("aabb.maxResults", false), noTypeName(), 0x34);
        fields.push(field);
        field.set(0x1, 0x0, Name("aabb.percentResult", false), noTypeName(), 0x38);
        fields.push(field);
        field.set(0xc, 0x10000, Name("aabb.renderables", false), renderExtName(), 0x40);
        fields.push(field);
        field.set(0x1, 0x0, Name("ray.numContexts", false), noTypeName(), 0x58);
        fields.push(field);
        field.set(0x1, 0x0, Name("ray.numQueries", false), noTypeName(), 0x5c);
        fields.push(field);
        field.set(0x1, 0x0, Name("ray.numResults", false), noTypeName(), 0x60);
        fields.push(field);
        field.set(0x1, 0x0, Name("ray.maxResults", false), noTypeName(), 0x64);
        fields.push(field);
        field.set(0x1, 0x0, Name("ray.percentResult", false), noTypeName(), 0x68);
        fields.push(field);
        field.set(0xc, 0x10000, Name("ray.renderables", false), renderExtName(), 0x70);
        fields.push(field);
        field.set(0x1, 0x0, Name("tracking.numContexts", false), noTypeName(), 0x88);
        fields.push(field);
        field.set(0x1, 0x0, Name("tracking.numPoints", false), noTypeName(), 0x8c);
        fields.push(field);
        field.set(0x1, 0x0, Name("tracking.numAabbQueries", false), noTypeName(), 0x90);
        fields.push(field);
        field.set(0x1, 0x0, Name("tracking.numAabbResults", false), noTypeName(), 0x94);
        fields.push(field);
        field.set(0x1, 0x0, Name("tracking.maxAabbResults", false), noTypeName(), 0x98);
        fields.push(field);
        field.set(0x1, 0x0, Name("tracking.percentAabbResult", false), noTypeName(), 0x9c);
        fields.push(field);
        field.set(0x1, 0x0, Name("tracking.numRayQueries", false), noTypeName(), 0xa0);
        fields.push(field);
        field.set(0x1, 0x0, Name("tracking.numRayResults", false), noTypeName(), 0xa4);
        fields.push(field);
        field.set(0x1, 0x0, Name("tracking.maxRayResults", false), noTypeName(), 0xa8);
        fields.push(field);
        field.set(0x1, 0x0, Name("tracking.percentRayResult", false), noTypeName(), 0xac);
        fields.push(field);
        fields.lock.unlock();
        D_59383d0 = FUN_00cbb0e0(D_5945a38, computeFrameStateName(), D_5949950[0].index, 0xb0,
                                 &fields, flags, create ? create : FUN_00c20f80,
                                 destroy ? destroy : FUN_00c21180, 0, 0);
    }
    D_16dc090 = saved;
}
