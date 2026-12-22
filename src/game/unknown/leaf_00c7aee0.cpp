/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016c7020.h"
#include "tlg_game_object016c72e0.h"
#include "tlg_game_object016c73a8.h"
#include "tlg_game_object016c73f0.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_record002033c0.h"

/* derived names: the creator and the deleter the registration hands the
 * registry (leaf_00c7ad80.cpp, leaf_00c7aed0.cpp),
 * and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_00c7ad80(void *, const Name &name);
void FUN_00c7aed0(Object00cb65f0 *object);
Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, Array05943280<Record002033c0> *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* derived names: the object the registration hands the registry as its ninth argument: D_17ac790,
 * an 8-byte object: its vptr 0x16b8790 alone; its class is not modelled here, so it is declared and its address passed */
class Object016b8780;
extern Object016b8780 D_17ac790;

/* the registered type of Light */
extern Type00503fb0 *D_593a6c0;

/* derived names: guarded name statics (0x57c9dc8 (guard 0x57c9dc0), 0x581fa70 (guard 0x581fa68), 0x5938360 (guard 0x5938358), 0x593a8a0 (guard 0x593a898), 0x57cf300 (guard 0x57cf2f8), 0x57ca868 (guard 0x57ca860)), each registered with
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

inline const Name &projectorName() /* derived name */
{
    static Name D_5938360("Projector", false);
    return D_5938360;
}

inline const Name &boundingVolumeName() /* derived name */
{
    static Name D_593a8a0("BoundingVolume", false);
    return D_593a8a0;
}

inline const Name &lightName() /* derived name */
{
    static Name D_57cf300("Light", false);
    return D_57cf300;
}

inline const Name &entityName() /* derived name */
{
    static Name D_57ca868("Entity", false);
    return D_57ca868;
}

/* derived names: the named values of "type", "flags", "pointCapNum", "pointCapOp": guarded static tables (0x593a6d0, guard 0x593a6c8, vtable 0x16c73a8; 0x593a710, guard 0x593a708, vtable 0x16c7020; 0x593a838, guard 0x593a830, vtable 0x16c73f0; 0x593a870, guard 0x593a868, vtable 0x16c72e0; each registered
 * with its destructor through __cxa_atexit) */
inline Object016c73a8 &typeNames0593a6d0() /* derived name */
{
    static Object016c73a8 D_593a6d0;
    return D_593a6d0;
}

inline Object016c7020 &flagsNames0593a710() /* derived name */
{
    static Object016c7020 D_593a710;
    return D_593a710;
}

inline Object016c73f0 &pointCapNumNames0593a838() /* derived name */
{
    static Object016c73f0 D_593a838;
    return D_593a838;
}

inline Object016c72e0 &pointCapOpNames0593a870() /* derived name */
{
    static Object016c72e0 D_593a870;
    return D_593a870;
}

/* derived names: the registration of the class "Light" under "Entity" (0x3e0 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0): its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "type" at +0x23c (kind 0x0, flags 0x0, on the table typeNames); "flags" at +0x240 (kind 0x1, flags 0x0, on the table flagsNames); "priority" at +0x244 (kind 0x0, flags 0x0); "color" at +0x248 (kind 0x9, flags 0x0); "backlightIntensity" at +0x250 (kind 0x4, flags 0x0); "specularIntensity" at +0x254 (kind 0x4, flags 0x0); "attenRadius" at +0x258 (kind 0x4, flags 0x0); "attenRadiusMin" at +0x25c (kind 0x4, flags 0x0); "attenMultiplier" at +0x260 (kind 0x4, flags 0x0); "pointCapNum" at +0x278 (kind 0x0, flags 0x0, on the table pointCapNumNames); "pointCapOp" at +0x27c (kind 0x0, flags 0x0, on the table pointCapOpNames); "pointCapRotation" at +0x280 (kind 0x7, flags 0x20); "pointCapLength" at +0x2a0 (kind 0x7, flags 0x0); "pointCapRotation2" at +0x2b0 (kind 0x7, flags 0x20); "pointCapLength2" at +0x2d0 (kind 0x7, flags 0x0); "pointCapMinIntensity" at +0x2e0 (kind 0x4, flags 0x0); "shadowBias" at +0x264 (kind 0x4, flags 0x0); "spotTheta" at +0x26c (kind 0x4, flags 0x3); "spotPhi" at +0x270 (kind 0x4, flags 0x0); "spotPhiFalloff" at +0x274 (kind 0x4, flags 0x0); "shaftAttenRadius" at +0x2e4 (kind 0x4, flags 0x0); "shaftRootFalloff" at +0x2e8 (kind 0x4, flags 0x0); "shaftDirectionAtten" at +0x2ec (kind 0x4, flags 0x0); "shaftProximityAtten" at +0x2f0 (kind 0x4, flags 0x0); "shaftColor" at +0x2f4 (kind 0x9, flags 0x0); "shaftTexture" at +0x300 (kind 0xc, flags 0x0); "projector" at +0x398 (kind 0xc, flags 0x1); "texture" at +0x378 (kind 0xc, flags 0x0); "textures" at +0x380 (kind 0xc, flags 0x10000); "shadowVolume" at +0x3a0 (kind 0xc, flags 0x0); "sunIndex" at +0x3ac (kind 0x0, flags 0x0); "causticsMaskOffset" at +0x364 (kind 0x5, flags 0x0); "causticsMaskScale" at +0x36c (kind 0x4, flags 0x0); "distanceFade" at +0x370 (kind 0x5, flags 0x0); "spotLightShadowScale" at +0x3b0 (kind 0x4, flags 0x0); then the registry's entry (0xc7f243) */
void FUN_00c7aee0()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_593a6c0) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        Object016c73a8 &typeTable = typeNames0593a6d0();
        if (typeTable.size() == 0) {
            typeTable.add(Name("Point"), 0);
            typeTable.add(Name("Spot"), 1);
            typeTable.add(Name("Ambient"), 2);
            typeTable.add(Name("Sun"), 3);
        }
        Object016c7020 &flagsTable = flagsNames0593a710();
        if (flagsTable.size() == 0) {
            flagsTable.set(Name("Disable"), 0, 0, 0);
            flagsTable.set(Name("CastShadow"), 1, 0, 0);
            flagsTable.set(Name("DisableOnLoad"), 2, 0, 0);
            flagsTable.set(Name("CacheShadow"), 3, 0, 0);
            flagsTable.set(Name("GIBake_DirectLight"), 4, 0, 0);
            flagsTable.set(Name("LightShaft"), 5, 0, 0);
            flagsTable.set(Name("CausticsTexture"), 6, 0, 0);
            flagsTable.set(Name("CausticsDetail"), 7, 0, 0);
            flagsTable.set(Name("CausticsMask"), 8, 0, 0);
            flagsTable.set(Name("ProjectOnWater"), 9, 0, 0);
            flagsTable.set(Name("FakeSun"), 10, 0, 0);
            flagsTable.set(Name("ShadowCached"), 11, 2, 0);
            flagsTable.set(Name("CausticsDebug"), 12, 2, 0);
        }
        field.setNamed(0x0, 0x0, &typeTable, Name("type", false), 0x23c);
        fields.push(field);
        field.setNamed(0x1, 0x0, &flagsTable, Name("flags", false), 0x240);
        fields.push(field);
        field.set(0x0, 0x0, Name("priority", false), noTypeName(), 0x244);
        fields.push(field);
        field.set(0x9, 0x0, Name("color", false), noTypeName(), 0x248);
        fields.push(field);
        field.set(0x4, 0x0, Name("backlightIntensity", false), noTypeName(), 0x250);
        fields.push(field);
        field.set(0x4, 0x0, Name("specularIntensity", false), noTypeName(), 0x254);
        fields.push(field);
        field.set(0x4, 0x0, Name("attenRadius", false), noTypeName(), 0x258);
        fields.push(field);
        field.set(0x4, 0x0, Name("attenRadiusMin", false), noTypeName(), 0x25c);
        fields.push(field);
        field.set(0x4, 0x0, Name("attenMultiplier", false), noTypeName(), 0x260);
        fields.push(field);
        Object016c73f0 &pointCapNumTable = pointCapNumNames0593a838();
        if (pointCapNumTable.size() == 0) {
            pointCapNumTable.add(Name("None"), 0);
            pointCapNumTable.add(Name("1"), 1);
            pointCapNumTable.add(Name("2"), 2);
        }
        field.setNamed(0x0, 0x0, &pointCapNumTable, Name("pointCapNum", false), 0x278);
        fields.push(field);
        Object016c72e0 &pointCapOpTable = pointCapOpNames0593a870();
        if (pointCapOpTable.size() == 0) {
            pointCapOpTable.add(Name("And"), 0);
            pointCapOpTable.add(Name("Or"), 1);
        }
        field.setNamed(0x0, 0x0, &pointCapOpTable, Name("pointCapOp", false), 0x27c);
        fields.push(field);
        field.set(0x7, 0x20, Name("pointCapRotation", false), noTypeName(), 0x280);
        fields.push(field);
        field.set(0x7, 0x0, Name("pointCapLength", false), noTypeName(), 0x2a0);
        fields.push(field);
        field.set(0x7, 0x20, Name("pointCapRotation2", false), noTypeName(), 0x2b0);
        fields.push(field);
        field.set(0x7, 0x0, Name("pointCapLength2", false), noTypeName(), 0x2d0);
        fields.push(field);
        field.set(0x4, 0x0, Name("pointCapMinIntensity", false), noTypeName(), 0x2e0);
        fields.push(field);
        field.set(0x4, 0x0, Name("shadowBias", false), noTypeName(), 0x264);
        fields.push(field);
        field.set(0x4, 0x3, Name("spotTheta", false), noTypeName(), 0x26c);
        fields.push(field);
        field.set(0x4, 0x0, Name("spotPhi", false), noTypeName(), 0x270);
        fields.push(field);
        field.set(0x4, 0x0, Name("spotPhiFalloff", false), noTypeName(), 0x274);
        fields.push(field);
        field.set(0x4, 0x0, Name("shaftAttenRadius", false), noTypeName(), 0x2e4);
        fields.push(field);
        field.set(0x4, 0x0, Name("shaftRootFalloff", false), noTypeName(), 0x2e8);
        fields.push(field);
        field.set(0x4, 0x0, Name("shaftDirectionAtten", false), noTypeName(), 0x2ec);
        fields.push(field);
        field.set(0x4, 0x0, Name("shaftProximityAtten", false), noTypeName(), 0x2f0);
        fields.push(field);
        field.set(0x9, 0x0, Name("shaftColor", false), noTypeName(), 0x2f4);
        fields.push(field);
        field.set(0xc, 0x0, Name("shaftTexture", false), textureName(), 0x300);
        fields.push(field);
        field.set(0xc, 0x1, Name("projector", false), projectorName(), 0x398);
        fields.push(field);
        field.set(0xc, 0x0, Name("texture", false), textureName(), 0x378);
        fields.push(field);
        field.set(0xc, 0x10000, Name("textures", false), textureName(), 0x380);
        fields.push(field);
        field.set(0xc, 0x0, Name("shadowVolume", false), boundingVolumeName(), 0x3a0);
        fields.push(field);
        field.set(0x0, 0x0, Name("sunIndex", false), noTypeName(), 0x3ac);
        fields.push(field);
        field.set(0x5, 0x0, Name("causticsMaskOffset", false), noTypeName(), 0x364);
        fields.push(field);
        field.set(0x4, 0x0, Name("causticsMaskScale", false), noTypeName(), 0x36c);
        fields.push(field);
        field.set(0x5, 0x0, Name("distanceFade", false), noTypeName(), 0x370);
        fields.push(field);
        field.set(0x4, 0x0, Name("spotLightShadowScale", false), noTypeName(), 0x3b0);
        fields.push(field);
        fields.lock.unlock();
        D_593a6c0 = FUN_00cbb0e0(D_5945a38, lightName(), entityName().index, 0x3e0, &fields, 0x100,
                                 FUN_00c7ad80, FUN_00c7aed0, &D_17ac790, 0);
    }
    D_16dc090 = saved;
}
