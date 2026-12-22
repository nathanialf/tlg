/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016c7020.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_record002033c0.h"

/* derived names: the creator and the deleter the registration hands the
 * registry when its caller gives none (leaf_00cabe60.cpp, leaf_00cac070.cpp),
 * and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_00cabe60(void *, const Name &name);
void FUN_00cac070(Object00cb65f0 *object);
Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, Array05943280<Record002033c0> *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* derived names: the object the registration hands the registry as its ninth argument: D_17ac7c8,
 * an 8-byte object: its vptr 0x16b8f28 alone; its class is not modelled here, so it is declared and its address passed */
class Object016b8f18;
extern Object016b8f18 D_17ac7c8;

/* the registered type of VertexCluster */
extern Type00503fb0 *D_59455a0;

/* derived names: guarded name statics (0x57ca528 (guard 0x57ca520), 0x57c9dc8 (guard 0x57c9dc0), 0x59455c8 (guard 0x59455c0), 0x57db570 (guard 0x57db568), 0x5945838 (guard 0x5945830), 0x581fc18 (guard 0x581fc10)), each registered with
 * Name's destructor 0x1331800 */
inline const Name &streamBufferName() /* derived name */
{
    static Name D_57ca528("StreamBuffer", false);
    return D_57ca528;
}

inline const Name &noTypeName() /* derived name */
{
    static Name D_57c9dc8;
    return D_57c9dc8;
}

inline const Name &vertexClusterParamName() /* derived name */
{
    static Name D_59455c8("VertexClusterParam", false);
    return D_59455c8;
}

inline const Name &meshName() /* derived name */
{
    static Name D_57db570("Mesh", false);
    return D_57db570;
}

inline const Name &vertexClusterName() /* derived name */
{
    static Name D_5945838("VertexCluster", false);
    return D_5945838;
}

inline const Name &modifierName() /* derived name */
{
    static Name D_581fc18("Modifier", false);
    return D_581fc18;
}

/* derived names: the named values of "simFlags": guarded static tables (0x5945710, guard 0x5945708, vtable 0x16c7020; each registered
 * with its destructor through __cxa_atexit) */
inline Object016c7020 &simFlagsNames05945710() /* derived name */
{
    static Object016c7020 D_5945710;
    return D_5945710;
}

/* derived names: the registration of the class "VertexCluster" under "Modifier" (0x140 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0): its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "srcBuffer" at +0x88 (kind 0xc, flags 0x13); "dstBuffer" at +0x90 (kind 0xc, flags 0x3); "clusBuffer" at +0xa0 (kind 0xc, flags 0x13); "animBuffer" at +0x98 (kind 0xc, flags 0x3); "simFlags" at +0x54 (kind 0x1, flags 0x0, on the table simFlagsNames); "simFadeLength" at +0x58 (kind 0x4, flags 0x0); "simFadeDemoLength" at +0x5c (kind 0x4, flags 0x0); "simFadeSpeed" at +0x60 (kind 0x4, flags 0x0); "simFadeValue" at +0x64 (kind 0x4, flags 0x3); "simFadeCenter" at +0x70 (kind 0x7, flags 0x0); "param" at +0x108 (kind 0xc, flags 0x0); "centers" at +0x110 (kind 0x7, flags 0x10003); "meshes" at +0x128 (kind 0xc, flags 0x10003); then the registry's entry (0xcadbc3) */
void FUN_00cac080(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags)
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_59455a0) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0xc, 0x13, Name("srcBuffer", false), streamBufferName(), 0x88);
        fields.push(field);
        field.set(0xc, 0x3, Name("dstBuffer", false), streamBufferName(), 0x90);
        fields.push(field);
        field.set(0xc, 0x13, Name("clusBuffer", false), streamBufferName(), 0xa0);
        fields.push(field);
        field.set(0xc, 0x3, Name("animBuffer", false), streamBufferName(), 0x98);
        fields.push(field);
        Object016c7020 &simFlagsTable = simFlagsNames05945710();
        if (simFlagsTable.size() == 0) {
            simFlagsTable.set(Name("ShowDebug"), 0, 2, 0);
            simFlagsTable.set(Name("ReInitialize"), 1, 2, 0);
            simFlagsTable.set(Name("SkipApply"), 2, 2, 0);
            simFlagsTable.set(Name("UseOrigin"), 3, 0, 0);
            simFlagsTable.set(Name("SimAnimOnly"), 4, 0, 0);
            simFlagsTable.set(Name("SimVertOnly"), 5, 0, 0);
            simFlagsTable.set(Name("SimShockBall"), 6, 0, 0);
            simFlagsTable.set(Name("UseFadeCenter"), 7, 0, 0);
        }
        field.setNamed(0x1, 0x0, &simFlagsTable, Name("simFlags", false), 0x54);
        fields.push(field);
        field.set(0x4, 0x0, Name("simFadeLength", false), noTypeName(), 0x58);
        fields.push(field);
        field.set(0x4, 0x0, Name("simFadeDemoLength", false), noTypeName(), 0x5c);
        fields.push(field);
        field.set(0x4, 0x0, Name("simFadeSpeed", false), noTypeName(), 0x60);
        fields.push(field);
        field.set(0x4, 0x3, Name("simFadeValue", false), noTypeName(), 0x64);
        fields.push(field);
        field.set(0x7, 0x0, Name("simFadeCenter", false), noTypeName(), 0x70);
        fields.push(field);
        field.set(0xc, 0x0, Name("param", false), vertexClusterParamName(), 0x108);
        fields.push(field);
        field.set(0x7, 0x10003, Name("centers", false), noTypeName(), 0x110);
        fields.push(field);
        field.set(0xc, 0x10003, Name("meshes", false), meshName(), 0x128);
        fields.push(field);
        fields.lock.unlock();
        D_59455a0 = FUN_00cbb0e0(D_5945a38, vertexClusterName(), modifierName().index, 0x140,
                                 &fields, flags, create ? create : FUN_00cabe60,
                                 destroy ? destroy : FUN_00cac070, &D_17ac7c8, 0);
    }
    D_16dc090 = saved;
}
