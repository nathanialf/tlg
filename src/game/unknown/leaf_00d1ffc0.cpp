/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016c7020.h"
#include "tlg_game_object016c73a8.h"
#include "tlg_game_object016c74e0.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_record002033c0.h"

/* derived names: the creator and the deleter the registration hands the
 * registry when its caller gives none (leaf_00d1fe60.cpp, leaf_00d1ffa0.cpp),
 * and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_00d1fe60(void *, const Name &name);
void FUN_00d1ffa0(Object00cb65f0 *object);
Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, Array05943280<Record002033c0> *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* the registered type of RenderExt */
extern Type00503fb0 *D_5948180; /* derived name */

/* derived names: the object the registration hands the registry as its ninth argument (lea at
 * 0xd2329e): D_17ac830, its vptr 0x16ba1f8 (read at 0x17ac830), an 8-byte object: the next word,
 * 0x17ac838, is another such object's (lea at 0xc33bb6); no other reference in the text; its class
 * is not modelled here, so it is declared and its address passed */
class Object016ba1e8;
extern Object016ba1e8 D_17ac830;

/* derived names: guarded name statics (0x57c9dc8 (guard 0x57c9dc0), 0x593a578 (guard 0x593a570), 0x581fa90 (guard 0x581fa88), 0x593a300 (guard 0x593a2f8), 0x57ca528 (guard 0x57ca520), 0x5948190 (guard 0x5948188), 0x57fd1b0 (guard 0x57fd1a8), 0x581b920 (guard 0x581b918), 0x57ca3b8 (guard 0x57ca3b0)), each registered with Name's destructor 0x1331800 */
inline const Name &noTypeName() /* derived name */
{
    static Name D_57c9dc8;
    return D_57c9dc8;
}

inline const Name &geometryBufferName() /* derived name */
{
    static Name D_593a578("GeometryBuffer", false);
    return D_593a578;
}

inline const Name &modifierTargetName() /* derived name */
{
    static Name D_581fa90("ModifierTarget", false);
    return D_581fa90;
}

inline const Name &instanceBuffer2Name() /* derived name */
{
    static Name D_593a300("InstanceBuffer2", false);
    return D_593a300;
}

inline const Name &streamBufferName() /* derived name */
{
    static Name D_57ca528("StreamBuffer", false);
    return D_57ca528;
}

inline const Name &renderBatchName() /* derived name */
{
    static Name D_5948190("RenderBatch", false);
    return D_5948190;
}

inline const Name &objectArrayName() /* derived name */
{
    static Name D_57fd1b0("ObjectArray", false);
    return D_57fd1b0;
}

inline const Name &renderExtName() /* derived name */
{
    static Name D_581b920("RenderExt", false);
    return D_581b920;
}

inline const Name &entityExtName() /* derived name */
{
    static Name D_57ca3b8("EntityExt", false);
    return D_57ca3b8;
}

/* derived names: the named values of "layer", "renderableFlags", "decalId", "category": guarded static tables (0x59481b8, guard 0x59481b0, vtable 0x16c74e0; 0x5948200, guard 0x59481f8, vtable 0x16c7020; 0x5948328, guard 0x5948320, vtable 0x16c73a8; 0x5948368, guard 0x5948360, vtable 0x16c7020; each registered
 * with its destructor through __cxa_atexit) */
inline Object016c74e0 &layerNames059481b8() /* derived name */
{
    static Object016c74e0 D_59481b8;
    return D_59481b8;
}

inline Object016c7020 &renderableFlagsNames05948200() /* derived name */
{
    static Object016c7020 D_5948200;
    return D_5948200;
}

inline Object016c73a8 &decalIdNames05948328() /* derived name */
{
    static Object016c73a8 D_5948328;
    return D_5948328;
}

inline Object016c7020 &categoryNames05948368() /* derived name */
{
    static Object016c7020 D_5948368;
    return D_5948368;
}

/* derived names: the registration of the class "RenderExt" under "EntityExt" (0x100 bytes), once, on the heap
 * of the table's third owner (the thread's heap switched and put back in line, as FUN_00d457d0):
 * its fields, each set on one record and appended to a locked local array under the array's lock:
 * "shapeIndex" at +0x60 (kind 0x1, flags 0x1); "geometryBuf" at +0x80 (kind 0xc, flags 0x51);
 * "overrideGBuf" at +0x88 (kind 0xc, flags 0x12); "shadowGBuf" at +0x90 (kind 0xc, flags 0x10);
 * "modifierTarget" at +0x98 (kind 0xc); "instanceBuf2" at +0xa0 (kind 0xc); "indirectBuf" at +0xa8
 * (kind 0xc); "batches" at +0x68 (kind 0xc, flags 0x10000); "baseVertexIndex" at +0x50 (kind 0x1,
 * flags 0x41); "numVerts" at +0x58 (kind 0x1, flags 0x41); "baseElemIndex" at +0x54 (kind 0x1,
 * flags 0x41); "numElems" at +0x5c (kind 0x1, flags 0x41); "layer" at +0x48 (kind 0x0, on the table
 * layerNames); "renderableFlags" at +0x38 (kind 0x1, on the table renderableFlagsNames); "decalId"
 * at +0x40 (kind 0x0, on the table decalIdNames); "shadowBiasCanceller" at +0x64 (kind 0x4, flags
 * 0x2); "category" at +0x44 (kind 0x1, on the table categoryNames); "cascadeFlagSunIndexMask" at
 * +0xb0 (kind 0x1); "cascadeBatches" at +0xe0 (kind 0xc, flags 0x10000); "bboxMin" at +0xc0 (kind
 * 0x7, flags 0x41); "bboxMax" at +0xd0 (kind 0x7, flags 0x41); then the registry's entry (0xd232e5)
 * */
void FUN_00d1ffc0()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5948180) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        Object016c74e0 &layerTable = layerNames059481b8();
        if (layerTable.size() == 0) {
            layerTable.add(Name("Opaque"), 0);
            layerTable.add(Name("Decals"), 1);
            layerTable.add(Name("LightVolume"), 2);
            layerTable.add(Name("Fur"), 3);
            layerTable.add(Name("Water"), 4);
        }
        Object016c7020 &renderableFlagsTable = renderableFlagsNames05948200();
        if (renderableFlagsTable.size() == 0) {
            renderableFlagsTable.set(Name("NoRender"), 0, 2, 0);
            renderableFlagsTable.set(Name("ApplyTranslation"), 1, 2, 0);
            renderableFlagsTable.set(Name("ApplyRotation"), 2, 2, 0);
            renderableFlagsTable.set(Name("ApplyScale"), 3, 2, 0);
            renderableFlagsTable.set(Name("TransformDisable"), 4, 2, 0);
            renderableFlagsTable.set(Name("Wireframe"), 5, 2, 0);
            renderableFlagsTable.set(Name("DisableIndirectBuf"), 6, 2, 0);
            renderableFlagsTable.set(Name("DebugIcon"), 7, 2, 0);
            renderableFlagsTable.set(Name("Hidden"), 8, 0, 0);
            renderableFlagsTable.set(Name("NoShadowCast"), 9, 0, 0);
            renderableFlagsTable.set(Name("ShadowOnly"), 10, 0, 0);
            renderableFlagsTable.set(Name("GpuRayTarget"), 11, 0, 0);
            renderableFlagsTable.set(Name("2D"), 12, 0, 0);
            renderableFlagsTable.set(Name("2D_ForMenu"), 20, 0, 0);
            renderableFlagsTable.set(Name("LOD1"), 13, 0, 0);
            renderableFlagsTable.set(Name("ClosedSurface"), 14, 0, 0);
            renderableFlagsTable.set(Name("ForceSkinning"), 18, 0, 0);
            renderableFlagsTable.set(Name("NotWettable"), 19, 0, 0);
            renderableFlagsTable.set(Name("NoCascadeShadowCast"), 15, 1, 0);
            renderableFlagsTable.set(Name("ShadowCacheable"), 16, 1, 0);
            renderableFlagsTable.set(Name("Movable"), 17, 3, 0);
        }
        field.set(0x1, 0x1, Name("shapeIndex", false), noTypeName(), 0x60);
        fields.push(field);
        field.set(0xc, 0x51, Name("geometryBuf", false), geometryBufferName(), 0x80);
        fields.push(field);
        field.set(0xc, 0x12, Name("overrideGBuf", false), geometryBufferName(), 0x88);
        fields.push(field);
        field.set(0xc, 0x10, Name("shadowGBuf", false), geometryBufferName(), 0x90);
        fields.push(field);
        field.set(0xc, 0x0, Name("modifierTarget", false), modifierTargetName(), 0x98);
        fields.push(field);
        field.set(0xc, 0x0, Name("instanceBuf2", false), instanceBuffer2Name(), 0xa0);
        fields.push(field);
        field.set(0xc, 0x0, Name("indirectBuf", false), streamBufferName(), 0xa8);
        fields.push(field);
        field.set(0xc, 0x10000, Name("batches", false), renderBatchName(), 0x68);
        fields.push(field);
        field.set(0x1, 0x41, Name("baseVertexIndex", false), noTypeName(), 0x50);
        fields.push(field);
        field.set(0x1, 0x41, Name("numVerts", false), noTypeName(), 0x58);
        fields.push(field);
        field.set(0x1, 0x41, Name("baseElemIndex", false), noTypeName(), 0x54);
        fields.push(field);
        field.set(0x1, 0x41, Name("numElems", false), noTypeName(), 0x5c);
        fields.push(field);
        field.setNamed(0x0, 0x0, &layerTable, Name("layer", false), 0x48);
        fields.push(field);
        field.setNamed(0x1, 0x0, &renderableFlagsTable, Name("renderableFlags", false), 0x38);
        fields.push(field);
        Object016c73a8 &decalIdTable = decalIdNames05948328();
        if (decalIdTable.size() == 0) {
            decalIdTable.add(Name("Default"), 0);
            decalIdTable.add(Name("Movable"), 1);
            decalIdTable.add(Name("Boy"), 2);
            decalIdTable.add(Name("Condor"), 3);
        }
        field.setNamed(0x0, 0x0, &decalIdTable, Name("decalId", false), 0x40);
        fields.push(field);
        field.set(0x4, 0x2, Name("shadowBiasCanceller", false), noTypeName(), 0x64);
        fields.push(field);
        field.setNamed(0x1, 0x0, &categoryNames05948368(), Name("category", false), 0x44);
        fields.push(field);
        field.set(0x1, 0x0, Name("cascadeFlagSunIndexMask", false), noTypeName(), 0xb0);
        fields.push(field);
        field.set(0xc, 0x10000, Name("cascadeBatches", false), objectArrayName(), 0xe0);
        fields.push(field);
        field.set(0x7, 0x41, Name("bboxMin", false), noTypeName(), 0xc0);
        fields.push(field);
        field.set(0x7, 0x41, Name("bboxMax", false), noTypeName(), 0xd0);
        fields.push(field);
        fields.lock.unlock();
        D_5948180 = FUN_00cbb0e0(D_5945a38, renderExtName(), entityExtName().index, 0x100, &fields,
                                 0x400, FUN_00d1fe60, FUN_00d1ffa0, &D_17ac830, 0);
    }
    D_16dc090 = saved;
}
