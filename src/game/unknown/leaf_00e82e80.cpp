/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016c7020.h"
#include "tlg_game_object016c73a8.h"
#include "tlg_game_object016c73f0.h"
#include "tlg_game_object016cac28.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_record002033c0.h"

/* derived names: the creator and the deleter the registration hands the
 * registry (leaf_00e82d20.cpp, leaf_00e82e70.cpp),
 * and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_00e82d20(void *, const Name &name);
void FUN_00e82e70(Object00cb65f0 *object);
Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, Array05943280<Record002033c0> *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* the registered type of Emitter */
extern Type00503fb0 *D_5a8d1e8;

/* derived names: guarded name statics (0x57c9dc8 (guard 0x57c9dc0), 0x581fa70 (guard 0x581fa68), 0x5a8d530 (guard 0x5a8d528), 0x5a8d540 (guard 0x5a8d538), 0x5a8d550 (guard 0x5a8d548), 0x5a8d560 (guard 0x5a8d558), 0x5a8d570 (guard 0x5a8d568), 0x5a8d580 (guard 0x5a8d578), 0x5a8d1f8 (guard 0x5a8d1f0), 0x5a8d590 (guard 0x5a8d588), 0x57ca868 (guard 0x57ca860)), each registered with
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

inline const Name &emissionBaseName() /* derived name */
{
    static Name D_5a8d530("EmissionBase", false);
    return D_5a8d530;
}

inline const Name &emitterTexAnimName() /* derived name */
{
    static Name D_5a8d540("EmitterTexAnim", false);
    return D_5a8d540;
}

inline const Name &emitterSwingName() /* derived name */
{
    static Name D_5a8d550("EmitterSwing", false);
    return D_5a8d550;
}

inline const Name &emitterCollisionName() /* derived name */
{
    static Name D_5a8d560("EmitterCollision", false);
    return D_5a8d560;
}

inline const Name &emitterBoundName() /* derived name */
{
    static Name D_5a8d570("EmitterBound", false);
    return D_5a8d570;
}

inline const Name &emitterInstanceName() /* derived name */
{
    static Name D_5a8d580("EmitterInstance", false);
    return D_5a8d580;
}

inline const Name &emitterRenderableName() /* derived name */
{
    static Name D_5a8d1f8("EmitterRenderable", false);
    return D_5a8d1f8;
}

inline const Name &emitterName() /* derived name */
{
    static Name D_5a8d590("Emitter", false);
    return D_5a8d590;
}

inline const Name &entityName() /* derived name */
{
    static Name D_57ca868("Entity", false);
    return D_57ca868;
}

/* derived names: the named values of "command", "emitFlags", "runtimeFlags", "particle", "blendMode": guarded static tables (0x5a8d208, guard 0x5a8d200, vtable 0x16cac28; 0x5a8d268, guard 0x5a8d260, vtable 0x16c7020; 0x5a8d390, guard 0x5a8d388, vtable 0x16c7020; 0x5a8d4b8, guard 0x5a8d4b0, vtable 0x16c73a8; 0x5a8d4f8, guard 0x5a8d4f0, vtable 0x16c73f0; each registered
 * with its destructor through __cxa_atexit) */
inline Object016cac28 &commandNames05a8d208() /* derived name */
{
    static Object016cac28 D_5a8d208;
    return D_5a8d208;
}

inline Object016c7020 &emitFlagsNames05a8d268() /* derived name */
{
    static Object016c7020 D_5a8d268;
    return D_5a8d268;
}

inline Object016c7020 &runtimeFlagsNames05a8d390() /* derived name */
{
    static Object016c7020 D_5a8d390;
    return D_5a8d390;
}

inline Object016c73a8 &particleNames05a8d4b8() /* derived name */
{
    static Object016c73a8 D_5a8d4b8;
    return D_5a8d4b8;
}

inline Object016c73f0 &blendModeNames05a8d4f8() /* derived name */
{
    static Object016c73f0 D_5a8d4f8;
    return D_5a8d4f8;
}

/* derived names: the registration of the class "Emitter" under "Entity" (0x330 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0):its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "emitFlags" at +0x248 (kind 0x1, flags 0x0, on the table emitFlagsNames); "rate" at +0x24c (kind 0x4, flags 0x0); "probability" at +0x250 (kind 0x4, flags 0x0); "duration" at +0x254 (kind 0x4, flags 0x0); "maxVelocity" at +0x258 (kind 0x4, flags 0x0); "scaleVelocity" at +0x25c (kind 0x4, flags 0x0); "softDepth" at +0x260 (kind 0x4, flags 0x0); "particle" at +0x264 (kind 0x0, flags 0x0, on the table particleNames); "life" at +0x268 (kind 0x5, flags 0x0); "blendMode" at +0x270 (kind 0x0, flags 0x0, on the table blendModeNames); "fadeInOut" at +0x274 (kind 0x5, flags 0x0); "colorStart" at +0x27c (kind 0x9, flags 0x0); "colorEnd" at +0x284 (kind 0x9, flags 0x0); "sizeStart" at +0x28c (kind 0x5, flags 0x0); "sizeEnd" at +0x294 (kind 0x5, flags 0x0); "perturbeNormal" at +0x29c (kind 0x5, flags 0x0); "colorMaps" at +0x2a8 (kind 0xc, flags 0x10000); "normalMaps" at +0x2c0 (kind 0xc, flags 0x10000); "texProbabilities" at +0x2d8 (kind 0x4, flags 0x10000); "emission" at +0x2f0 (kind 0xc, flags 0x0); "texAnim" at +0x2f8 (kind 0xc, flags 0x0); "swing" at +0x300 (kind 0xc, flags 0x0); "collision" at +0x308 (kind 0xc, flags 0x0); "bound" at +0x310 (kind 0xc, flags 0x0); "instance" at +0x318 (kind 0xc, flags 0x13); "renderable" at +0x320 (kind 0xc, flags 0x13); "command" at +0x328 (kind 0x0, flags 0x12, on the table commandNames); "runtimeFlags" at +0x32c (kind 0x1, flags 0x13, on the table runtimeFlagsNames); then the registry's entry (0xe86bbc) */
void FUN_00e82e80()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5a8d1e8) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        Object016cac28 &commandTable = commandNames05a8d208();
        if (commandTable.size() == 0) {
            commandTable.add(Name("None"), 0);
            commandTable.add(Name("Start"), 1);
            commandTable.add(Name("Pause"), 2);
            commandTable.add(Name("Resume"), 3);
            commandTable.add(Name("Reset"), 5);
            commandTable.add(Name("Stop"), 6);
            commandTable.add(Name("Kill"), 7);
        }
        Object016c7020 &emitFlagsTable = emitFlagsNames05a8d268();
        if (emitFlagsTable.size() == 0) {
            emitFlagsTable.set(Name("Infinite"), 0, 0, 0);
            emitFlagsTable.set(Name("EmitAtStart"), 1, 0, 0);
            emitFlagsTable.set(Name("ColorLerpExp"), 2, 0, 0);
            emitFlagsTable.set(Name("StartOnLoad"), 3, 0, 0);
            emitFlagsTable.set(Name("RotOddInverse"), 4, 0, 0);
            emitFlagsTable.set(Name("EnableCollision"), 5, 0, 0);
            emitFlagsTable.set(Name("InBound"), 6, 0, 0);
            emitFlagsTable.set(Name("LocalDirection"), 7, 0, 0);
            emitFlagsTable.set(Name("UseRateAsCount"), 8, 0, 0);
            emitFlagsTable.set(Name("ApplyWorldForce"), 9, 0, 0);
        }
        Object016c7020 &runtimeFlagsTable = runtimeFlagsNames05a8d390();
        if (runtimeFlagsTable.size() == 0) {
            runtimeFlagsTable.set(Name("Inited"), 0, 0, 0);
            runtimeFlagsTable.set(Name("Active"), 1, 0, 0);
            runtimeFlagsTable.set(Name("DontEmit"), 2, 0, 0);
            runtimeFlagsTable.set(Name("KeepOnIdle"), 3, 0, 0);
        }
        Object016c73a8 &particleTable = particleNames05a8d4b8();
        if (particleTable.size() == 0) {
            particleTable.add(Name("Billboard"), 0);
            particleTable.add(Name("QuadStrip"), 1);
            particleTable.add(Name("BillboardY"), 2);
            particleTable.add(Name("Axis"), 3);
        }
        Object016c73f0 &blendModeTable = blendModeNames05a8d4f8();
        if (blendModeTable.size() == 0) {
            blendModeTable.add(Name("Additive"), 0);
            blendModeTable.add(Name("Subtract"), 1);
            blendModeTable.add(Name("Blend"), 2);
        }
        field.setNamed(0x1, 0x0, &emitFlagsTable, Name("emitFlags", false), 0x248, 16);
        fields.push(field);
        field.set(0x4, 0x0, Name("rate", false), noTypeName(), 0x24c, 16);
        fields.push(field);
        field.set(0x4, 0x0, Name("probability", false), noTypeName(), 0x250);
        fields.push(field);
        field.set(0x4, 0x0, Name("duration", false), noTypeName(), 0x254);
        fields.push(field);
        field.set(0x4, 0x0, Name("maxVelocity", false), noTypeName(), 0x258);
        fields.push(field);
        field.set(0x4, 0x0, Name("scaleVelocity", false), noTypeName(), 0x25c);
        fields.push(field);
        field.set(0x4, 0x0, Name("softDepth", false), noTypeName(), 0x260);
        fields.push(field);
        field.setNamed(0x0, 0x0, &particleTable, Name("particle", false), 0x264);
        fields.push(field);
        field.set(0x5, 0x0, Name("life", false), noTypeName(), 0x268, 16);
        fields.push(field);
        field.setNamed(0x0, 0x0, &blendModeTable, Name("blendMode", false), 0x270, 32);
        fields.push(field);
        field.set(0x5, 0x0, Name("fadeInOut", false), noTypeName(), 0x274);
        fields.push(field);
        field.set(0x9, 0x0, Name("colorStart", false), noTypeName(), 0x27c);
        fields.push(field);
        field.set(0x9, 0x0, Name("colorEnd", false), noTypeName(), 0x284);
        fields.push(field);
        field.set(0x5, 0x0, Name("sizeStart", false), noTypeName(), 0x28c);
        fields.push(field);
        field.set(0x5, 0x0, Name("sizeEnd", false), noTypeName(), 0x294);
        fields.push(field);
        field.set(0x5, 0x0, Name("perturbeNormal", false), noTypeName(), 0x29c);
        fields.push(field);
        field.set(0xc, 0x10000, Name("colorMaps", false), textureName(), 0x2a8, 32);
        fields.push(field);
        field.set(0xc, 0x10000, Name("normalMaps", false), textureName(), 0x2c0, 32);
        fields.push(field);
        field.set(0x4, 0x10000, Name("texProbabilities", false), noTypeName(), 0x2d8);
        fields.push(field);
        field.set(0xc, 0x0, Name("emission", false), emissionBaseName(), 0x2f0);
        fields.push(field);
        field.set(0xc, 0x0, Name("texAnim", false), emitterTexAnimName(), 0x2f8, 16);
        fields.push(field);
        field.set(0xc, 0x0, Name("swing", false), emitterSwingName(), 0x300, 16);
        fields.push(field);
        field.set(0xc, 0x0, Name("collision", false), emitterCollisionName(), 0x308, 16);
        fields.push(field);
        field.set(0xc, 0x0, Name("bound", false), emitterBoundName(), 0x310);
        fields.push(field);
        field.set(0xc, 0x13, Name("instance", false), emitterInstanceName(), 0x318);
        fields.push(field);
        field.set(0xc, 0x13, Name("renderable", false), emitterRenderableName(), 0x320);
        fields.push(field);
        field.setNamed(0x0, 0x12, &commandTable, Name("command", false), 0x328);
        fields.push(field);
        field.setNamed(0x1, 0x13, &runtimeFlagsTable, Name("runtimeFlags", false), 0x32c);
        fields.push(field);
        fields.lock.unlock();
        D_5a8d1e8 = FUN_00cbb0e0(D_5945a38, emitterName(), entityName().index, 0x330, &fields,
                                 0x100, FUN_00e82d20, FUN_00e82e70, 0, 0);
    }
    D_16dc090 = saved;
}
