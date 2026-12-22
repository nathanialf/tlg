/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016c7020.h"
#include "tlg_game_object016c72e0.h"
#include "tlg_game_object016c74e0.h"
#include "tlg_game_object016cb078.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_record002033c0.h"

/* derived names: the creator and the deleter the registration hands the
 * registry (leaf_00c93ae0.cpp, leaf_00c93c30.cpp),
 * and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_00c93ae0(void *, const Name &name);
void FUN_00c93c30(Object00cb65f0 *object);
Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, Array05943280<Record002033c0> *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* derived names: the object the registration of MaterialDefinition hands the registry as its ninth argument: D_17ac7a8,
 * an 8-byte object: its vptr 0x16b8b38 alone; its class is not modelled here, so it is declared and its address passed */
class Object016b8b28;
extern Object016b8b28 D_17ac7a8;

/* the registered type of MaterialDefinition */
extern Type00503fb0 *D_593ab28;

/* derived names: guarded name statics (0x581fa70 (guard 0x581fa68), 0x57c9dc8 (guard 0x57c9dc0), 0x593ac90 (guard 0x593ac88), 0x5938598 (guard 0x5938590), 0x58216f8 (guard 0x58216f0), 0x57ce7a8 (guard 0x57ce7a0), 0x593a1c8 (guard 0x593a1c0)), each registered with
 * Name's destructor 0x1331800 */
inline const Name &textureName() /* derived name */
{
    static Name D_581fa70("Texture", false);
    return D_581fa70;
}

inline const Name &noTypeName() /* derived name */
{
    static Name D_57c9dc8;
    return D_57c9dc8;
}

inline const Name &materialDefinitionLayerName() /* derived name */
{
    static Name D_593ac90("MaterialDefinitionLayer", false);
    return D_593ac90;
}

inline const Name &customShaderName() /* derived name */
{
    static Name D_5938598("CustomShader", false);
    return D_5938598;
}

inline const Name &extraMaterialDataName() /* derived name */
{
    static Name D_58216f8("ExtraMaterialData", false);
    return D_58216f8;
}

inline const Name &materialDefinitionName() /* derived name */
{
    static Name D_57ce7a8("MaterialDefinition", false);
    return D_57ce7a8;
}

inline const Name &renderResourceName() /* derived name */
{
    static Name D_593a1c8("RenderResource", false);
    return D_593a1c8;
}

/* derived names: the named values of "uvSelect", "detailUvSelect", "blendType", "renderPass", "materialFlags", "twoSidedFlip", "extStreamFlags", "customTextureUsage": guarded static tables (0x593aca0, guard 0x593ac98, vtable 0x16c72e0; 0x593acd0, guard 0x593acc8, vtable 0x16c72e0; 0x593ad00, guard 0x593acf8, vtable 0x16cb078; 0x593ad50, guard 0x593ad48, vtable 0x16c74e0; 0x593ad98, guard 0x593ad90, vtable 0x16c7020; 0x593aec0, guard 0x593aeb8, vtable 0x16c72e0; 0x593aef0, guard 0x593aee8, vtable 0x16c7020; 0x593b018, guard 0x593b010, vtable 0x16c7020; each registered
 * with its destructor through __cxa_atexit) */
inline Object016c72e0 &uvSelectNames0593aca0() /* derived name */
{
    static Object016c72e0 D_593aca0;
    return D_593aca0;
}

inline Object016c72e0 &detailUvSelectNames0593acd0() /* derived name */
{
    static Object016c72e0 D_593acd0;
    return D_593acd0;
}

inline Object016cb078 &blendTypeNames0593ad00() /* derived name */
{
    static Object016cb078 D_593ad00;
    return D_593ad00;
}

inline Object016c74e0 &renderPassNames0593ad50() /* derived name */
{
    static Object016c74e0 D_593ad50;
    return D_593ad50;
}

inline Object016c7020 &materialFlagsNames0593ad98() /* derived name */
{
    static Object016c7020 D_593ad98;
    return D_593ad98;
}

inline Object016c72e0 &twoSidedFlipNames0593aec0() /* derived name */
{
    static Object016c72e0 D_593aec0;
    return D_593aec0;
}

inline Object016c7020 &extStreamFlagsNames0593aef0() /* derived name */
{
    static Object016c7020 D_593aef0;
    return D_593aef0;
}

inline Object016c7020 &customTextureUsageNames0593b018() /* derived name */
{
    static Object016c7020 D_593b018;
    return D_593b018;
}

/* derived names: the registration of the class "MaterialDefinition" under "RenderResource" (0x1f0 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0):its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "albedo" at +0x50 (kind 0xc, flags 0x4); "normal" at +0x58 (kind 0xc, flags 0x4); "specular" at +0x60 (kind 0xc, flags 0x4); "roughness" at +0x68 (kind 0xc, flags 0x4); "emissive" at +0x70 (kind 0xc, flags 0x4); "backlight" at +0x78 (kind 0xc, flags 0x4); "detailNormal" at +0x80 (kind 0xc, flags 0x4); "detailMask" at +0x88 (kind 0xc, flags 0x4); "bloomMask" at +0x90 (kind 0xc, flags 0x4); "color" at +0x98 (kind 0x9, flags 0x0); "texTilePan" at +0xf0 (kind 0x7, flags 0x0); "uvSelect" at +0xd0 (kind 0x0, flags 0x0, on the table uvSelectNames); "specularIntensity" at +0xa0 (kind 0x4, flags 0x0); "roughnessScale" at +0xa4 (kind 0x4, flags 0x0); "bumpScale" at +0xa8 (kind 0x4, flags 0x0); "emissiveIntensity" at +0xac (kind 0x4, flags 0x0); "alphaThreshold" at +0xb0 (kind 0x4, flags 0x0); "refractionAmount" at +0xb4 (kind 0x4, flags 0x0); "refractionScale" at +0xb8 (kind 0x4, flags 0x0); "incidenceAngleRampIntensity" at +0xbc (kind 0x4, flags 0x0); "incidenceAngleMaxIntensity" at +0xc0 (kind 0x4, flags 0x0); "incidenceAngleRampRange" at +0xc4 (kind 0x4, flags 0x0); "incidenceAngleYupCutoff" at +0xc8 (kind 0x4, flags 0x0); "bloomIntensityOffset" at +0xcc (kind 0x4, flags 0x0); "detailTilePan" at +0x100 (kind 0x7, flags 0x0); "detailBumpScale" at +0x150 (kind 0x4, flags 0x0); "detailUvSelect" at +0x154 (kind 0x0, flags 0x0, on the table detailUvSelectNames); "uvScrollSpeed" at +0x130 (kind 0x7, flags 0x0); "uvScrollSnap" at +0x140 (kind 0x7, flags 0x0); "blendType" at +0x158 (kind 0x0, flags 0x0, on the table blendTypeNames); "renderPass" at +0x15c (kind 0x0, flags 0x0, on the table renderPassNames); "renderPriority" at +0x160 (kind 0x1, flags 0x0); "materialFlags" at +0xd4 (kind 0x1, flags 0x0, on the table materialFlagsNames); "parallax" at +0xe0 (kind 0x5, flags 0x0); "twoSidedFlip" at +0xdc (kind 0x0, flags 0x0, on the table twoSidedFlipNames); "extStreamFlags" at +0xd8 (kind 0x1, flags 0x0, on the table extStreamFlagsNames); "layer" at +0x40 (kind 0xc, flags 0x0); "shader" at +0x48 (kind 0xc, flags 0x14); "customParamArray" at +0x178 (kind 0x7, flags 0x10000); "customTextureArray" at +0x190 (kind 0xc, flags 0x10000); "customTextureUsage" at +0x170 (kind 0x1, flags 0x0, on the table customTextureUsageNames); "color2" at +0x1a8 (kind 0x9, flags 0x0); "wetSpecularIntensity" at +0x1c0 (kind 0x4, flags 0x0); "wetRoughnessScale" at +0x1c4 (kind 0x4, flags 0x0); "wetBumpScale" at +0x1c8 (kind 0x4, flags 0x0); "color3" at +0x1b0 (kind 0x9, flags 0x0); "customDefinition" at +0x1bc (kind 0xa, flags 0x0); "connectedToBatch" at +0x1e4 (kind 0x0, flags 0x203); "extraData" at +0x1d8 (kind 0xc, flags 0x14); then the registry's entry (0xc99cf3) */
void FUN_00c93c40()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_593ab28) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0xc, 0x4, Name("albedo", false), textureName(), 0x50, 1);
        fields.push(field);
        field.set(0xc, 0x4, Name("normal", false), textureName(), 0x58, 1);
        fields.push(field);
        field.set(0xc, 0x4, Name("specular", false), textureName(), 0x60, 1);
        fields.push(field);
        field.set(0xc, 0x4, Name("roughness", false), textureName(), 0x68, 1);
        fields.push(field);
        field.set(0xc, 0x4, Name("emissive", false), textureName(), 0x70, 1);
        fields.push(field);
        field.set(0xc, 0x4, Name("backlight", false), textureName(), 0x78, 1);
        fields.push(field);
        field.set(0xc, 0x4, Name("detailNormal", false), textureName(), 0x80, 1);
        fields.push(field);
        field.set(0xc, 0x4, Name("detailMask", false), textureName(), 0x88, 1);
        fields.push(field);
        field.set(0xc, 0x4, Name("bloomMask", false), textureName(), 0x90, 1);
        fields.push(field);
        field.set(0x9, 0x0, Name("color", false), noTypeName(), 0x98);
        fields.push(field);
        field.set(0x7, 0x0, Name("texTilePan", false), noTypeName(), 0xf0);
        fields.push(field);
        Object016c72e0 &uvSelectTable = uvSelectNames0593aca0();
        if (uvSelectTable.size() == 0) {
            uvSelectTable.add(Name("UV0"), 0);
            uvSelectTable.add(Name("UV1"), 1);
        }
        field.setNamed(0x0, 0x0, &uvSelectTable, Name("uvSelect", false), 0xd0, 1);
        fields.push(field);
        field.set(0x4, 0x0, Name("specularIntensity", false), noTypeName(), 0xa0);
        fields.push(field);
        field.set(0x4, 0x0, Name("roughnessScale", false), noTypeName(), 0xa4);
        fields.push(field);
        field.set(0x4, 0x0, Name("bumpScale", false), noTypeName(), 0xa8);
        fields.push(field);
        field.set(0x4, 0x0, Name("emissiveIntensity", false), noTypeName(), 0xac);
        fields.push(field);
        field.set(0x4, 0x0, Name("alphaThreshold", false), noTypeName(), 0xb0);
        fields.push(field);
        field.set(0x4, 0x0, Name("refractionAmount", false), noTypeName(), 0xb4);
        fields.push(field);
        field.set(0x4, 0x0, Name("refractionScale", false), noTypeName(), 0xb8);
        fields.push(field);
        field.set(0x4, 0x0, Name("incidenceAngleRampIntensity", false), noTypeName(), 0xbc, 1);
        fields.push(field);
        field.set(0x4, 0x0, Name("incidenceAngleMaxIntensity", false), noTypeName(), 0xc0);
        fields.push(field);
        field.set(0x4, 0x0, Name("incidenceAngleRampRange", false), noTypeName(), 0xc4);
        fields.push(field);
        field.set(0x4, 0x0, Name("incidenceAngleYupCutoff", false), noTypeName(), 0xc8);
        fields.push(field);
        field.set(0x4, 0x0, Name("bloomIntensityOffset", false), noTypeName(), 0xcc);
        fields.push(field);
        field.set(0x7, 0x0, Name("detailTilePan", false), noTypeName(), 0x100);
        fields.push(field);
        field.set(0x4, 0x0, Name("detailBumpScale", false), noTypeName(), 0x150);
        fields.push(field);
        Object016c72e0 &detailUvSelectTable = detailUvSelectNames0593acd0();
        if (detailUvSelectTable.size() == 0) {
            detailUvSelectTable.add(Name("UV0"), 0);
            detailUvSelectTable.add(Name("UV1"), 1);
        }
        field.setNamed(0x0, 0x0, &detailUvSelectTable, Name("detailUvSelect", false), 0x154, 1);
        fields.push(field);
        field.set(0x7, 0x0, Name("uvScrollSpeed", false), noTypeName(), 0x130);
        fields.push(field);
        field.set(0x7, 0x0, Name("uvScrollSnap", false), noTypeName(), 0x140);
        fields.push(field);
        Object016cb078 &blendTypeTable = blendTypeNames0593ad00();
        if (blendTypeTable.size() == 0) {
            blendTypeTable.add(Name("None"), 0);
            blendTypeTable.add(Name("Normal"), 1);
            blendTypeTable.add(Name("Add"), 2);
            blendTypeTable.add(Name("Subtract"), 3);
            blendTypeTable.add(Name("Multiply"), 4);
            blendTypeTable.add(Name("Overlay"), 5);
        }
        field.setNamed(0x0, 0x0, &blendTypeTable, Name("blendType", false), 0x158, 1);
        fields.push(field);
        Object016c74e0 &renderPassTable = renderPassNames0593ad50();
        if (renderPassTable.size() == 0) {
            renderPassTable.add(Name("Deferred"), 0);
            renderPassTable.add(Name("Water"), 1);
            renderPassTable.add(Name("Forward"), 2);
            renderPassTable.add(Name("Transparent"), 3);
            renderPassTable.add(Name("Emissive"), 4);
        }
        field.setNamed(0x0, 0x0, &renderPassTable, Name("renderPass", false), 0x15c, 1);
        fields.push(field);
        field.set(0x1, 0x0, Name("renderPriority", false), noTypeName(), 0x160);
        fields.push(field);
        Object016c7020 &materialFlagsTable = materialFlagsNames0593ad98();
        if (materialFlagsTable.size() == 0) {
            materialFlagsTable.set(Name("AlphaTest"), 0, 0, 0);
            materialFlagsTable.set(Name("TwoSided"), 1, 0, 0);
            materialFlagsTable.set(Name("NoCull"), 2, 0, 0);
            materialFlagsTable.set(Name("NoCullInShadow"), 3, 0, 0);
            materialFlagsTable.set(Name("Dithering"), 4, 0, 0);
            materialFlagsTable.set(Name("TwoSidedBump"), 5, 0, 0);
            materialFlagsTable.set(Name("Parallax"), 6, 0, 0);
            materialFlagsTable.set(Name("MultiplyVertexColorAlbedo"), 7, 0, 0);
            materialFlagsTable.set(Name("CustomZPass"), 8, 0, 0);
            materialFlagsTable.set(Name("NotVisible"), 9, 0, 0);
            materialFlagsTable.set(Name("NoShadow"), 11, 0, 0);
            materialFlagsTable.set(Name("SysUvScroll"), 12, 0, 0);
            materialFlagsTable.set(Name("LODDithering"), 13, 0, 0);
        }
        field.setNamed(0x1, 0x0, &materialFlagsTable, Name("materialFlags", false), 0xd4, 1);
        fields.push(field);
        field.set(0x5, 0x0, Name("parallax", false), noTypeName(), 0xe0);
        fields.push(field);
        Object016c72e0 &twoSidedFlipTable = twoSidedFlipNames0593aec0();
        if (twoSidedFlipTable.size() == 0) {
            twoSidedFlipTable.add(Name("XYZ"), 0);
            twoSidedFlipTable.add(Name("XZ"), 1);
        }
        field.setNamed(0x0, 0x0, &twoSidedFlipTable, Name("twoSidedFlip", false), 0xdc, 1);
        fields.push(field);
        Object016c7020 &extStreamFlagsTable = extStreamFlagsNames0593aef0();
        if (extStreamFlagsTable.size() == 0) {
            extStreamFlagsTable.set(Name("Blur"), 0, 0, 0);
            extStreamFlagsTable.set(Name("Wet"), 1, 0, 0);
        }
        field.setNamed(0x1, 0x0, &extStreamFlagsTable, Name("extStreamFlags", false), 0xd8);
        fields.push(field);
        field.set(0xc, 0x0, Name("layer", false), materialDefinitionLayerName(), 0x40, 1);
        fields.push(field);
        field.set(0xc, 0x14, Name("shader", false), customShaderName(), 0x48, 1);
        fields.push(field);
        field.set(0x7, 0x10000, Name("customParamArray", false), noTypeName(), 0x178);
        fields.push(field);
        field.set(0xc, 0x10000, Name("customTextureArray", false), textureName(), 0x190);
        fields.push(field);
        Object016c7020 &customTextureUsageTable = customTextureUsageNames0593b018();
        if (customTextureUsageTable.size() == 0) {
            customTextureUsageTable.set(Name("TextureUsagePS"), 0, 0, 0);
            customTextureUsageTable.set(Name("TextureUsageVS"), 1, 0, 0);
        }
        field.setNamed(0x1, 0x0, &customTextureUsageTable, Name("customTextureUsage", false), 0x170,
                       1);
        fields.push(field);
        field.set(0x9, 0x0, Name("color2", false), noTypeName(), 0x1a8);
        fields.push(field);
        field.set(0x4, 0x0, Name("wetSpecularIntensity", false), noTypeName(), 0x1c0);
        fields.push(field);
        field.set(0x4, 0x0, Name("wetRoughnessScale", false), noTypeName(), 0x1c4);
        fields.push(field);
        field.set(0x4, 0x0, Name("wetBumpScale", false), noTypeName(), 0x1c8);
        fields.push(field);
        field.set(0x9, 0x0, Name("color3", false), noTypeName(), 0x1b0);
        fields.push(field);
        field.set(0xa, 0x0, Name("customDefinition", false), noTypeName(), 0x1bc, 1);
        fields.push(field);
        field.set(0x0, 0x203, Name("connectedToBatch", false), noTypeName(), 0x1e4, 1);
        fields.push(field);
        field.set(0xc, 0x14, Name("extraData", false), extraMaterialDataName(), 0x1d8, 1);
        fields.push(field);
        fields.lock.unlock();
        D_593ab28 = FUN_00cbb0e0(D_5945a38, materialDefinitionName(), renderResourceName().index,
                                 0x1f0, &fields, 0x100, FUN_00c93ae0, FUN_00c93c30, &D_17ac7a8, 8);
    }
    D_16dc090 = saved;
}
