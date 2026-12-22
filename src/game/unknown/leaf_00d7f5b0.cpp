/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_record002033c0.h"

/* derived names: the creator and the deleter the registration hands the
 * registry (leaf_00d7f450.cpp, leaf_00d7f5a0.cpp),
 * and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_00d7f450(void *, const Name &name);
void FUN_00d7f5a0(Object00cb65f0 *object);
Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, Array05943280<Record002033c0> *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* derived names: the object the registration hands the registry as its ninth argument: D_57ac8a8,
 * an 8-byte object: its vptr 0x16bacc0 alone; its class is not modelled here, so it is declared and its address passed */
class Object016bacb0;
extern Object016bacb0 D_57ac8a8;

/* the registered type of FurBuffer */
extern Type00503fb0 *D_598a588;

/* derived names: guarded name statics (0x57ca528 (guard 0x57ca520), 0x581b920 (guard 0x581b918), 0x57c9dc8 (guard 0x57c9dc0), 0x57db370 (guard 0x57db368), 0x57db380 (guard 0x57db378), 0x598a5a0 (guard 0x598a598), 0x593a300 (guard 0x593a2f8)), each registered with
 * Name's destructor 0x1331800 */
inline const Name &streamBufferName() /* derived name */
{
    static Name D_57ca528("StreamBuffer", false);
    return D_57ca528;
}

inline const Name &renderExtName() /* derived name */
{
    static Name D_581b920("RenderExt", false);
    return D_581b920;
}

inline const Name &noTypeName() /* derived name */
{
    static Name D_57c9dc8;
    return D_57c9dc8;
}

inline const Name &swingTypeName() /* derived name */
{
    static Name D_57db370("SwingType", false);
    return D_57db370;
}

inline const Name &furTypeName() /* derived name */
{
    static Name D_57db380("FurType", false);
    return D_57db380;
}

inline const Name &furBufferName() /* derived name */
{
    static Name D_598a5a0("FurBuffer", false);
    return D_598a5a0;
}

inline const Name &instanceBuffer2Name() /* derived name */
{
    static Name D_593a300("InstanceBuffer2", false);
    return D_593a300;
}

/* derived names: the registration of the class "FurBuffer" under "InstanceBuffer2" (0x4a0 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0): its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "simulationS" at +0xb8 (kind 0xc, flags 0x10); "simulationD" at +0xb0 (kind 0xc, flags 0x12); "simulationR" at +0xc0 (kind 0xc, flags 0x12); "wind" at +0xf0 (kind 0xc, flags 0x12); "emitter" at +0xf8 (kind 0xc, flags 0x12); "skinWet" at +0xc8 (kind 0xc, flags 0x12); "skinNTB" at +0xd0 (kind 0xc, flags 0x12); "baseMesh" at +0x100 (kind 0xc, flags 0x1); "extRoot" at +0x108 (kind 0xa, flags 0x0); "extAsset" at +0x10c (kind 0xa, flags 0x0); "extSubType" at +0x110 (kind 0xa, flags 0x0); "extIndex" at +0x118 (kind 0xc, flags 0x0); "swingType" at +0x120 (kind 0xc, flags 0x0); "furType" at +0x128 (kind 0xc, flags 0x0); "loadE" at +0x478 (kind 0xc, flags 0x12); "saveE" at +0x470 (kind 0xc, flags 0x12); "loadP" at +0x488 (kind 0xc, flags 0x12); "saveP" at +0x480 (kind 0xc, flags 0x12); "saveHash" at +0x458 (kind 0x1, flags 0x0); then the registry's entry (0xd8164c) */
void FUN_00d7f5b0()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_598a588) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0xc, 0x10, Name("simulationS", false), streamBufferName(), 0xb8);
        fields.push(field);
        field.set(0xc, 0x12, Name("simulationD", false), streamBufferName(), 0xb0);
        fields.push(field);
        field.set(0xc, 0x12, Name("simulationR", false), streamBufferName(), 0xc0);
        fields.push(field);
        field.set(0xc, 0x12, Name("wind", false), streamBufferName(), 0xf0);
        fields.push(field);
        field.set(0xc, 0x12, Name("emitter", false), streamBufferName(), 0xf8);
        fields.push(field);
        field.set(0xc, 0x12, Name("skinWet", false), streamBufferName(), 0xc8);
        fields.push(field);
        field.set(0xc, 0x12, Name("skinNTB", false), streamBufferName(), 0xd0);
        fields.push(field);
        field.set(0xc, 0x1, Name("baseMesh", false), renderExtName(), 0x100);
        fields.push(field);
        field.set(0xa, 0x0, Name("extRoot", false), noTypeName(), 0x108);
        fields.push(field);
        field.set(0xa, 0x0, Name("extAsset", false), noTypeName(), 0x10c);
        fields.push(field);
        field.set(0xa, 0x0, Name("extSubType", false), noTypeName(), 0x110);
        fields.push(field);
        field.set(0xc, 0x0, Name("extIndex", false), streamBufferName(), 0x118);
        fields.push(field);
        field.set(0xc, 0x0, Name("swingType", false), swingTypeName(), 0x120);
        fields.push(field);
        field.set(0xc, 0x0, Name("furType", false), furTypeName(), 0x128);
        fields.push(field);
        field.set(0xc, 0x12, Name("loadE", false), streamBufferName(), 0x478);
        fields.push(field);
        field.set(0xc, 0x12, Name("saveE", false), streamBufferName(), 0x470);
        fields.push(field);
        field.set(0xc, 0x12, Name("loadP", false), streamBufferName(), 0x488);
        fields.push(field);
        field.set(0xc, 0x12, Name("saveP", false), streamBufferName(), 0x480);
        fields.push(field);
        field.set(0x1, 0x0, Name("saveHash", false), noTypeName(), 0x458);
        fields.push(field);
        fields.lock.unlock();
        D_598a588 = FUN_00cbb0e0(D_5945a38, furBufferName(), instanceBuffer2Name().index, 0x4a0,
                                 &fields, 0x100, FUN_00d7f450, FUN_00d7f5a0, &D_57ac8a8, 0);
    }
    D_16dc090 = saved;
}
