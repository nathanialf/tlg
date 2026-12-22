/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016c7020.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_record002033c0.h"

/* derived names: the creator and the deleter the registration hands the
 * registry when its caller gives none (leaf_00c2a730.cpp, leaf_00c2a980.cpp),
 * and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_00c2a730(void *, const Name &name);
void FUN_00c2a980(Object00cb65f0 *object);
Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, Array05943280<Record002033c0> *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* the registered type of RainEffect */
extern Type00503fb0 *D_5938af0;

/* derived names: guarded name statics (0x57ca528 (guard 0x57ca520), 0x581fa70 (guard 0x581fa68), 0x57c9dc8 (guard 0x57c9dc0), 0x5938c28 (guard 0x5938c20), 0x581b248 (guard 0x581b240)), each registered with
 * Name's destructor 0x1331800 */
inline const Name &streamBufferName() /* derived name */
{
    static Name D_57ca528("StreamBuffer", false);
    return D_57ca528;
}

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

inline const Name &rainEffectName() /* derived name */
{
    static Name D_5938c28("RainEffect", false);
    return D_5938c28;
}

inline const Name &effectRendererName() /* derived name */
{
    static Name D_581b248("EffectRenderer", false);
    return D_581b248;
}

/* derived names: the named values of "simFlags": guarded static tables (0x5938b00, guard 0x5938af8, vtable 0x16c7020; each registered
 * with its destructor through __cxa_atexit) */
inline Object016c7020 &simFlagsNames05938b00() /* derived name */
{
    static Object016c7020 D_5938b00;
    return D_5938b00;
}

/* derived names: the registration of the class "RainEffect" under "EffectRenderer" (0x3e0 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0): its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "simFlags" at +0x240 (kind 0x1, flags 0x0, on the table simFlagsNames); "simulationD" at +0x248 (kind 0xc, flags 0x12); "simulationR" at +0x250 (kind 0xc, flags 0x12); "wind" at +0x258 (kind 0xc, flags 0x12); "emitter" at +0x260 (kind 0xc, flags 0x12); "texture" at +0x268 (kind 0xc, flags 0x0); "rainMax" at +0x3a0 (kind 0x1, flags 0x0); "rainNum" at +0x3a4 (kind 0x1, flags 0x0); "rainLength" at +0x314 (kind 0x4, flags 0x0); "rainAlpha" at +0x3a8 (kind 0x4, flags 0x2); "rainTime" at +0x3ac (kind 0x4, flags 0x0); "fadeTime" at +0x3b0 (kind 0x4, flags 0x0); "fadeNear" at +0x318 (kind 0x4, flags 0x0); "fadeFar" at +0x31c (kind 0x4, flags 0x0); "nearColor" at +0x3b4 (kind 0x9, flags 0x0); "farColor" at +0x3bc (kind 0x9, flags 0x0); "randV_XZ" at +0x390 (kind 0x5, flags 0x0); "randV_Y" at +0x398 (kind 0x5, flags 0x0); "boundPos" at +0x370 (kind 0x7, flags 0x0); "boundSize" at +0x380 (kind 0x7, flags 0x0); then the registry's entry (0xc2cd3b) */
void FUN_00c2a990(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags)
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5938af0) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        Object016c7020 &simFlagsTable = simFlagsNames05938b00();
        if (simFlagsTable.size() == 0) {
            simFlagsTable.set(Name("StartRain"), 0, 2, 0);
            simFlagsTable.set(Name("StopRain"), 1, 2, 0);
            simFlagsTable.set(Name("NoShelter"), 2, 0, 0);
            simFlagsTable.set(Name("RainOnBeginning"), 3, 0, 0);
        }
        field.setNamed(0x1, 0x0, &simFlagsTable, Name("simFlags", false), 0x240);
        fields.push(field);
        field.set(0xc, 0x12, Name("simulationD", false), streamBufferName(), 0x248);
        fields.push(field);
        field.set(0xc, 0x12, Name("simulationR", false), streamBufferName(), 0x250);
        fields.push(field);
        field.set(0xc, 0x12, Name("wind", false), streamBufferName(), 0x258);
        fields.push(field);
        field.set(0xc, 0x12, Name("emitter", false), streamBufferName(), 0x260);
        fields.push(field);
        field.set(0xc, 0x0, Name("texture", false), textureName(), 0x268);
        fields.push(field);
        field.set(0x1, 0x0, Name("rainMax", false), noTypeName(), 0x3a0);
        fields.push(field);
        field.set(0x1, 0x0, Name("rainNum", false), noTypeName(), 0x3a4);
        fields.push(field);
        field.set(0x4, 0x0, Name("rainLength", false), noTypeName(), 0x314);
        fields.push(field);
        field.set(0x4, 0x2, Name("rainAlpha", false), noTypeName(), 0x3a8);
        fields.push(field);
        field.set(0x4, 0x0, Name("rainTime", false), noTypeName(), 0x3ac);
        fields.push(field);
        field.set(0x4, 0x0, Name("fadeTime", false), noTypeName(), 0x3b0);
        fields.push(field);
        field.set(0x4, 0x0, Name("fadeNear", false), noTypeName(), 0x318);
        fields.push(field);
        field.set(0x4, 0x0, Name("fadeFar", false), noTypeName(), 0x31c);
        fields.push(field);
        field.set(0x9, 0x0, Name("nearColor", false), noTypeName(), 0x3b4);
        fields.push(field);
        field.set(0x9, 0x0, Name("farColor", false), noTypeName(), 0x3bc);
        fields.push(field);
        field.set(0x5, 0x0, Name("randV_XZ", false), noTypeName(), 0x390);
        fields.push(field);
        field.set(0x5, 0x0, Name("randV_Y", false), noTypeName(), 0x398);
        fields.push(field);
        field.set(0x7, 0x0, Name("boundPos", false), noTypeName(), 0x370);
        fields.push(field);
        field.set(0x7, 0x0, Name("boundSize", false), noTypeName(), 0x380);
        fields.push(field);
        fields.lock.unlock();
        D_5938af0 = FUN_00cbb0e0(D_5945a38, rainEffectName(), effectRendererName().index, 0x3e0,
                                 &fields, flags, create ? create : FUN_00c2a730,
                                 destroy ? destroy : FUN_00c2a980, 0, 0);
    }
    D_16dc090 = saved;
}
