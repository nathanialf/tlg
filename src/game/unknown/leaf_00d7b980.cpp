/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_names05949950.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_record002033c0.h"

/* derived names: the creator and the deleter the registration hands the
 * registry when its caller gives none (leaf_00d7b820.cpp, leaf_00d7b970.cpp),
 * and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_00d7b820(void *, const Name &name);
void FUN_00d7b970(Object00cb65f0 *object);
Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, Array05943280<Record002033c0> *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* the registered type of SwingType */
extern Type00503fb0 *D_598a060;

/* derived names: guarded name statics (0x598a338 (guard 0x598a330), 0x57c9dc8 (guard 0x57c9dc0), 0x57db370 (guard 0x57db368)), each registered with
 * Name's destructor 0x1331800 */
inline const Name &swingParamName() /* derived name */
{
    static Name D_598a338("SwingParam", false);
    return D_598a338;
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

/* derived names: the registration of the class "SwingType" under "Object", the first of the names at 0x5949950 (0x78 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0): its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "params" at +0x28 (kind 0xc, flags 0x10000); "length" at +0x40 (kind 0x4, flags 0x0); "InfluencePlusMin" at +0x44 (kind 0x6, flags 0x0); "InfluencePlusMax" at +0x5c (kind 0x6, flags 0x0); "InfluenceMinusMin" at +0x50 (kind 0x6, flags 0x0); "InfluenceMinusMax" at +0x68 (kind 0x6, flags 0x0); then the registry's entry (0xd7c505) */
void FUN_00d7b980(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags)
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_598a060) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0xc, 0x10000, Name("params", false), swingParamName(), 0x28);
        fields.push(field);
        field.set(0x4, 0x0, Name("length", false), noTypeName(), 0x40);
        fields.push(field);
        field.set(0x6, 0x0, Name("InfluencePlusMin", false), noTypeName(), 0x44);
        fields.push(field);
        field.set(0x6, 0x0, Name("InfluencePlusMax", false), noTypeName(), 0x5c);
        fields.push(field);
        field.set(0x6, 0x0, Name("InfluenceMinusMin", false), noTypeName(), 0x50);
        fields.push(field);
        field.set(0x6, 0x0, Name("InfluenceMinusMax", false), noTypeName(), 0x68);
        fields.push(field);
        fields.lock.unlock();
        D_598a060 =
            FUN_00cbb0e0(D_5945a38, swingTypeName(), D_5949950[0].index, 0x78, &fields, flags,
                         create ? create : FUN_00d7b820, destroy ? destroy : FUN_00d7b970, 0, 0);
    }
    D_16dc090 = saved;
}
