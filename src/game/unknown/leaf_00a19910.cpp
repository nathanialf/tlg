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
 * registry when its caller gives none (leaf_00a19550.cpp, leaf_00a19900.cpp),
 * and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_00a19550(void *, const Name &name);
void FUN_00a19900(Object00cb65f0 *object);
Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, Array05943280<Record002033c0> *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* the registered type of PerpetualData */
extern Type00503fb0 *D_58270c8; /* derived name */

/* derived names: the object the registration hands the registry as its ninth argument (lea at
 * 0xa1bbd5): D_17ac6f0, an 8-byte object: its vptr 0x16ce2d0 alone (slots 0x1af750, 0x138b160,
 * 0x138b610; read at 0x17ac6f0). The words beside it belong to other objects (0x17ac6e8: an
 * object of the vptr 0x16ce288; from 0x17ac6f8 a zero word and the pointer 0x582d660, not read).
 * No other reference in the text; its class is not modelled here, so it is declared and its
 * address passed */
class Object016ce2c0;
extern Object016ce2c0 D_17ac6f0;

/* derived names: guarded name statics (0x57c9dc8 (guard 0x57c9dc0), 0x58270d8 (guard 0x58270d0)), each registered with Name's destructor 0x1331800 */
inline const Name &noTypeName() /* derived name */
{
    static Name D_57c9dc8;
    return D_57c9dc8;
}

inline const Name &perpetualDataName() /* derived name */
{
    static Name D_58270d8("PerpetualData", false);
    return D_58270d8;
}

/* derived names: the registration of the class "PerpetualData" under "Object" (0x368 bytes), once, on the heap
 * of the table's third owner (the thread's heap switched and put back in line, as FUN_00d457d0):
 * its fields, each set on one record and appended to a locked local array under the array's lock:
 * "lap" at +0x24 (kind 0x0); "numGameover" at +0x28 (kind 0x0); "numCaptured" at +0x2c (kind 0x0);
 * "treasurePoint" at +0x30 (kind 0x0); "treasures" at +0x38 (kind 0xa, flags 0x10001);
 * "equipTreasures" at +0x50 (kind 0xa, flags 0x10000); "useTreasures" at +0x68 (kind 0xa, flags
 * 0x10000); "onceEquipTreasures" at +0x80 (kind 0xa, flags 0x10000); "shownHints" at +0x98 (kind
 * 0x1, flags 0x10000); "soldierItemHit" at +0xb0 (kind 0x0); "soldierKillByBoy" at +0xb4 (kind
 * 0x0); "soldierPulseKill" at +0xb8 (kind 0x0); "soldierRescueKill" at +0xbc (kind 0x0);
 * "condorTailRescueSuccess" at +0xc0 (kind 0x0); "condorCacheEatSuccess" at +0xc4 (kind 0x0);
 * "condorStrokeStages" at +0xc8 (kind 0x1); "condorUsedPeepHole" at +0xd0 (kind 0x1, flags
 * 0x10000); "condorEatenBarrels" at +0xe8 (kind 0x1, flags 0x10000); "condorTouched" at +0x100
 * (kind 0x1, flags 0x10000); "objectStatesSerialize" at +0x350 (kind 0xa, flags 0x10200);
 * "CameraRestart" at +0x338 (kind 0x0, flags 0x2); "sprayColor" at +0x33c (kind 0x9, flags 0x2);
 * then the registry's entry (0xa1bc1c) */
// NONMATCHING: module only: 1934/1937 in the wide mini with leaf_00d0c810.cpp, 9394 bytes as the
// base: the family's post-RA residual (the record's names zero store after `mov r13d, 1`)
void FUN_00a19910()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0];
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2];
    if (!D_58270c8) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0x0, 0x0, Name("lap", false), noTypeName(), 0x24);
        fields.push(field);
        field.set(0x0, 0x0, Name("numGameover", false), noTypeName(), 0x28);
        fields.push(field);
        field.set(0x0, 0x0, Name("numCaptured", false), noTypeName(), 0x2c);
        fields.push(field);
        field.set(0x0, 0x0, Name("treasurePoint", false), noTypeName(), 0x30);
        fields.push(field);
        field.set(0xa, 0x10001, Name("treasures", false), noTypeName(), 0x38);
        fields.push(field);
        field.set(0xa, 0x10000, Name("equipTreasures", false), noTypeName(), 0x50);
        fields.push(field);
        field.set(0xa, 0x10000, Name("useTreasures", false), noTypeName(), 0x68);
        fields.push(field);
        field.set(0xa, 0x10000, Name("onceEquipTreasures", false), noTypeName(), 0x80);
        fields.push(field);
        field.set(0x1, 0x10000, Name("shownHints", false), noTypeName(), 0x98);
        fields.push(field);
        field.set(0x0, 0x0, Name("soldierItemHit", false), noTypeName(), 0xb0);
        fields.push(field);
        field.set(0x0, 0x0, Name("soldierKillByBoy", false), noTypeName(), 0xb4);
        fields.push(field);
        field.set(0x0, 0x0, Name("soldierPulseKill", false), noTypeName(), 0xb8);
        fields.push(field);
        field.set(0x0, 0x0, Name("soldierRescueKill", false), noTypeName(), 0xbc);
        fields.push(field);
        field.set(0x0, 0x0, Name("condorTailRescueSuccess", false), noTypeName(), 0xc0);
        fields.push(field);
        field.set(0x0, 0x0, Name("condorCacheEatSuccess", false), noTypeName(), 0xc4);
        fields.push(field);
        field.set(0x1, 0x0, Name("condorStrokeStages", false), noTypeName(), 0xc8);
        fields.push(field);
        field.set(0x1, 0x10000, Name("condorUsedPeepHole", false), noTypeName(), 0xd0);
        fields.push(field);
        field.set(0x1, 0x10000, Name("condorEatenBarrels", false), noTypeName(), 0xe8);
        fields.push(field);
        field.set(0x1, 0x10000, Name("condorTouched", false), noTypeName(), 0x100);
        fields.push(field);
        field.set(0xa, 0x10200, Name("objectStatesSerialize", false), noTypeName(), 0x350);
        fields.push(field);
        field.set(0x0, 0x2, Name("CameraRestart", false), noTypeName(), 0x338);
        fields.push(field);
        field.set(0x9, 0x2, Name("sprayColor", false), noTypeName(), 0x33c);
        fields.push(field);
        fields.lock.unlock();
        D_58270c8 = FUN_00cbb0e0(D_5945a38, perpetualDataName(), D_5949950[0].index, 0x368, &fields,
                                 0x100, FUN_00a19550, FUN_00a19900, &D_17ac6f0, 2);
    }
    D_16dc090 = saved;
}
