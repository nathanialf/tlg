/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_record002033c0.h"

/* derived names: the creator and the deleter the registration hands the
 * registry (leaf_00e53ca0.cpp, leaf_00e53df0.cpp),
 * and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_00e53ca0(void *, const Name &name);
void FUN_00e53df0(Object00cb65f0 *object);
Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, Array05943280<Record002033c0> *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* the registered type of AntennaEffect */
extern Type00503fb0 *D_598cd90;

/* derived names: guarded name statics (0x57c9dc8 (guard 0x57c9dc0), 0x598cda0 (guard 0x598cd98), 0x581b248 (guard 0x581b240)), each registered with
 * Name's destructor 0x1331800 */
inline const Name &noTypeName() /* derived name */
{
    static Name D_57c9dc8;
    return D_57c9dc8;
}

inline const Name &antennaEffectName() /* derived name */
{
    static Name D_598cda0("AntennaEffect", false);
    return D_598cda0;
}

inline const Name &effectRendererName() /* derived name */
{
    static Name D_581b248("EffectRenderer", false);
    return D_581b248;
}

/* derived names: the registration of the class "AntennaEffect" under "EffectRenderer" (0x990 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0): its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "interval" at +0x924 (kind 0x4, flags 0x2); "fadeout" at +0x92c (kind 0x4, flags 0x2); "primarySourceIndex" at +0x930 (kind 0x1, flags 0x2); "waveLifeTime" at +0x928 (kind 0x4, flags 0x2); "threshold" at +0x934 (kind 0x4, flags 0x2); "primaryWaveRenderIntensity" at +0x8dc (kind 0x4, flags 0x0); "primaryWave" at +0x4e0 (kind 0x7, flags 0x0); "primaryLuminosity" at +0x4f0 (kind 0x7, flags 0x0); "wave" at +0x500 (kind 0x7, flags 0x0); "damping" at +0x510 (kind 0x7, flags 0x0); "luminosity" at +0x520 (kind 0x7, flags 0x0); "screenDistort" at +0x530 (kind 0x7, flags 0x0); "color" at +0x8d0 (kind 0x9, flags 0x0); "primaryDepthTest" at +0x93c (kind 0x0, flags 0x2); "depthTest" at +0x940 (kind 0x0, flags 0x2); "depthFadeLength" at +0x8d8 (kind 0x4, flags 0x0); "sourcesPos[0]" at +0x650 (kind 0x7, flags 0x3); "sourcesPos[1]" at +0x660 (kind 0x7, flags 0x3); "sourcesPos[2]" at +0x670 (kind 0x7, flags 0x3); "sourcesPos[3]" at +0x680 (kind 0x7, flags 0x3); "sourcesAttr0" at +0x750 (kind 0x7, flags 0x0); "sourcesAttr1" at +0x760 (kind 0x7, flags 0x0); "sourcesAttr2" at +0x770 (kind 0x7, flags 0x0); "sourcesAttr3" at +0x780 (kind 0x7, flags 0x0); "locators0" at +0x944 (kind 0xa, flags 0x0); "locators1" at +0x948 (kind 0xa, flags 0x0); "locators2" at +0x94c (kind 0xa, flags 0x0); "locators3" at +0x950 (kind 0xa, flags 0x0); then the registry's entry (0xe56a63) */
void FUN_00e53e00()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_598cd90) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0x4, 0x2, Name("interval", false), noTypeName(), 0x924);
        fields.push(field);
        field.set(0x4, 0x2, Name("fadeout", false), noTypeName(), 0x92c);
        fields.push(field);
        field.set(0x1, 0x2, Name("primarySourceIndex", false), noTypeName(), 0x930);
        fields.push(field);
        field.set(0x4, 0x2, Name("waveLifeTime", false), noTypeName(), 0x928);
        fields.push(field);
        field.set(0x4, 0x2, Name("threshold", false), noTypeName(), 0x934);
        fields.push(field);
        field.set(0x4, 0x0, Name("primaryWaveRenderIntensity", false), noTypeName(), 0x8dc);
        fields.push(field);
        field.set(0x7, 0x0, Name("primaryWave", false), noTypeName(), 0x4e0);
        fields.push(field);
        field.set(0x7, 0x0, Name("primaryLuminosity", false), noTypeName(), 0x4f0);
        fields.push(field);
        field.set(0x7, 0x0, Name("wave", false), noTypeName(), 0x500);
        fields.push(field);
        field.set(0x7, 0x0, Name("damping", false), noTypeName(), 0x510);
        fields.push(field);
        field.set(0x7, 0x0, Name("luminosity", false), noTypeName(), 0x520);
        fields.push(field);
        field.set(0x7, 0x0, Name("screenDistort", false), noTypeName(), 0x530);
        fields.push(field);
        field.set(0x9, 0x0, Name("color", false), noTypeName(), 0x8d0);
        fields.push(field);
        field.set(0x0, 0x2, Name("primaryDepthTest", false), noTypeName(), 0x93c);
        fields.push(field);
        field.set(0x0, 0x2, Name("depthTest", false), noTypeName(), 0x940);
        fields.push(field);
        field.set(0x4, 0x0, Name("depthFadeLength", false), noTypeName(), 0x8d8);
        fields.push(field);
        field.set(0x7, 0x3, Name("sourcesPos[0]", false), noTypeName(), 0x650);
        fields.push(field);
        field.set(0x7, 0x3, Name("sourcesPos[1]", false), noTypeName(), 0x660);
        fields.push(field);
        field.set(0x7, 0x3, Name("sourcesPos[2]", false), noTypeName(), 0x670);
        fields.push(field);
        field.set(0x7, 0x3, Name("sourcesPos[3]", false), noTypeName(), 0x680);
        fields.push(field);
        field.set(0x7, 0x0, Name("sourcesAttr0", false), noTypeName(), 0x750);
        fields.push(field);
        field.set(0x7, 0x0, Name("sourcesAttr1", false), noTypeName(), 0x760);
        fields.push(field);
        field.set(0x7, 0x0, Name("sourcesAttr2", false), noTypeName(), 0x770);
        fields.push(field);
        field.set(0x7, 0x0, Name("sourcesAttr3", false), noTypeName(), 0x780);
        fields.push(field);
        field.set(0xa, 0x0, Name("locators0", false), noTypeName(), 0x944);
        fields.push(field);
        field.set(0xa, 0x0, Name("locators1", false), noTypeName(), 0x948);
        fields.push(field);
        field.set(0xa, 0x0, Name("locators2", false), noTypeName(), 0x94c);
        fields.push(field);
        field.set(0xa, 0x0, Name("locators3", false), noTypeName(), 0x950);
        fields.push(field);
        fields.lock.unlock();
        D_598cd90 = FUN_00cbb0e0(D_5945a38, antennaEffectName(), effectRendererName().index, 0x990,
                                 &fields, 0x100, FUN_00e53ca0, FUN_00e53df0, 0, 0);
    }
    D_16dc090 = saved;
}
