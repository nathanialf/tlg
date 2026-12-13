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
 * registry when its caller gives none (leaf_00ca9000.cpp, leaf_00ca9190.cpp),
 * and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_00ca9000(void *, const Name &name);
void FUN_00ca9190(Object00cb65f0 *object);
Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, Array05943280<Record002033c0> *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* the registered type of VertexClusterParam */
extern Type00503fb0 *D_5945590;

/* derived names: guarded name statics (0x57c9dc8 (guard 0x57c9dc0), 0x581fa70 (guard 0x581fa68),
 * 0x59455c8 (guard 0x59455c0)), each registered with Name's destructor 0x1331800 */
inline const Name &noTypeName() /* derived name */
{
    static Name D_57c9dc8;
    return D_57c9dc8;
}

inline const Name &textureName() /* derived name */
{
    static Name D_581fa70("Texture", false);
    return D_581fa70;
}

inline const Name &vertexClusterParamName() /* derived name */
{
    static Name D_59455c8("VertexClusterParam", false);
    return D_59455c8;
}

/* derived names: the registration of the class "VertexClusterParam" under "Object", the first of
 * the names at 0x5949950 (0x78 bytes), once, on the heap of the table's third owner (the thread's
 * heap switched and put back in line, as FUN_00d457d0): its fields, each set on one record and
 * appended to a locked local array under the array's lock: "windInterp" at +0x24 (kind 0x5, flags
 * 0); "windIntensity" at +0x2c (kind 0x4, flags 0); "windAnimMin" at +0x30 (kind 0x4, flags 0);
 * "windAnimMax" at +0x34 (kind 0x4, flags 0); "windAnimIntensity" at +0x38 (kind 0x4, flags 0);
 * "texSpeed" at +0x3c (kind 0x4, flags 0); "texScale" at +0x40 (kind 0x4, flags 0); "texAmount" at
 * +0x44 (kind 0x4, flags 0); "texWindShift" at +0x48 (kind 0x4, flags 0); "texNoise" at +0x50
 * (kind 0xc, flags 0); "branchOffset" at +0x58 (kind 0x4, flags 0); "normalDecay" at +0x5c (kind
 * 0x4, flags 0); "forceInterp" at +0x60 (kind 0x5, flags 0); "forceRadius" at +0x68 (kind 0x4,
 * flags 0); "forceAmount" at +0x6c (kind 0x4, flags 0); "forceScale" at +0x70 (kind 0x4, flags 0);
 * "forceNormalDecay" at +0x74 (kind 0x4, flags 0); then the registry's entry (0xcaad8f) */
// NONMATCHING: module only: 1563/1566 in the wide mini, the family's post-RA residual only
// (round 1850F, leaf_007b1760.cpp)
void FUN_00ca91a0(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags)
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0];
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2];
    if (!D_5945590) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0x5, 0, Name("windInterp", false), noTypeName(), 0x24, 1);
        fields.push(field);
        field.set(0x4, 0, Name("windIntensity", false), noTypeName(), 0x2c, 1);
        fields.push(field);
        field.set(0x4, 0, Name("windAnimMin", false), noTypeName(), 0x30, 1);
        fields.push(field);
        field.set(0x4, 0, Name("windAnimMax", false), noTypeName(), 0x34, 1);
        fields.push(field);
        field.set(0x4, 0, Name("windAnimIntensity", false), noTypeName(), 0x38, 1);
        fields.push(field);
        field.set(0x4, 0, Name("texSpeed", false), noTypeName(), 0x3c, 1);
        fields.push(field);
        field.set(0x4, 0, Name("texScale", false), noTypeName(), 0x40, 1);
        fields.push(field);
        field.set(0x4, 0, Name("texAmount", false), noTypeName(), 0x44, 1);
        fields.push(field);
        field.set(0x4, 0, Name("texWindShift", false), noTypeName(), 0x48, 1);
        fields.push(field);
        field.set(0xc, 0, Name("texNoise", false), textureName(), 0x50, 1);
        fields.push(field);
        field.set(0x4, 0, Name("branchOffset", false), noTypeName(), 0x58, 1);
        fields.push(field);
        field.set(0x4, 0, Name("normalDecay", false), noTypeName(), 0x5c, 1);
        fields.push(field);
        field.set(0x5, 0, Name("forceInterp", false), noTypeName(), 0x60, 1);
        fields.push(field);
        field.set(0x4, 0, Name("forceRadius", false), noTypeName(), 0x68, 1);
        fields.push(field);
        field.set(0x4, 0, Name("forceAmount", false), noTypeName(), 0x6c, 1);
        fields.push(field);
        field.set(0x4, 0, Name("forceScale", false), noTypeName(), 0x70, 1);
        fields.push(field);
        field.set(0x4, 0, Name("forceNormalDecay", false), noTypeName(), 0x74, 1);
        fields.push(field);
        fields.lock.unlock();
        D_5945590 = FUN_00cbb0e0(D_5945a38, vertexClusterParamName(), D_5949950[0].index, 0x78,
                                 &fields, flags, create ? create : FUN_00ca9000,
                                 destroy ? destroy : FUN_00ca9190, 0, 0);
    }
    D_16dc090 = saved;
}
