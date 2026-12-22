/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_names05949950.h"
#include "tlg_game_object016b8598.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016c7020.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_record002033c0.h"

/* derived names: the creator and the deleter the registration hands the
 * registry when its caller gives none (leaf_00c52800.cpp, leaf_00c52950.cpp),
 * and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_00c52800(void *, const Name &name);
void FUN_00c52950(Object00cb65f0 *object);
Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, Array05943280<Record002033c0> *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* the registered type of Entity */
extern Type00503fb0 *D_5939080; /* derived name */

/* derived names: guarded name statics (0x57c9dc8 (guard 0x57c9dc0), 0x57ca868 (guard 0x57ca860), 0x57ca3b8 (guard 0x57ca3b0), 0x581b900 (guard 0x581b8f8)), each registered with Name's destructor 0x1331800 */
inline const Name &noTypeName() /* derived name */
{
    static Name D_57c9dc8;
    return D_57c9dc8;
}

inline const Name &entityName() /* derived name */
{
    static Name D_57ca868("Entity", false);
    return D_57ca868;
}

inline const Name &entityExtName() /* derived name */
{
    static Name D_57ca3b8("EntityExt", false);
    return D_57ca3b8;
}

inline const Name &boundingBoxCalculatorName() /* derived name */
{
    static Name D_581b900("BoundingBoxCalculator", false);
    return D_581b900;
}

/* derived names: the named values of "entityFlags": guarded static tables (0x5939098, guard 0x5939090, vtable 0x16c7020; each registered
 * with its destructor through __cxa_atexit) */
inline Object016c7020 &entityFlagsNames05939098() /* derived name */
{
    static Object016c7020 D_5939098;
    return D_5939098;
}

/* derived names: the registration of the class "Entity" under "Object" (0x240 bytes), once, on the heap
 * of the table's third owner (the thread's heap switched and put back in line, as FUN_00d457d0):
 * its fields, each set on one record and appended to a locked local array under the array's lock:
 * "assetName" at +0x210 (kind 0xa); "remoteAttach" at +0x214 (kind 0xa, third word 1);
 * "entityFlags" at +0x24 (kind 0x1, third word 1, on the table entityFlagsNames); "parent" at +0x38
 * (kind 0xc, flags 0x20005); "children" at +0x40 (kind 0xc, flags 0x10001, third word 8);
 * "extensions" at +0x58 (kind 0xc, flags 0x10001, third word 8); "position" at +0xf0 (kind 0x7,
 * third word 1); "scale" at +0x100 (kind 0x7, third word 1); "rotation" at +0x110 (kind 0x7, flags
 * 0x20, third word 1); "worldPosition" at +0x120 (kind 0x7, flags 0x3); "worldScale" at +0x130
 * (kind 0x7, flags 0x3); "worldRotation" at +0x140 (kind 0x7, flags 0x23); "localMin" at +0x150
 * (kind 0x7, flags 0x3); "localMax" at +0x160 (kind 0x7, flags 0x3); "worldMin" at +0x170 (kind
 * 0x7, flags 0x3); "worldMax" at +0x180 (kind 0x7, flags 0x3); "treeSize" at +0x28 (kind 0x1, flags
 * 0x3); "bbc" at +0x230 (kind 0xc, flags 0x203); then the registry's entry (0xc54e20) */
void FUN_00c52960()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5939080) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        Object016c7020 &entityFlagsTable = entityFlagsNames05939098();
        if (entityFlagsTable.size() == 0) {
            entityFlagsTable.set(Name("ConnectedToWorld"), 0, 3, 0);
            entityFlagsTable.set(Name("TransformInWorld"), 1, 0, 0);
            entityFlagsTable.set(Name("IgnoreAnimation"), 2, 0, 0);
            entityFlagsTable.set(Name("NoMotionBlur"), 3, 0, 0);
            entityFlagsTable.set(Name("DontCull"), 4, 0, 0);
            entityFlagsTable.set(Name("DontCombine"), 5, 0, 0);
            entityFlagsTable.set(Name("DisconnectIfNoChild"), 6, 0, 0);
            entityFlagsTable.set(Name("QueueDisconnect"), 7, 2, 0);
            entityFlagsTable.set(Name("AppliedOffset"), 8, 2, 0);
            entityFlagsTable.set(Name("Hide"), 9, 0, 0);
            entityFlagsTable.set(Name("DontInheritVisible"), 10, 0, 0);
            entityFlagsTable.set(Name("DisconnectWhenRestart"), 11, 2, 0);
            entityFlagsTable.set(Name("NoJointAttachWarning"), 12, 2, 0);
            entityFlagsTable.set(Name("SuspendQueueDisconnect"), 13, 2, 0);
        }
        field.set(0xa, 0x0, Name("assetName", false), noTypeName(), 0x210);
        fields.push(field);
        field.set(0xa, 0x0, Name("remoteAttach", false), noTypeName(), 0x214, 1);
        fields.push(field);
        field.setNamed(0x1, 0x0, &entityFlagsTable, Name("entityFlags", false), 0x24, 1);
        fields.push(field);
        field.set(0xc, 0x20005, Name("parent", false), entityName(), 0x38);
        fields.push(field);
        field.set(0xc, 0x10001, Name("children", false), entityName(), 0x40, 8);
        fields.push(field);
        field.set(0xc, 0x10001, Name("extensions", false), entityExtName(), 0x58, 8);
        fields.push(field);
        field.set(0x7, 0x0, Name("position", false), noTypeName(), 0xf0, 1);
        fields.push(field);
        field.set(0x7, 0x0, Name("scale", false), noTypeName(), 0x100, 1);
        fields.push(field);
        field.set(0x7, 0x20, Name("rotation", false), noTypeName(), 0x110, 1);
        fields.push(field);
        field.set(0x7, 0x3, Name("worldPosition", false), noTypeName(), 0x120);
        fields.push(field);
        field.set(0x7, 0x3, Name("worldScale", false), noTypeName(), 0x130);
        fields.push(field);
        field.set(0x7, 0x23, Name("worldRotation", false), noTypeName(), 0x140);
        fields.push(field);
        field.set(0x7, 0x3, Name("localMin", false), noTypeName(), 0x150);
        fields.push(field);
        field.set(0x7, 0x3, Name("localMax", false), noTypeName(), 0x160);
        fields.push(field);
        field.set(0x7, 0x3, Name("worldMin", false), noTypeName(), 0x170);
        fields.push(field);
        field.set(0x7, 0x3, Name("worldMax", false), noTypeName(), 0x180);
        fields.push(field);
        field.set(0x1, 0x3, Name("treeSize", false), noTypeName(), 0x28);
        fields.push(field);
        field.set(0xc, 0x203, Name("bbc", false), boundingBoxCalculatorName(), 0x230);
        fields.push(field);
        fields.lock.unlock();
        D_5939080 = FUN_00cbb0e0(D_5945a38, entityName(), D_5949950[0].index, 0x240, &fields,
                                 0x2000, FUN_00c52800, FUN_00c52950, &D_17ac780, 0);
    }
    D_16dc090 = saved;
}
