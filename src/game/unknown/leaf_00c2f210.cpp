/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_names05949950.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_record002033c0.h"

/* derived names: the creator and the deleter the registration hands the
 * registry when its caller gives none (leaf_00c2efa0.cpp, leaf_00c2f200.cpp),
 * and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_00c2efa0(void *, const Name &name);
void FUN_00c2f200(Object00cb65f0 *object);
Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, Array05943280<Record002033c0> *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* the registered type of ElectricityEffectSettings */
extern Type00503fb0 *D_5938c38;

/* derived names: guarded name statics (0x57c9dc8 (guard 0x57c9dc0), 0x581fa70 (guard 0x581fa68), 0x581b3c8 (guard 0x581b3c0)), each registered with
 * Name's destructor 0x1331800 */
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

inline const Name &electricityEffectSettingsName() /* derived name */
{
    static Name D_581b3c8("ElectricityEffectSettings", false);
    return D_581b3c8;
}

/* derived names: the registration of the class "ElectricityEffectSettings" under "Object", the first of the names at 0x5949950 (0x130 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0): its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "locatorName" at +0x24 (kind 0xa, flags 0x0); "noiseLifeTimeMinMax" at +0x28 (kind 0x5, flags 0x0); "noiseWidth" at +0x58 (kind 0x5, flags 0x0); "waveLifeTimeMinMax" at +0x30 (kind 0x5, flags 0x0); "wave" at +0xf0 (kind 0x7, flags 0x0); "spiralLifeTimeMinMax" at +0x38 (kind 0x5, flags 0x0); "spiral" at +0x100 (kind 0x7, flags 0x0); "targetLifeTimeMinMax" at +0x40 (kind 0x5, flags 0x0); "color" at +0x64 (kind 0x9, flags 0x0); "lineTexture" at +0x120 (kind 0xc, flags 0x0); "lineWidth" at +0x6c (kind 0x5, flags 0x0); "division" at +0x90 (kind 0x4, flags 0x0); "targetRange" at +0x94 (kind 0x5, flags 0x0); "chanceToMiss" at +0xa4 (kind 0x4, flags 0x0); "slideSpeed" at +0x74 (kind 0x5, flags 0x0); "slideDist" at +0x80 (kind 0x7, flags 0x0); "branchLifeTimeMinMax" at +0x48 (kind 0x5, flags 0x0); "branchSuspendTimeMinMax" at +0x50 (kind 0x5, flags 0x0); "branchPointRange" at +0xb0 (kind 0x7, flags 0x0); "branchTargetRange" at +0x9c (kind 0x5, flags 0x0); "branchOpacity" at +0xc0 (kind 0x4, flags 0x0); "bloomIntensityOffset" at +0xe0 (kind 0x4, flags 0x0); "baseLightIntensity" at +0xc4 (kind 0x4, flags 0x0); "attenuation" at +0x110 (kind 0x7, flags 0x0); "lightLifeTimeMinMax" at +0xc8 (kind 0x5, flags 0x0); "lightColor" at +0xd0 (kind 0x9, flags 0x0); "lightInterval" at +0xd8 (kind 0x4, flags 0x0); "lightAttenRadius" at +0xdc (kind 0x4, flags 0x0); then the registry's entry (0xc31e69) */
void FUN_00c2f210(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags)
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5938c38) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0xa, 0x0, Name("locatorName", false), noTypeName(), 0x24);
        fields.push(field);
        field.set(0x5, 0x0, Name("noiseLifeTimeMinMax", false), noTypeName(), 0x28);
        fields.push(field);
        field.set(0x5, 0x0, Name("noiseWidth", false), noTypeName(), 0x58);
        fields.push(field);
        field.set(0x5, 0x0, Name("waveLifeTimeMinMax", false), noTypeName(), 0x30);
        fields.push(field);
        field.set(0x7, 0x0, Name("wave", false), noTypeName(), 0xf0);
        fields.push(field);
        field.set(0x5, 0x0, Name("spiralLifeTimeMinMax", false), noTypeName(), 0x38);
        fields.push(field);
        field.set(0x7, 0x0, Name("spiral", false), noTypeName(), 0x100);
        fields.push(field);
        field.set(0x5, 0x0, Name("targetLifeTimeMinMax", false), noTypeName(), 0x40);
        fields.push(field);
        field.set(0x9, 0x0, Name("color", false), noTypeName(), 0x64);
        fields.push(field);
        field.set(0xc, 0x0, Name("lineTexture", false), textureName(), 0x120);
        fields.push(field);
        field.set(0x5, 0x0, Name("lineWidth", false), noTypeName(), 0x6c);
        fields.push(field);
        field.set(0x4, 0x0, Name("division", false), noTypeName(), 0x90);
        fields.push(field);
        field.set(0x5, 0x0, Name("targetRange", false), noTypeName(), 0x94);
        fields.push(field);
        field.set(0x4, 0x0, Name("chanceToMiss", false), noTypeName(), 0xa4);
        fields.push(field);
        field.set(0x5, 0x0, Name("slideSpeed", false), noTypeName(), 0x74);
        fields.push(field);
        field.set(0x7, 0x0, Name("slideDist", false), noTypeName(), 0x80);
        fields.push(field);
        field.set(0x5, 0x0, Name("branchLifeTimeMinMax", false), noTypeName(), 0x48);
        fields.push(field);
        field.set(0x5, 0x0, Name("branchSuspendTimeMinMax", false), noTypeName(), 0x50);
        fields.push(field);
        field.set(0x7, 0x0, Name("branchPointRange", false), noTypeName(), 0xb0);
        fields.push(field);
        field.set(0x5, 0x0, Name("branchTargetRange", false), noTypeName(), 0x9c);
        fields.push(field);
        field.set(0x4, 0x0, Name("branchOpacity", false), noTypeName(), 0xc0);
        fields.push(field);
        field.set(0x4, 0x0, Name("bloomIntensityOffset", false), noTypeName(), 0xe0);
        fields.push(field);
        field.set(0x4, 0x0, Name("baseLightIntensity", false), noTypeName(), 0xc4);
        fields.push(field);
        field.set(0x7, 0x0, Name("attenuation", false), noTypeName(), 0x110);
        fields.push(field);
        field.set(0x5, 0x0, Name("lightLifeTimeMinMax", false), noTypeName(), 0xc8);
        fields.push(field);
        field.set(0x9, 0x0, Name("lightColor", false), noTypeName(), 0xd0);
        fields.push(field);
        field.set(0x4, 0x0, Name("lightInterval", false), noTypeName(), 0xd8);
        fields.push(field);
        field.set(0x4, 0x0, Name("lightAttenRadius", false), noTypeName(), 0xdc);
        fields.push(field);
        fields.lock.unlock();
        D_5938c38 = FUN_00cbb0e0(D_5945a38, electricityEffectSettingsName(), D_5949950[0].index,
                                 0x130, &fields, flags, create ? create : FUN_00c2efa0,
                                 destroy ? destroy : FUN_00c2f200, 0, 0);
    }
    D_16dc090 = saved;
}
