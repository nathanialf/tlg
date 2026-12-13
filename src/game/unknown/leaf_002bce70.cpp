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
 * registry when its caller gives none (leaf_002bcd10.cpp, leaf_002bce60.cpp),
 * and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_002bcd10(void *, const Name &name);
void FUN_002bce60(Object00cb65f0 *object);
Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, Array05943280<Record002033c0> *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* the registered type of Ai2PathSpaceCheckParam */
extern Type00503fb0 *D_57cb840; /* derived name */

/* derived names: guarded name statics (0x57c9dc8 (guard 0x57c9dc0), 0x57cb688 (guard 0x57cb680)), each registered with Name's destructor 0x1331800 */
inline const Name &noTypeName() /* derived name */
{
    static Name D_57c9dc8;
    return D_57c9dc8;
}

inline const Name &ai2PathSpaceCheckParamName() /* derived name */
{
    static Name D_57cb688("Ai2PathSpaceCheckParam", false);
    return D_57cb688;
}

/* derived names: the registration of the class "Ai2PathSpaceCheckParam" under "Object" (0xa0 bytes), once, on the heap
 * of the table's third owner (the thread's heap switched and put back in line, as FUN_00d457d0):
 * its fields, each set on one record and appended to a locked local array under the array's lock:
 * "paramName" at +0x24 (kind 0xa); "pathDivision" at +0x28 (kind 0x1); "pathFrontLimit" at +0x2c
 * (kind 0x4); "pathRearLimit" at +0x30 (kind 0x4); "pathFrontExtension" at +0x34 (kind 0x4);
 * "pathRearExtension" at +0x38 (kind 0x4); "startPathFrontLimit" at +0x3c (kind 0x4);
 * "startPathFrontExtension" at +0x40 (kind 0x4); "bodyMaxHeight" at +0x44 (kind 0x4);
 * "bodyMinHeight" at +0x48 (kind 0x4); "boxHalfSize" at +0x70 (kind 0x7); "enablePathPitch" at
 * +0x4c (kind 0x0); "enableNavMeshWidthCheck" at +0x50 (kind 0x0); "enableStartPathAdjustment" at
 * +0x54 (kind 0x0); "startPathAdjustmentCoefficient" at +0x58 (kind 0x4); "shapeScatteringRate" at
 * +0x5c (kind 0x4); "ceilRaySize" at +0x60 (kind 0x1, flags 0x1); "centerIndex" at +0x64 (kind
 * 0x0); "doNotDownThePath" at +0x68 (kind 0x0); "trunkShapeCast" at +0x90 (kind 0x0); "shapeRadius"
 * at +0x80 (kind 0x4); "shapeHalfHeight" at +0x84 (kind 0x4); "shapeFitToPath" at +0x88 (kind 0x0);
 * "pathInterpolationAngle" at +0x8c (kind 0x4); "navMeshCheckFrontLength" at +0x94 (kind 0x4);
 * "navMeshCheckRearLength" at +0x98 (kind 0x4); then the registry's entry (0x2bf771) */
// NONMATCHING: module only: 2245/2248 in the wide mini with leaf_00d0c810.cpp, 10914 bytes as the base: the
// family's post-RA residual (the record's names zero store after `mov r13d, 1`)
void FUN_002bce70()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0];
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2];
    if (!D_57cb840) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0xa, 0x0, Name("paramName", false), noTypeName(), 0x24);
        fields.push(field);
        field.set(0x1, 0x0, Name("pathDivision", false), noTypeName(), 0x28);
        fields.push(field);
        field.set(0x4, 0x0, Name("pathFrontLimit", false), noTypeName(), 0x2c);
        fields.push(field);
        field.set(0x4, 0x0, Name("pathRearLimit", false), noTypeName(), 0x30);
        fields.push(field);
        field.set(0x4, 0x0, Name("pathFrontExtension", false), noTypeName(), 0x34);
        fields.push(field);
        field.set(0x4, 0x0, Name("pathRearExtension", false), noTypeName(), 0x38);
        fields.push(field);
        field.set(0x4, 0x0, Name("startPathFrontLimit", false), noTypeName(), 0x3c);
        fields.push(field);
        field.set(0x4, 0x0, Name("startPathFrontExtension", false), noTypeName(), 0x40);
        fields.push(field);
        field.set(0x4, 0x0, Name("bodyMaxHeight", false), noTypeName(), 0x44);
        fields.push(field);
        field.set(0x4, 0x0, Name("bodyMinHeight", false), noTypeName(), 0x48);
        fields.push(field);
        field.set(0x7, 0x0, Name("boxHalfSize", false), noTypeName(), 0x70);
        fields.push(field);
        field.set(0x0, 0x0, Name("enablePathPitch", false), noTypeName(), 0x4c);
        fields.push(field);
        field.set(0x0, 0x0, Name("enableNavMeshWidthCheck", false), noTypeName(), 0x50);
        fields.push(field);
        field.set(0x0, 0x0, Name("enableStartPathAdjustment", false), noTypeName(), 0x54);
        fields.push(field);
        field.set(0x4, 0x0, Name("startPathAdjustmentCoefficient", false), noTypeName(), 0x58);
        fields.push(field);
        field.set(0x4, 0x0, Name("shapeScatteringRate", false), noTypeName(), 0x5c);
        fields.push(field);
        field.set(0x1, 0x1, Name("ceilRaySize", false), noTypeName(), 0x60);
        fields.push(field);
        field.set(0x0, 0x0, Name("centerIndex", false), noTypeName(), 0x64);
        fields.push(field);
        field.set(0x0, 0x0, Name("doNotDownThePath", false), noTypeName(), 0x68);
        fields.push(field);
        field.set(0x0, 0x0, Name("trunkShapeCast", false), noTypeName(), 0x90);
        fields.push(field);
        field.set(0x4, 0x0, Name("shapeRadius", false), noTypeName(), 0x80);
        fields.push(field);
        field.set(0x4, 0x0, Name("shapeHalfHeight", false), noTypeName(), 0x84);
        fields.push(field);
        field.set(0x0, 0x0, Name("shapeFitToPath", false), noTypeName(), 0x88);
        fields.push(field);
        field.set(0x4, 0x0, Name("pathInterpolationAngle", false), noTypeName(), 0x8c);
        fields.push(field);
        field.set(0x4, 0x0, Name("navMeshCheckFrontLength", false), noTypeName(), 0x94);
        fields.push(field);
        field.set(0x4, 0x0, Name("navMeshCheckRearLength", false), noTypeName(), 0x98);
        fields.push(field);
        fields.lock.unlock();
        D_57cb840 = FUN_00cbb0e0(D_5945a38, ai2PathSpaceCheckParamName(), D_5949950[0].index, 0xa0,
                                 &fields, 0x100, FUN_002bcd10, FUN_002bce60, 0, 0);
    }
    D_16dc090 = saved;
}
