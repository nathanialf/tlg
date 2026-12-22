/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_names05949950.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_record002033c0.h"

/* derived names: the creator and the deleter the registration hands the
 * registry (leaf_00d52160.cpp, leaf_00d52450.cpp),
 * and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_00d52160(void *, const Name &name);
void FUN_00d52450(Object00cb65f0 *object);
Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, Array05943280<Record002033c0> *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* the registered type of SkyBoxSettings */
extern Type00503fb0 *D_5949070;

/* derived names: guarded name statics (0x57c9dc8 (guard 0x57c9dc0), 0x581fa70 (guard 0x581fa68), 0x5939350 (guard 0x5939348)), each registered with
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

inline const Name &skyBoxSettingsName() /* derived name */
{
    static Name D_5939350("SkyBoxSettings", false);
    return D_5939350;
}

/* derived names: the registration of the class "SkyBoxSettings" under "Object", the first of the names at 0x5949950 (0x160 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0): its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "fogColor" at +0x68 (kind 0x9, flags 0x0); "lightingSunColor" at +0xa0 (kind 0x9, flags 0x0); "renderingSunColor" at +0xa8 (kind 0x9, flags 0x0); "sunOcclusion" at +0x144 (kind 0x4, flags 0x0); "sunSize" at +0x148 (kind 0x4, flags 0x0); "sunLightRange" at +0x150 (kind 0x4, flags 0x0); "sunLightGradationLength" at +0x14c (kind 0x4, flags 0x0); "sunLightColorScale" at +0x154 (kind 0x4, flags 0x0); "sunLightDirection" at +0xb0 (kind 0x7, flags 0x20); "heightmap" at +0x28 (kind 0xc, flags 0x0); "baseNormal" at +0x30 (kind 0xc, flags 0x0); "volumeSmokeNormal" at +0x38 (kind 0xc, flags 0x0); "rimNormal" at +0x40 (kind 0xc, flags 0x0); "crumpleMask" at +0x48 (kind 0xc, flags 0x0); "distort" at +0x50 (kind 0xc, flags 0x0); "background" at +0x58 (kind 0xc, flags 0x0); "cloudIncidenceRamp" at +0x60 (kind 0xc, flags 0x0); "newSkyBoxEnabled" at +0xd0 (kind 0x0, flags 0x0); "distortUvSpeed" at +0xd4 (kind 0x5, flags 0x0); "crumpleUvSpeed" at +0xdc (kind 0x5, flags 0x0); "heightMapUvSpeed" at +0xe4 (kind 0x5, flags 0x0); "rimNormalUvSpeed" at +0xec (kind 0x5, flags 0x0); "baseNormalUvSpeed" at +0xf4 (kind 0x5, flags 0x0); "smokeNormalUvSpeed" at +0xfc (kind 0x5, flags 0x0); "cloudAmount" at +0x104 (kind 0x4, flags 0x0); "cloudGradOffset" at +0x108 (kind 0x4, flags 0x0); "colorOffset" at +0x10c (kind 0x4, flags 0x0); "colorLowerLimit" at +0x110 (kind 0x4, flags 0x0); "tiling" at +0x114 (kind 0x5, flags 0x0); "detailTiling" at +0x11c (kind 0x5, flags 0x0); "bumpScale" at +0x124 (kind 0x4, flags 0x0); "detailBumpScale" at +0x128 (kind 0x4, flags 0x0); "speed" at +0x134 (kind 0x4, flags 0x0); "scaleForFog" at +0x130 (kind 0x4, flags 0x0); "backgroundTextureOpacity" at +0x138 (kind 0x4, flags 0x0); "backgroundTextureUOffset" at +0x13c (kind 0x4, flags 0x0); "cloudOpacity" at +0x140 (kind 0x4, flags 0x0); "uvOffset0" at +0x70 (kind 0x7, flags 0x3); "uvOffset1" at +0x80 (kind 0x7, flags 0x3); "uvOffset2" at +0x90 (kind 0x7, flags 0x3); then the registry's entry (0xd56325) */
void FUN_00d52460()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5949070) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0x9, 0x0, Name("fogColor", false), noTypeName(), 0x68);
        fields.push(field);
        field.set(0x9, 0x0, Name("lightingSunColor", false), noTypeName(), 0xa0);
        fields.push(field);
        field.set(0x9, 0x0, Name("renderingSunColor", false), noTypeName(), 0xa8);
        fields.push(field);
        field.set(0x4, 0x0, Name("sunOcclusion", false), noTypeName(), 0x144);
        fields.push(field);
        field.set(0x4, 0x0, Name("sunSize", false), noTypeName(), 0x148);
        fields.push(field);
        field.set(0x4, 0x0, Name("sunLightRange", false), noTypeName(), 0x150);
        fields.push(field);
        field.set(0x4, 0x0, Name("sunLightGradationLength", false), noTypeName(), 0x14c);
        fields.push(field);
        field.set(0x4, 0x0, Name("sunLightColorScale", false), noTypeName(), 0x154);
        fields.push(field);
        field.set(0x7, 0x20, Name("sunLightDirection", false), noTypeName(), 0xb0);
        fields.push(field);
        field.set(0xc, 0x0, Name("heightmap", false), textureName(), 0x28);
        fields.push(field);
        field.set(0xc, 0x0, Name("baseNormal", false), textureName(), 0x30);
        fields.push(field);
        field.set(0xc, 0x0, Name("volumeSmokeNormal", false), textureName(), 0x38);
        fields.push(field);
        field.set(0xc, 0x0, Name("rimNormal", false), textureName(), 0x40);
        fields.push(field);
        field.set(0xc, 0x0, Name("crumpleMask", false), textureName(), 0x48);
        fields.push(field);
        field.set(0xc, 0x0, Name("distort", false), textureName(), 0x50);
        fields.push(field);
        field.set(0xc, 0x0, Name("background", false), textureName(), 0x58);
        fields.push(field);
        field.set(0xc, 0x0, Name("cloudIncidenceRamp", false), textureName(), 0x60);
        fields.push(field);
        field.set(0x0, 0x0, Name("newSkyBoxEnabled", false), noTypeName(), 0xd0);
        fields.push(field);
        field.set(0x5, 0x0, Name("distortUvSpeed", false), noTypeName(), 0xd4);
        fields.push(field);
        field.set(0x5, 0x0, Name("crumpleUvSpeed", false), noTypeName(), 0xdc);
        fields.push(field);
        field.set(0x5, 0x0, Name("heightMapUvSpeed", false), noTypeName(), 0xe4);
        fields.push(field);
        field.set(0x5, 0x0, Name("rimNormalUvSpeed", false), noTypeName(), 0xec);
        fields.push(field);
        field.set(0x5, 0x0, Name("baseNormalUvSpeed", false), noTypeName(), 0xf4);
        fields.push(field);
        field.set(0x5, 0x0, Name("smokeNormalUvSpeed", false), noTypeName(), 0xfc);
        fields.push(field);
        field.set(0x4, 0x0, Name("cloudAmount", false), noTypeName(), 0x104);
        fields.push(field);
        field.set(0x4, 0x0, Name("cloudGradOffset", false), noTypeName(), 0x108);
        fields.push(field);
        field.set(0x4, 0x0, Name("colorOffset", false), noTypeName(), 0x10c);
        fields.push(field);
        field.set(0x4, 0x0, Name("colorLowerLimit", false), noTypeName(), 0x110);
        fields.push(field);
        field.set(0x5, 0x0, Name("tiling", false), noTypeName(), 0x114);
        fields.push(field);
        field.set(0x5, 0x0, Name("detailTiling", false), noTypeName(), 0x11c);
        fields.push(field);
        field.set(0x4, 0x0, Name("bumpScale", false), noTypeName(), 0x124);
        fields.push(field);
        field.set(0x4, 0x0, Name("detailBumpScale", false), noTypeName(), 0x128);
        fields.push(field);
        field.set(0x4, 0x0, Name("speed", false), noTypeName(), 0x134);
        fields.push(field);
        field.set(0x4, 0x0, Name("scaleForFog", false), noTypeName(), 0x130);
        fields.push(field);
        field.set(0x4, 0x0, Name("backgroundTextureOpacity", false), noTypeName(), 0x138);
        fields.push(field);
        field.set(0x4, 0x0, Name("backgroundTextureUOffset", false), noTypeName(), 0x13c);
        fields.push(field);
        field.set(0x4, 0x0, Name("cloudOpacity", false), noTypeName(), 0x140);
        fields.push(field);
        field.set(0x7, 0x3, Name("uvOffset0", false), noTypeName(), 0x70);
        fields.push(field);
        field.set(0x7, 0x3, Name("uvOffset1", false), noTypeName(), 0x80);
        fields.push(field);
        field.set(0x7, 0x3, Name("uvOffset2", false), noTypeName(), 0x90);
        fields.push(field);
        fields.lock.unlock();
        D_5949070 = FUN_00cbb0e0(D_5945a38, skyBoxSettingsName(), D_5949950[0].index, 0x160,
                                 &fields, 0x100, FUN_00d52160, FUN_00d52450, 0, 0);
    }
    D_16dc090 = saved;
}
