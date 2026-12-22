/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_names05949950.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_record002033c0.h"

/* derived names: the creator and the deleter the registration hands the
 * registry when its caller gives none (leaf_00d79f30.cpp, leaf_00d7a080.cpp),
 * and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_00d79f30(void *, const Name &name);
void FUN_00d7a080(Object00cb65f0 *object);
Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, Array05943280<Record002033c0> *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* the registered type of SwingParam */
extern Type00503fb0 *D_598a058;

/* derived names: guarded name statics (0x57c9dc8 (guard 0x57c9dc0), 0x598a338 (guard 0x598a330)), each registered with
 * Name's destructor 0x1331800 */
inline const Name &noTypeName() /* derived name */
{
    static Name D_57c9dc8;
    return D_57c9dc8;
}

inline const Name &swingParamName() /* derived name */
{
    static Name D_598a338("SwingParam", false);
    return D_598a338;
}

/* derived names: the registration of the class "SwingParam" under "Object", the first of the names at 0x5949950 (0x90 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0): its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "debugColor" at +0x30 (kind 0x9, flags 0x0); "hardnessRoot" at +0x38 (kind 0x4, flags 0x0); "hardnessTip" at +0x3c (kind 0x4, flags 0x0); "hardnessTwist" at +0x40 (kind 0x4, flags 0x0); "friction" at +0x44 (kind 0x4, flags 0x0); "gravityInfluence" at +0x48 (kind 0x4, flags 0x0); "angleLimitMin" at +0x50 (kind 0x7, flags 0x0); "angleLimitMax" at +0x60 (kind 0x7, flags 0x0); "angleLimitBounciness" at +0x70 (kind 0x4, flags 0x0); "thresholdMin" at +0x74 (kind 0x4, flags 0x0); "thresholdMax" at +0x78 (kind 0x4, flags 0x0); "threshold" at +0x7c (kind 0x4, flags 0x0); "interpolationTime" at +0x80 (kind 0x4, flags 0x0); then the registry's entry (0xd7b66b) */
void FUN_00d7a090(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags)
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_598a058) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0x9, 0x0, Name("debugColor", false), noTypeName(), 0x30);
        fields.push(field);
        field.set(0x4, 0x0, Name("hardnessRoot", false), noTypeName(), 0x38);
        fields.push(field);
        field.set(0x4, 0x0, Name("hardnessTip", false), noTypeName(), 0x3c);
        fields.push(field);
        field.set(0x4, 0x0, Name("hardnessTwist", false), noTypeName(), 0x40);
        fields.push(field);
        field.set(0x4, 0x0, Name("friction", false), noTypeName(), 0x44);
        fields.push(field);
        field.set(0x4, 0x0, Name("gravityInfluence", false), noTypeName(), 0x48);
        fields.push(field);
        field.set(0x7, 0x0, Name("angleLimitMin", false), noTypeName(), 0x50);
        fields.push(field);
        field.set(0x7, 0x0, Name("angleLimitMax", false), noTypeName(), 0x60);
        fields.push(field);
        field.set(0x4, 0x0, Name("angleLimitBounciness", false), noTypeName(), 0x70);
        fields.push(field);
        field.set(0x4, 0x0, Name("thresholdMin", false), noTypeName(), 0x74);
        fields.push(field);
        field.set(0x4, 0x0, Name("thresholdMax", false), noTypeName(), 0x78);
        fields.push(field);
        field.set(0x4, 0x0, Name("threshold", false), noTypeName(), 0x7c);
        fields.push(field);
        field.set(0x4, 0x0, Name("interpolationTime", false), noTypeName(), 0x80);
        fields.push(field);
        fields.lock.unlock();
        D_598a058 =
            FUN_00cbb0e0(D_5945a38, swingParamName(), D_5949950[0].index, 0x90, &fields, flags,
                         create ? create : FUN_00d79f30, destroy ? destroy : FUN_00d7a080, 0, 0);
    }
    D_16dc090 = saved;
}
