/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_names05949950.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016c7020.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_record002033c0.h"

/* derived names: the creators and the deleters the registrations hand the registry
 * (leaf_00b20380.cpp, leaf_00b205c0.cpp, leaf_008ef190.cpp, leaf_008ef2e0.cpp, leaf_008ef2f0.cpp, leaf_008ef5b0.cpp, leaf_008ef5c0.cpp, leaf_008ef890.cpp, leaf_01392720.cpp, leaf_00b1fa60.cpp, leaf_00b1fbe0.cpp, leaf_00b1fda0.cpp, leaf_00900a40.cpp, leaf_00900b90.cpp, leaf_00b1f270.cpp, leaf_00b1f3d0.cpp, leaf_00901550.cpp, leaf_009012c0.cpp, leaf_009012d0.cpp, leaf_00901540.cpp, leaf_008f5760.cpp, leaf_008f5750.cpp, leaf_008f3b60.cpp, leaf_008f3d20.cpp),
 * and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_00b20380(void *, const Name &name);
void FUN_00b205c0(Object00cb65f0 *object);
Object016b9108 *FUN_008ef190(void *, const Name &name);
void FUN_008ef2e0(Object00cb65f0 *object);
Object016b9108 *FUN_008ef2f0(void *, const Name &name);
void FUN_008ef5b0(Object00cb65f0 *object);
Object016b9108 *FUN_008ef5c0(void *, const Name &name);
void FUN_008ef890(Object00cb65f0 *object);
Object016b9108 *FUN_00b1f8c0(void *, const Name &name);
void FUN_00b1fa60(Object00cb65f0 *object);
Object016b9108 *FUN_00b1fbe0(void *, const Name &name);
void FUN_00b1fda0(Object00cb65f0 *object);
Object016b9108 *FUN_00900a40(void *, const Name &name);
void FUN_00900b90(Object00cb65f0 *object);
Object016b9108 *FUN_00b1f270(void *, const Name &name);
void FUN_00b1f3d0(Object00cb65f0 *object);
Object016b9108 *FUN_009010e0(void *, const Name &name);
void FUN_009012c0(Object00cb65f0 *object);
Object016b9108 *FUN_009012d0(void *, const Name &name);
void FUN_00901540(Object00cb65f0 *object);
Object016b9108 *FUN_008f55f0(void *, const Name &name);
void FUN_008f5750(Object00cb65f0 *object);
Object016b9108 *FUN_008f3b60(void *, const Name &name);
void FUN_008f3d20(Object00cb65f0 *object);
Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, Array05943280<Record002033c0> *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* derived names: the object the registration of CustomWaterModifier hands the registry as its ninth argument: D_17ac720,
 * an 8-byte object: its vptr 0x16b5480 alone; its class is not modelled here, so it is declared and its address passed */
class Object016b5470;
extern Object016b5470 D_17ac720;

/* derived names: the object the registration of CustomWaterTarget hands the registry as its ninth argument: D_17ac680,
 * an 8-byte object: its vptr 0x16b0750 alone; its class is not modelled here, so it is declared and its address passed */
class Object016b0740;
extern Object016b0740 D_17ac680;

/* derived names: the object the registration of UVScroller hands the registry as its ninth argument: D_17ac690,
 * an 8-byte object: its vptr 0x16b09e8 alone; its class is not modelled here, so it is declared and its address passed */
class Object016b09d8;
extern Object016b09d8 D_17ac690;

/* derived names: the object the registration of WetModifier hands the registry as its ninth argument: D_17ac698,
 * an 8-byte object: its vptr 0x16cc418 alone; its class is not modelled here, so it is declared and its address passed */
class Object016cc408;
extern Object016cc408 D_17ac698;

/* derived names: the object the registration of DarkDome hands the registry as its ninth argument: D_17ac688,
 * an 8-byte object: its vptr 0x16b0930 alone; its class is not modelled here, so it is declared and its address passed */
class Object016b0920;
extern Object016b0920 D_17ac688;

/* the registered types of CustomWaterModifier, CustomWaterTarget, CustomWaterInteractionLayer, CustomWaterCameraForwardInteraction, CustomParamCounter, CustomWaterCausticsParam, UVScroller, CondorModifier, WetModifierGroup, WetModifier, DarkDomeGroup, DarkDome */
extern Type00503fb0 *D_5832e08; /* derived name */
extern Type00503fb0 *D_581fa40; /* derived name */
extern Type00503fb0 *D_581fa48; /* derived name */
extern Type00503fb0 *D_581fa50; /* derived name */
extern Type00503fb0 *D_5832dd8; /* derived name */
extern Type00503fb0 *D_5832df0; /* derived name */
extern Type00503fb0 *D_581fc40; /* derived name */
extern Type00503fb0 *D_5832dc0; /* derived name */
extern Type00503fb0 *D_581fc58; /* derived name */
extern Type00503fb0 *D_581fc60; /* derived name */
extern Type00503fb0 *D_581fad0; /* derived name */
extern Type00503fb0 *D_581fac8; /* derived name */

/* derived names: guarded name statics (0x57c9dc8 (guard 0x57c9dc0), 0x57cf300 (guard 0x57cf2f8), 0x5832e00 (guard 0x5832df8), 0x581fa60 (guard 0x581fa58), 0x581fc18 (guard 0x581fc10), 0x581fa70 (guard 0x581fa68), 0x581fa80 (guard 0x581fa78), 0x581fa90 (guard 0x581fa88), 0x581faa0 (guard 0x581fa98), 0x581fab0 (guard 0x581faa8), 0x57ce7a8 (guard 0x57ce7a0), 0x5832de8 (guard 0x5832de0), 0x581fc50 (guard 0x581fc48), 0x5832dd0 (guard 0x5832dc8), 0x581fc70 (guard 0x581fc68), 0x581fc38 (guard 0x581fc30), 0x581fda8 (guard 0x581fda0), 0x581fc28 (guard 0x581fc20), 0x57ca528 (guard 0x57ca520), 0x581fc08 (guard 0x581fc00)), each registered with
 * Name's destructor 0x1331800 */
inline const Name &noTypeName() /* derived name */
{
    static Name D_57c9dc8;
    return D_57c9dc8;
}

inline const Name &lightName() /* derived name */
{
    static Name D_57cf300("Light", false);
    return D_57cf300;
}

inline const Name &customWaterCausticsParamName() /* derived name */
{
    static Name D_5832e00("CustomWaterCausticsParam", false);
    return D_5832e00;
}

inline const Name &customWaterModifierName() /* derived name */
{
    static Name D_581fa60("CustomWaterModifier", false);
    return D_581fa60;
}

inline const Name &modifierName() /* derived name */
{
    static Name D_581fc18("Modifier", false);
    return D_581fc18;
}

inline const Name &textureName() /* derived name */
{
    static Name D_581fa70("Texture", false);
    return D_581fa70;
}

inline const Name &customWaterTargetName() /* derived name */
{
    static Name D_581fa80("CustomWaterTarget", false);
    return D_581fa80;
}

inline const Name &modifierTargetName() /* derived name */
{
    static Name D_581fa90("ModifierTarget", false);
    return D_581fa90;
}

inline const Name &customWaterInteractionLayerName() /* derived name */
{
    static Name D_581faa0("CustomWaterInteractionLayer", false);
    return D_581faa0;
}

inline const Name &customWaterCameraForwardInteractionName() /* derived name */
{
    static Name D_581fab0("CustomWaterCameraForwardInteraction", false);
    return D_581fab0;
}

inline const Name &materialDefinitionName() /* derived name */
{
    static Name D_57ce7a8("MaterialDefinition", false);
    return D_57ce7a8;
}

inline const Name &customParamCounterName() /* derived name */
{
    static Name D_5832de8("CustomParamCounter", false);
    return D_5832de8;
}

inline const Name &uVScrollerName() /* derived name */
{
    static Name D_581fc50("UVScroller", false);
    return D_581fc50;
}

inline const Name &condorModifierName() /* derived name */
{
    static Name D_5832dd0("CondorModifier", false);
    return D_5832dd0;
}

inline const Name &wetModifierGroupName() /* derived name */
{
    static Name D_581fc70("WetModifierGroup", false);
    return D_581fc70;
}

inline const Name &modifierGroupName() /* derived name */
{
    static Name D_581fc38("ModifierGroup", false);
    return D_581fc38;
}

inline const Name &wetModifierName() /* derived name */
{
    static Name D_581fda8("WetModifier", false);
    return D_581fda8;
}

inline const Name &darkDomeGroupName() /* derived name */
{
    static Name D_581fc28("DarkDomeGroup", false);
    return D_581fc28;
}

inline const Name &streamBufferName() /* derived name */
{
    static Name D_57ca528("StreamBuffer", false);
    return D_57ca528;
}

inline const Name &darkDomeName() /* derived name */
{
    static Name D_581fc08("DarkDome", false);
    return D_581fc08;
}

/* derived names: the named values of "flags", "flags": guarded static tables (0x581fc80, guard 0x581fc78, vtable 0x16c7020; 0x581fae0, guard 0x581fad8, vtable 0x16c7020; each registered
 * with its destructor through __cxa_atexit) */
inline Object016c7020 &flagsNames0581fc80() /* derived name */
{
    static Object016c7020 D_581fc80;
    return D_581fc80;
}

inline Object016c7020 &flagsNames0581fae0() /* derived name */
{
    static Object016c7020 D_581fae0;
    return D_581fae0;
}

/* derived names: the registration of the class "CustomWaterModifier" under "Modifier" (0x110 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0):its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "tessellation" at +0x60 (kind 0x5, flags 0x0); "gridSpace" at +0x68 (kind 0x4, flags 0x0); "speed" at +0x6c (kind 0x4, flags 0x0); "viscosity" at +0x70 (kind 0x4, flags 0x0); "maxSlope" at +0x74 (kind 0x4, flags 0x0); "dampingRate" at +0x78 (kind 0x4, flags 0x0); "inWallDampingRate" at +0x7c (kind 0x4, flags 0x0); "reflectionWallBias" at +0x80 (kind 0x4, flags 0x0); "randomForce" at +0x84 (kind 0x5, flags 0x0); "randomForceFreq" at +0x94 (kind 0x4, flags 0x0); "randomNoiseStamp" at +0x8c (kind 0x5, flags 0x0); "noiseSmoothness" at +0x98 (kind 0x4, flags 0x0); "noiseAttenuation" at +0x9c (kind 0x4, flags 0x0); "warmupFrames" at +0xa0 (kind 0x4, flags 0x0); "boundaryFlag" at +0xa4 (kind 0x0, flags 0x0); "refractLights" at +0xc0 (kind 0xc, flags 0x10004); "reflectLights" at +0xd8 (kind 0xc, flags 0x10004); "refractParams" at +0xf0 (kind 0xc, flags 0x0); "reflectParams" at +0xf8 (kind 0xc, flags 0x0); then the registry's entry (0x8f8168) */
inline void registerCustomWaterModifier()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5832e08) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0x5, 0x0, Name("tessellation", false), noTypeName(), 0x60);
        fields.push(field);
        field.set(0x4, 0x0, Name("gridSpace", false), noTypeName(), 0x68);
        fields.push(field);
        field.set(0x4, 0x0, Name("speed", false), noTypeName(), 0x6c);
        fields.push(field);
        field.set(0x4, 0x0, Name("viscosity", false), noTypeName(), 0x70);
        fields.push(field);
        field.set(0x4, 0x0, Name("maxSlope", false), noTypeName(), 0x74);
        fields.push(field);
        field.set(0x4, 0x0, Name("dampingRate", false), noTypeName(), 0x78);
        fields.push(field);
        field.set(0x4, 0x0, Name("inWallDampingRate", false), noTypeName(), 0x7c);
        fields.push(field);
        field.set(0x4, 0x0, Name("reflectionWallBias", false), noTypeName(), 0x80);
        fields.push(field);
        field.set(0x5, 0x0, Name("randomForce", false), noTypeName(), 0x84);
        fields.push(field);
        field.set(0x4, 0x0, Name("randomForceFreq", false), noTypeName(), 0x94);
        fields.push(field);
        field.set(0x5, 0x0, Name("randomNoiseStamp", false), noTypeName(), 0x8c);
        fields.push(field);
        field.set(0x4, 0x0, Name("noiseSmoothness", false), noTypeName(), 0x98);
        fields.push(field);
        field.set(0x4, 0x0, Name("noiseAttenuation", false), noTypeName(), 0x9c);
        fields.push(field);
        field.set(0x4, 0x0, Name("warmupFrames", false), noTypeName(), 0xa0);
        fields.push(field);
        field.set(0x0, 0x0, Name("boundaryFlag", false), noTypeName(), 0xa4);
        fields.push(field);
        field.set(0xc, 0x10004, Name("refractLights", false), lightName(), 0xc0);
        fields.push(field);
        field.set(0xc, 0x10004, Name("reflectLights", false), lightName(), 0xd8);
        fields.push(field);
        field.set(0xc, 0x0, Name("refractParams", false), customWaterCausticsParamName(), 0xf0);
        fields.push(field);
        field.set(0xc, 0x0, Name("reflectParams", false), customWaterCausticsParamName(), 0xf8);
        fields.push(field);
        fields.lock.unlock();
        D_5832e08 = FUN_00cbb0e0(D_5945a38, customWaterModifierName(), modifierName().index, 0x110,
                                 &fields, 0x100, FUN_00b20380, FUN_00b205c0, &D_17ac720, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "CustomWaterTarget" under "ModifierTarget" (0x100 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0):its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "modifier" at +0x40 (kind 0xc, flags 0x4); "textureModifier" at +0x48 (kind 0xc, flags 0x4); "maxSimHeight" at +0xc4 (kind 0x4, flags 0x13); "maxBaseHeight" at +0xc8 (kind 0x4, flags 0x13); "areaSize" at +0xa0 (kind 0x5, flags 0x13); "areaOffset" at +0xa8 (kind 0x5, flags 0x0); "depth" at +0xc0 (kind 0x4, flags 0x0); "applyForce" at +0xb0 (kind 0x5, flags 0x0); "baseHeightTexture" at +0xf0 (kind 0xc, flags 0x13); "wallHeightTexture" at +0xf8 (kind 0xc, flags 0x10); "baseHeightsWidth" at +0xe8 (kind 0x1, flags 0x200); "baseHeightsHeight" at +0xec (kind 0x1, flags 0x200); "baseHeightsData" at +0xd0 (kind 0x4, flags 0x10200); then the registry's entry (0x8f9914) */
inline void registerCustomWaterTarget()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_581fa40) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0xc, 0x4, Name("modifier", false), customWaterModifierName(), 0x40);
        fields.push(field);
        field.set(0xc, 0x4, Name("textureModifier", false), customWaterModifierName(), 0x48);
        fields.push(field);
        field.set(0x4, 0x13, Name("maxSimHeight", false), noTypeName(), 0xc4);
        fields.push(field);
        field.set(0x4, 0x13, Name("maxBaseHeight", false), noTypeName(), 0xc8);
        fields.push(field);
        field.set(0x5, 0x13, Name("areaSize", false), noTypeName(), 0xa0);
        fields.push(field);
        field.set(0x5, 0x0, Name("areaOffset", false), noTypeName(), 0xa8);
        fields.push(field);
        field.set(0x4, 0x0, Name("depth", false), noTypeName(), 0xc0);
        fields.push(field);
        field.set(0x5, 0x0, Name("applyForce", false), noTypeName(), 0xb0);
        fields.push(field);
        field.set(0xc, 0x13, Name("baseHeightTexture", false), textureName(), 0xf0);
        fields.push(field);
        field.set(0xc, 0x10, Name("wallHeightTexture", false), textureName(), 0xf8);
        fields.push(field);
        field.set(0x1, 0x200, Name("baseHeightsWidth", false), noTypeName(), 0xe8);
        fields.push(field);
        field.set(0x1, 0x200, Name("baseHeightsHeight", false), noTypeName(), 0xec);
        fields.push(field);
        field.set(0x4, 0x10200, Name("baseHeightsData", false), noTypeName(), 0xd0);
        fields.push(field);
        fields.lock.unlock();
        D_581fa40 = FUN_00cbb0e0(D_5945a38, customWaterTargetName(), modifierTargetName().index,
                                 0x100, &fields, 0x100, FUN_008ef190, FUN_008ef2e0, &D_17ac680, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "CustomWaterInteractionLayer" under "CustomWaterModifier" (0x140 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0):its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "areaSize" at +0x130 (kind 0x5, flags 0x13); "applyForce" at +0x138 (kind 0x4, flags 0x0); "areaPosition" at +0x110 (kind 0x7, flags 0x13); then the registry's entry (0x8fa149) */
inline void registerCustomWaterInteractionLayer()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_581fa48) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0x5, 0x13, Name("areaSize", false), noTypeName(), 0x130);
        fields.push(field);
        field.set(0x4, 0x0, Name("applyForce", false), noTypeName(), 0x138);
        fields.push(field);
        field.set(0x7, 0x13, Name("areaPosition", false), noTypeName(), 0x110);
        fields.push(field);
        fields.lock.unlock();
        D_581fa48 = FUN_00cbb0e0(D_5945a38, customWaterInteractionLayerName(),
                                 customWaterModifierName().index, 0x140, &fields, 0x100,
                                 FUN_008ef2f0, FUN_008ef5b0, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "CustomWaterCameraForwardInteraction" under "CustomWaterInteractionLayer" (0x140 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0):its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "offset" at +0x13c (kind 0x4, flags 0x0); then the registry's entry (0x8fa689) */
inline void registerCustomWaterCameraForwardInteraction()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_581fa50) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0x4, 0x0, Name("offset", false), noTypeName(), 0x13c);
        fields.push(field);
        fields.lock.unlock();
        D_581fa50 = FUN_00cbb0e0(D_5945a38, customWaterCameraForwardInteractionName(),
                                 customWaterInteractionLayerName().index, 0x140, &fields, 0x100,
                                 FUN_008ef5c0, FUN_008ef890, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "CustomParamCounter" under "Modifier" (0x80 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0):its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "materials" at +0x58 (kind 0xc, flags 0x10014); "paramIndex" at +0x70 (kind 0x1, flags 0x0); "speed" at +0x74 (kind 0x4, flags 0x0); "valueRange" at +0x78 (kind 0x5, flags 0x0); then the registry's entry (0x8fb06f) */
inline void registerCustomParamCounter()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5832dd8) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0xc, 0x10014, Name("materials", false), materialDefinitionName(), 0x58);
        fields.push(field);
        field.set(0x1, 0x0, Name("paramIndex", false), noTypeName(), 0x70);
        fields.push(field);
        field.set(0x4, 0x0, Name("speed", false), noTypeName(), 0x74);
        fields.push(field);
        field.set(0x5, 0x0, Name("valueRange", false), noTypeName(), 0x78);
        fields.push(field);
        fields.lock.unlock();
        D_5832dd8 = FUN_00cbb0e0(D_5945a38, customParamCounterName(), modifierName().index, 0x80,
                                 &fields, 0x100, FUN_00b1f8c0, FUN_00b1fa60, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "CustomWaterCausticsParam" under "Object", the first of the names at 0x5949950 (0x88 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0):its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "causticsScale" at +0x24 (kind 0x4, flags 0x0); "causticsSpeed" at +0x28 (kind 0x4, flags 0x0); "causticsIntensity" at +0x2c (kind 0x4, flags 0x0); "causticsMultiplier" at +0x30 (kind 0x4, flags 0x0); "causticsDisplace" at +0x60 (kind 0xc, flags 0x0); "causticsDisplaceAmount" at +0x74 (kind 0x4, flags 0x0); "causticsDisplaceScale" at +0x68 (kind 0x4, flags 0x0); "causticsDisplaceVel" at +0x6c (kind 0x5, flags 0x0); "causticsAreaOffset" at +0x78 (kind 0x5, flags 0x0); "causticsAreaScale" at +0x80 (kind 0x4, flags 0x0); "causticsDetail0" at +0x40 (kind 0xc, flags 0x0); "causticsDetail0Scale" at +0x48 (kind 0x4, flags 0x0); "causticsDetail0Vel" at +0x4c (kind 0x5, flags 0x0); "causticsDetail1Scale" at +0x54 (kind 0x4, flags 0x0); "causticsDetail1Vel" at +0x58 (kind 0x5, flags 0x0); "causticsFade" at +0x84 (kind 0x4, flags 0x0); "causticsOffset" at +0x34 (kind 0x5, flags 0x2); then the registry's entry (0x8fcd7b) */
inline void registerCustomWaterCausticsParam()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5832df0) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0x4, 0x0, Name("causticsScale", false), noTypeName(), 0x24);
        fields.push(field);
        field.set(0x4, 0x0, Name("causticsSpeed", false), noTypeName(), 0x28);
        fields.push(field);
        field.set(0x4, 0x0, Name("causticsIntensity", false), noTypeName(), 0x2c);
        fields.push(field);
        field.set(0x4, 0x0, Name("causticsMultiplier", false), noTypeName(), 0x30);
        fields.push(field);
        field.set(0xc, 0x0, Name("causticsDisplace", false), textureName(), 0x60);
        fields.push(field);
        field.set(0x4, 0x0, Name("causticsDisplaceAmount", false), noTypeName(), 0x74);
        fields.push(field);
        field.set(0x4, 0x0, Name("causticsDisplaceScale", false), noTypeName(), 0x68);
        fields.push(field);
        field.set(0x5, 0x0, Name("causticsDisplaceVel", false), noTypeName(), 0x6c);
        fields.push(field);
        field.set(0x5, 0x0, Name("causticsAreaOffset", false), noTypeName(), 0x78);
        fields.push(field);
        field.set(0x4, 0x0, Name("causticsAreaScale", false), noTypeName(), 0x80);
        fields.push(field);
        field.set(0xc, 0x0, Name("causticsDetail0", false), textureName(), 0x40);
        fields.push(field);
        field.set(0x4, 0x0, Name("causticsDetail0Scale", false), noTypeName(), 0x48);
        fields.push(field);
        field.set(0x5, 0x0, Name("causticsDetail0Vel", false), noTypeName(), 0x4c);
        fields.push(field);
        field.set(0x4, 0x0, Name("causticsDetail1Scale", false), noTypeName(), 0x54);
        fields.push(field);
        field.set(0x5, 0x0, Name("causticsDetail1Vel", false), noTypeName(), 0x58);
        fields.push(field);
        field.set(0x4, 0x0, Name("causticsFade", false), noTypeName(), 0x84);
        fields.push(field);
        field.set(0x5, 0x2, Name("causticsOffset", false), noTypeName(), 0x34);
        fields.push(field);
        fields.lock.unlock();
        D_5832df0 = FUN_00cbb0e0(D_5945a38, customWaterCausticsParamName(), D_5949950[0].index,
                                 0x88, &fields, 0x100, FUN_00b1fbe0, FUN_00b1fda0, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "UVScroller" under "Modifier" (0x68 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0):its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "material" at +0x58 (kind 0xc, flags 0x14); "velocity" at +0x60 (kind 0x5, flags 0x0); then the registry's entry (0x8fd456) */
inline void registerUVScroller()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_581fc40) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0xc, 0x14, Name("material", false), materialDefinitionName(), 0x58);
        fields.push(field);
        field.set(0x5, 0x0, Name("velocity", false), noTypeName(), 0x60);
        fields.push(field);
        fields.lock.unlock();
        D_581fc40 = FUN_00cbb0e0(D_5945a38, uVScrollerName(), modifierName().index, 0x68, &fields,
                                 0x100, FUN_00900a40, FUN_00900b90, &D_17ac690, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "CondorModifier" under "Modifier" (0x88 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0):its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "hardTailMaterial" at +0x58 (kind 0xc, flags 0x14); "hornMaterial" at +0x60 (kind 0xc, flags 0x14); "blinkVelocity" at +0x68 (kind 0x5, flags 0x0); "shockVelocity" at +0x70 (kind 0x5, flags 0x0); "ringVelocity" at +0x78 (kind 0x5, flags 0x0); "bluetoothVelocity" at +0x80 (kind 0x5, flags 0x0); then the registry's entry (0x8fe157) */
inline void registerCondorModifier()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5832dc0) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0xc, 0x14, Name("hardTailMaterial", false), materialDefinitionName(), 0x58);
        fields.push(field);
        field.set(0xc, 0x14, Name("hornMaterial", false), materialDefinitionName(), 0x60);
        fields.push(field);
        field.set(0x5, 0x0, Name("blinkVelocity", false), noTypeName(), 0x68);
        fields.push(field);
        field.set(0x5, 0x0, Name("shockVelocity", false), noTypeName(), 0x70);
        fields.push(field);
        field.set(0x5, 0x0, Name("ringVelocity", false), noTypeName(), 0x78);
        fields.push(field);
        field.set(0x5, 0x0, Name("bluetoothVelocity", false), noTypeName(), 0x80);
        fields.push(field);
        fields.lock.unlock();
        D_5832dc0 = FUN_00cbb0e0(D_5945a38, condorModifierName(), modifierName().index, 0x88,
                                 &fields, 0x100, FUN_00b1f270, FUN_00b1f3d0, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "WetModifierGroup" under "ModifierGroup" (0xd0 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0): no fields; the local array locked and unlocked, then the registry's entry (0x8fe525) */
inline void registerWetModifierGroup()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_581fc58) {
        Array01343a80<Record002033c0> fields;
        fields.lock.lock();
        fields.lock.unlock();
        D_581fc58 = FUN_00cbb0e0(D_5945a38, wetModifierGroupName(), modifierGroupName().index, 0xd0,
                                 &fields, 0x100, FUN_009010e0, FUN_009012c0, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "WetModifier" under "Modifier" (0x260 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0):its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "flags" at +0x1b8 (kind 0x1, flags 0x0, on the table flagsNames); "fadeLength" at +0x1bc (kind 0x4, flags 0x0); "fadeLerp" at +0x1c0 (kind 0x4, flags 0x0); "fadeOffset" at +0x1c4 (kind 0x4, flags 0x0); "drySpeed" at +0x1c8 (kind 0x5, flags 0x0); "watchMotion" at +0x1d0 (kind 0x0, flags 0x0); "paintColor" at +0x254 (kind 0x9, flags 0x0); then the registry's entry (0x8ff4ef) */
inline void registerWetModifier()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_581fc60) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        Object016c7020 &flagsTable = flagsNames0581fc80();
        if (flagsTable.size() == 0) {
            flagsTable.set(Name("Disabled"), 0, 0, 0);
            flagsTable.set(Name("Paintable"), 1, 0, 0);
            flagsTable.set(Name("SaveResource"), 2, 2, 0);
        }
        field.setNamed(0x1, 0x0, &flagsTable, Name("flags", false), 0x1b8, 1);
        fields.push(field);
        field.set(0x4, 0x0, Name("fadeLength", false), noTypeName(), 0x1bc);
        fields.push(field);
        field.set(0x4, 0x0, Name("fadeLerp", false), noTypeName(), 0x1c0);
        fields.push(field);
        field.set(0x4, 0x0, Name("fadeOffset", false), noTypeName(), 0x1c4);
        fields.push(field);
        field.set(0x5, 0x0, Name("drySpeed", false), noTypeName(), 0x1c8);
        fields.push(field);
        field.set(0x0, 0x0, Name("watchMotion", false), noTypeName(), 0x1d0);
        fields.push(field);
        field.set(0x9, 0x0, Name("paintColor", false), noTypeName(), 0x254);
        fields.push(field);
        fields.lock.unlock();
        D_581fc60 = FUN_00cbb0e0(D_5945a38, wetModifierName(), modifierName().index, 0x260, &fields,
                                 0x100, FUN_009012d0, FUN_00901540, &D_17ac698, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "DarkDomeGroup" under "ModifierGroup" (0x78 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0): no fields; the local array locked and unlocked, then the registry's entry (0x8ff8c5) */
inline void registerDarkDomeGroup()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_581fad0) {
        Array01343a80<Record002033c0> fields;
        fields.lock.lock();
        fields.lock.unlock();
        D_581fad0 = FUN_00cbb0e0(D_5945a38, darkDomeGroupName(), modifierGroupName().index, 0x78,
                                 &fields, 0x100, FUN_008f55f0, FUN_008f5750, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "DarkDome" under "Modifier" (0x150 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0):its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "srcBuffer" at +0x60 (kind 0xc, flags 0x13); "dstBuffer" at +0x68 (kind 0xc, flags 0x3); "flags" at +0x54 (kind 0x1, flags 0x0, on the table flagsNames); then the registry's entry (0x9001ad) */
inline void registerDarkDome()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_581fac8) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0xc, 0x13, Name("srcBuffer", false), streamBufferName(), 0x60);
        fields.push(field);
        field.set(0xc, 0x3, Name("dstBuffer", false), streamBufferName(), 0x68);
        fields.push(field);
        Object016c7020 &flagsTable = flagsNames0581fae0();
        if (flagsTable.size() == 0)
            flagsTable.set(Name("ShowDebug"), 0, 2, 0);
        field.setNamed(0x1, 0x0, &flagsTable, Name("flags", false), 0x54);
        fields.push(field);
        fields.lock.unlock();
        D_581fac8 = FUN_00cbb0e0(D_5945a38, darkDomeName(), modifierName().index, 0x150, &fields,
                                 0x100, FUN_008f3b60, FUN_008f3d20, &D_17ac688, 0);
    }
    D_16dc090 = saved;
}

/* derived name: the registrations of "CustomWaterModifier" and "CustomWaterTarget" and "CustomWaterInteractionLayer" and "CustomWaterCameraForwardInteraction" and "CustomParamCounter" and "CustomWaterCausticsParam" and "UVScroller" and "CondorModifier" and "WetModifierGroup" and "WetModifier" and "DarkDomeGroup" and "DarkDome", in this order */
// NONMATCHING: not compiled in a mini: twelve registrations (gen5, round 2074C); the creators FUN_008ef2f0 and FUN_008ef5c0 (Object016b54b8, round 2072C lead) are not written
void FUN_008f61f0()
{
    registerCustomWaterModifier();
    registerCustomWaterTarget();
    registerCustomWaterInteractionLayer();
    registerCustomWaterCameraForwardInteraction();
    registerCustomParamCounter();
    registerCustomWaterCausticsParam();
    registerUVScroller();
    registerCondorModifier();
    registerWetModifierGroup();
    registerWetModifier();
    registerDarkDomeGroup();
    registerDarkDome();
}
