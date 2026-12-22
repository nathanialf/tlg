/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_names05949950.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016c7020.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_record002033c0.h"

/* derived names: the creator and the deleter the registration hands the
 * registry when its caller gives none (leaf_00d76e10.cpp, leaf_00d76fa0.cpp),
 * and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_00d76e10(void *, const Name &name);
void FUN_00d76fa0(Object00cb65f0 *object);
Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, Array05943280<Record002033c0> *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* the registered type of WindBreeze */
extern Type00503fb0 *D_598a048; /* derived name */

/* derived names: guarded name statics (0x57c9dc8 (guard 0x57c9dc0), 0x598a318 (guard 0x598a310)), each registered with Name's destructor 0x1331800 */
inline const Name &noTypeName() /* derived name */
{
    static Name D_57c9dc8;
    return D_57c9dc8;
}

inline const Name &windBreezeName() /* derived name */
{
    static Name D_598a318("WindBreeze", false);
    return D_598a318;
}

/* derived names: the registration of the class "WindBreeze" under "Object" (0x70 bytes), once, on the heap
 * of the table's third owner (the thread's heap switched and put back in line, as FUN_00d457d0):
 * its fields, each set on one record and appended to a locked local array under the array's lock:
 * "cycleScale" at +0x24 (kind 0x5); "waveScale" at +0x2c (kind 0x5); "waveSpeed" at +0x34 (kind
 * 0x5); "waveOffsets" at +0x3c (kind 0x5); "waveScroll" at +0x44 (kind 0x5, flags 0x3); "windDir"
 * at +0x50 (kind 0x7); "intensity" at +0x60 (kind 0x4); "turbulence" at +0x64 (kind 0x4); then the
 * registry's entry (0xd77e15) */
void FUN_00d76fb0(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags)
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_598a048) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0x5, 0x0, Name("cycleScale", false), noTypeName(), 0x24);
        fields.push(field);
        field.set(0x5, 0x0, Name("waveScale", false), noTypeName(), 0x2c);
        fields.push(field);
        field.set(0x5, 0x0, Name("waveSpeed", false), noTypeName(), 0x34);
        fields.push(field);
        field.set(0x5, 0x0, Name("waveOffsets", false), noTypeName(), 0x3c);
        fields.push(field);
        field.set(0x5, 0x3, Name("waveScroll", false), noTypeName(), 0x44);
        fields.push(field);
        field.set(0x7, 0x0, Name("windDir", false), noTypeName(), 0x50);
        fields.push(field);
        field.set(0x4, 0x0, Name("intensity", false), noTypeName(), 0x60);
        fields.push(field);
        field.set(0x4, 0x0, Name("turbulence", false), noTypeName(), 0x64);
        fields.push(field);
        fields.lock.unlock();
        D_598a048 =
            FUN_00cbb0e0(D_5945a38, windBreezeName(), D_5949950[0].index, 0x70, &fields, flags,
                         create ? create : FUN_00d76e10, destroy ? destroy : FUN_00d76fa0, 0, 0);
    }
    D_16dc090 = saved;
}
