/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016c7020.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_record002033c0.h"

/* derived names: the creator and the deleter the registration hands the
 * registry when its caller gives none (leaf_00522f20.cpp, leaf_00523070.cpp),
 * and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_00522f20(void *, const Name &name);
void FUN_00523070(Object00cb65f0 *object);
Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, Array05943280<Record002033c0> *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* the registered type of CharacterAnimationExt */
extern Type00503fb0 *D_57db090; /* derived name */

/* derived names: guarded name statics (0x57c9dc8 (guard 0x57c9dc0), 0x57db1c8 (guard 0x57db1c0), 0x57db1d8 (guard 0x57db1d0), 0x57db1e8 (guard 0x57db1e0), 0x57db1f8 (guard 0x57db1f0)), each registered with Name's destructor 0x1331800 */
inline const Name &noTypeName() /* derived name */
{
    static Name D_57c9dc8;
    return D_57c9dc8;
}

inline const Name &customAnimationClipName() /* derived name */
{
    static Name D_57db1c8("CustomAnimationClip", false);
    return D_57db1c8;
}

inline const Name &animationBoneLookAhead3Name() /* derived name */
{
    static Name D_57db1d8("AnimationBoneLookAhead3", false);
    return D_57db1d8;
}

inline const Name &characterAnimationExtName() /* derived name */
{
    static Name D_57db1e8("CharacterAnimationExt", false);
    return D_57db1e8;
}

inline const Name &animationExtName() /* derived name */
{
    static Name D_57db1f8("AnimationExt", false);
    return D_57db1f8;
}

/* derived names: the named bits of "flags": guarded static slot tables (0x57db0a0, guard 0x57db098; vtable 0x16c7020, the
 * destructor 0x1331ee0 registered with __cxa_atexit) */
inline Object016c7020 &flagsNames057db0a0() /* derived name */
{
    static Object016c7020 D_57db0a0;
    return D_57db0a0;
}

/* derived names: the registration of the class "CharacterAnimationExt" under "AnimationExt" (0x4e40 bytes), once, on the heap
 * of the table's third owner (the thread's heap switched and put back in line, as FUN_00d457d0):
 * its fields, each set on one record and appended to a locked local array under the array's lock:
 * "flags" at +0x4c (kind 0x1, on the table flagsNames); "interpParams" at +0x4e30 (kind 0x7);
 * "interpRate" at +0x4e28 (kind 0x4, flags 0x2); "suspendDistance" at +0x4e10 (kind 0x4);
 * "SelectedClip" at +0x4a20 (kind 0xc, flags 0x13); "BoneLookAhead" at +0x4aa8 (kind 0xc, flags
 * 0x12); "BoneLookAheadTargetBones" at +0x4ab0 (kind 0xa, flags 0x10012);
 * "BoneLookAheadTargetAttributes" at +0x4ac8 (kind 0xa, flags 0x10012);
 * "BoneLookAheadTargetAddAttrs" at +0x4ae0 (kind 0xa, flags 0x10012);
 * "ValidBoneLookAheadDebugDisplay" at +0x4af8 (kind 0x0, flags 0x12);
 * "BoneLookAheadDebugDisplayMode" at +0x4afc (kind 0x1, flags 0x12); "IsUpdateBones" at +0x4e14
 * (kind 0x0, flags 0x2); "ExecutionLevelOfDetail" at +0x4e18 (kind 0x0, flags 0x2); "streamUsage"
 * at +0x4e0c (kind 0x4, flags 0x13); "isSoundMarkerOff" at +0x4e00 (kind 0x0, flags 0x2);
 * "preProcessCounter" at +0x4e1c (kind 0x1, flags 0x3); "postProcessCounter" at +0x4e20 (kind 0x1,
 * flags 0x3); then the registry's entry (0x525379) */
// NONMATCHING: module only: 1960/1963 in the wide mini with leaf_00d0c810.cpp, 9378 bytes as the base: the
// family's post-RA residual (the record's names zero store after `mov r13d, 1`)
void FUN_00523080()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0];
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2];
    if (!D_57db090) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        Object016c7020 &flagsTable = flagsNames057db0a0();
        if (flagsTable.size() == 0) {
            flagsTable.set(Name("Disable"), 0, 0, 0);
            flagsTable.set(Name("UseDelay"), 1, 3, 0);
            flagsTable.set(Name("UseDelayPost"), 2, 3, 0);
            flagsTable.set(Name("UseSystemDelta"), 3, 0, 0);
            flagsTable.set(Name("FreezeSample"), 4, 0, 0);
            flagsTable.set(Name("HighPriority"), 5, 0, 0);
            flagsTable.set(Name("KeepDynamics"), 6, 0, 0);
            flagsTable.set(Name("AutoDisconnect"), 7, 2, 0);
            flagsTable.set(Name("Interpolate"), 8, 2, 0);
            flagsTable.set(Name("NoGenerateASMOldQueueEvent"), 9, 2, 0);
            flagsTable.set(Name("Demo"), 10, 2, 0);
            flagsTable.set(Name("DebugDisp"), 11, 2, 0);
            flagsTable.set(Name("DistanceSuspend"), 12, 3, 0);
        }
        field.setNamed(0x1, 0x0, &flagsTable, Name("flags", false), 0x4c);
        fields.push(field);
        field.set(0x7, 0x0, Name("interpParams", false), noTypeName(), 0x4e30);
        fields.push(field);
        field.set(0x4, 0x2, Name("interpRate", false), noTypeName(), 0x4e28);
        fields.push(field);
        field.set(0x4, 0x0, Name("suspendDistance", false), noTypeName(), 0x4e10);
        fields.push(field);
        field.set(0xc, 0x13, Name("SelectedClip", false), customAnimationClipName(), 0x4a20);
        fields.push(field);
        field.set(0xc, 0x12, Name("BoneLookAhead", false), animationBoneLookAhead3Name(), 0x4aa8);
        fields.push(field);
        field.set(0xa, 0x10012, Name("BoneLookAheadTargetBones", false), noTypeName(), 0x4ab0);
        fields.push(field);
        field.set(0xa, 0x10012, Name("BoneLookAheadTargetAttributes", false), noTypeName(), 0x4ac8);
        fields.push(field);
        field.set(0xa, 0x10012, Name("BoneLookAheadTargetAddAttrs", false), noTypeName(), 0x4ae0);
        fields.push(field);
        field.set(0x0, 0x12, Name("ValidBoneLookAheadDebugDisplay", false), noTypeName(), 0x4af8);
        fields.push(field);
        field.set(0x1, 0x12, Name("BoneLookAheadDebugDisplayMode", false), noTypeName(), 0x4afc);
        fields.push(field);
        field.set(0x0, 0x2, Name("IsUpdateBones", false), noTypeName(), 0x4e14);
        fields.push(field);
        field.set(0x0, 0x2, Name("ExecutionLevelOfDetail", false), noTypeName(), 0x4e18);
        fields.push(field);
        field.set(0x4, 0x13, Name("streamUsage", false), noTypeName(), 0x4e0c);
        fields.push(field);
        field.set(0x0, 0x2, Name("isSoundMarkerOff", false), noTypeName(), 0x4e00);
        fields.push(field);
        field.set(0x1, 0x3, Name("preProcessCounter", false), noTypeName(), 0x4e1c);
        fields.push(field);
        field.set(0x1, 0x3, Name("postProcessCounter", false), noTypeName(), 0x4e20);
        fields.push(field);
        fields.lock.unlock();
        D_57db090 = FUN_00cbb0e0(D_5945a38, characterAnimationExtName(), animationExtName().index,
                                 0x4e40, &fields, 0x100, FUN_00522f20, FUN_00523070, 0, 0);
    }
    D_16dc090 = saved;
}
