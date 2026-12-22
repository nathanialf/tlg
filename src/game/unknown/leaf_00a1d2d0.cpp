/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_names05949950.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016c73f0.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_record002033c0.h"

/* derived names: the creators and the deleters the registrations hand the registry
 * (leaf_00b49c30.cpp, leaf_00b49de0.cpp, leaf_00a16020.cpp, leaf_00a162a0.cpp, leaf_00b49df0.cpp, leaf_00b49f70.cpp, leaf_00a17230.cpp, leaf_00a17380.cpp, leaf_00a17070.cpp, leaf_00a17220.cpp, leaf_00a17690.cpp, leaf_00a17920.cpp, leaf_00a25d80.cpp, leaf_00a1d2c0.cpp),
 * and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_00b49c30(void *, const Name &name);
void FUN_00b49de0(Object00cb65f0 *object);
Object016b9108 *FUN_00a16020(void *, const Name &name);
void FUN_00a162a0(Object00cb65f0 *object);
Object016b9108 *FUN_00b49df0(void *, const Name &name);
void FUN_00b49f70(Object00cb65f0 *object);
Object016b9108 *FUN_00a17230(void *, const Name &name);
void FUN_00a17380(Object00cb65f0 *object);
Object016b9108 *FUN_00a17070(void *, const Name &name);
void FUN_00a17220(Object00cb65f0 *object);
Object016b9108 *FUN_00a17690(void *, const Name &name);
void FUN_00a17920(Object00cb65f0 *object);
Object016b9108 *FUN_00a1cfe0(void *, const Name &name);
void FUN_00a1d2c0(Object00cb65f0 *object);

/* derived names: registrations of other classes, called first (each calls 0xcbb0e0) */
void FUN_00a19910();
Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, Array05943280<Record002033c0> *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* derived names: the object the registration of CondorState hands the registry as its ninth argument: D_17ac6e0,
 * an 8-byte object: its vptr 0x16ce198 alone; its class is not modelled here, so it is declared and its address passed */
class Object016ce188;
extern Object016ce188 D_17ac6e0;

/* derived names: the object the registration of GameProgress hands the registry as its ninth argument: D_17ac6e8,
 * an 8-byte object: its vptr 0x16ce288 alone; its class is not modelled here, so it is declared and its address passed */
class Object016ce278;
extern Object016ce278 D_17ac6e8;

/* the registered types of GameConfig, CondorState, GuideProgress, GameProgress_Breakable, GameProgress_Breakable_Val, GameProgress, SaveData */
extern Type00503fb0 *D_5833b40; /* derived name */
extern Type00503fb0 *D_5826e98; /* derived name */
extern Type00503fb0 *D_5833b80; /* derived name */
extern Type00503fb0 *D_5826ea8; /* derived name */
extern Type00503fb0 *D_5826ea0; /* derived name */
extern Type00503fb0 *D_5826eb0; /* derived name */
extern Type00503fb0 *D_58270e0; /* derived name */

/* derived names: guarded name statics (0x57c9dc8 (guard 0x57c9dc0), 0x58270f0 (guard 0x58270e8), 0x57ccf08 (guard 0x57ccf00), 0x5826f60 (guard 0x5826f58), 0x5826ec0 (guard 0x5826eb8), 0x5826ed0 (guard 0x5826ec8), 0x5826f70 (guard 0x5826f68), 0x58270d8 (guard 0x58270d0), 0x5827100 (guard 0x58270f8)), each registered with
 * Name's destructor 0x1331800 */
inline const Name &noTypeName() /* derived name */
{
    static Name D_57c9dc8;
    return D_57c9dc8;
}

inline const Name &gameConfigName() /* derived name */
{
    static Name D_58270f0("GameConfig", false);
    return D_58270f0;
}

inline const Name &condorStateName() /* derived name */
{
    static Name D_57ccf08("CondorState", false);
    return D_57ccf08;
}

inline const Name &guideProgressName() /* derived name */
{
    static Name D_5826f60("GuideProgress", false);
    return D_5826f60;
}

inline const Name &gameProgressBreakableValName() /* derived name */
{
    static Name D_5826ec0("GameProgress_Breakable_Val", false);
    return D_5826ec0;
}

inline const Name &gameProgressBreakableName() /* derived name */
{
    static Name D_5826ed0("GameProgress_Breakable", false);
    return D_5826ed0;
}

inline const Name &gameProgressName() /* derived name */
{
    static Name D_5826f70("GameProgress", false);
    return D_5826f70;
}

inline const Name &perpetualDataName() /* derived name */
{
    static Name D_58270d8("PerpetualData", false);
    return D_58270d8;
}

inline const Name &saveDataName() /* derived name */
{
    static Name D_5827100("SaveData", false);
    return D_5827100;
}

/* derived names: the named values of "pauseMenuType": guarded static tables (0x5833b50, guard 0x5833b48, vtable 0x16c73f0; each registered
 * with its destructor through __cxa_atexit) */
inline Object016c73f0 &pauseMenuTypeNames05833b50() /* derived name */
{
    static Object016c73f0 D_5833b50;
    return D_5833b50;
}

/* derived names: the registration of the class "GameConfig" under "Object", the first of the names at 0x5949950 (0x88 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0):its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "buildId" at +0x24 (kind 0xa, flags 0x0); "language" at +0x28 (kind 0xa, flags 0x0); "guideSystem" at +0x2c (kind 0x0, flags 0x2); "spellSystem" at +0x30 (kind 0x0, flags 0x2); "gesture" at +0x34 (kind 0x0, flags 0x0); "autoGrab" at +0x38 (kind 0x0, flags 0x3); "vibration" at +0x3c (kind 0x0, flags 0x2); "screenBrightness" at +0x48 (kind 0x4, flags 0x0); "soundMode" at +0x4c (kind 0x0, flags 0x0); "bgmVolume" at +0x50 (kind 0x4, flags 0x0); "seVolume" at +0x54 (kind 0x4, flags 0x0); "voiceVolume" at +0x58 (kind 0x4, flags 0x0); "cameraSpeedV" at +0x40 (kind 0x4, flags 0x0); "cameraSpeedH" at +0x44 (kind 0x4, flags 0x0); "pauseMenuType" at +0x5c (kind 0x0, flags 0x2, on the table pauseMenuTypeNames); "dbgNoLoadLOD" at +0x60 (kind 0x0, flags 0x2); "dbgAutoTrico" at +0x64 (kind 0x0, flags 0x2); "dbgEnableGI" at +0x68 (kind 0x0, flags 0x2); "dbgDisablePauseMenu" at +0x6c (kind 0x0, flags 0x2); "dbgDisableTriDockMenu" at +0x70 (kind 0x0, flags 0x2); "dbgDisableTitleMenu" at +0x74 (kind 0x0, flags 0x2); "dbgDisableRestartSpell" at +0x78 (kind 0x0, flags 0x2); "dbgDisableSmallAnimalGen" at +0x7c (kind 0x0, flags 0x2); "dbgDispTreasureState" at +0x80 (kind 0x0, flags 0x2); "dbgDispFramerate" at +0x84 (kind 0x0, flags 0x2); then the registry's entry (0xa1fc16) */
inline void registerGameConfig()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5833b40) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0xa, 0x0, Name("buildId", false), noTypeName(), 0x24);
        fields.push(field);
        field.set(0xa, 0x0, Name("language", false), noTypeName(), 0x28, 1);
        fields.push(field);
        field.set(0x0, 0x2, Name("guideSystem", false), noTypeName(), 0x2c);
        fields.push(field);
        field.set(0x0, 0x2, Name("spellSystem", false), noTypeName(), 0x30);
        fields.push(field);
        field.set(0x0, 0x0, Name("gesture", false), noTypeName(), 0x34);
        fields.push(field);
        field.set(0x0, 0x3, Name("autoGrab", false), noTypeName(), 0x38);
        fields.push(field);
        field.set(0x0, 0x2, Name("vibration", false), noTypeName(), 0x3c);
        fields.push(field);
        field.set(0x4, 0x0, Name("screenBrightness", false), noTypeName(), 0x48);
        fields.push(field);
        field.set(0x0, 0x0, Name("soundMode", false), noTypeName(), 0x4c);
        fields.push(field);
        field.set(0x4, 0x0, Name("bgmVolume", false), noTypeName(), 0x50);
        fields.push(field);
        field.set(0x4, 0x0, Name("seVolume", false), noTypeName(), 0x54);
        fields.push(field);
        field.set(0x4, 0x0, Name("voiceVolume", false), noTypeName(), 0x58);
        fields.push(field);
        field.set(0x4, 0x0, Name("cameraSpeedV", false), noTypeName(), 0x40);
        fields.push(field);
        field.set(0x4, 0x0, Name("cameraSpeedH", false), noTypeName(), 0x44);
        fields.push(field);
        Object016c73f0 &pauseMenuTypeTable = pauseMenuTypeNames05833b50();
        if (pauseMenuTypeTable.size() == 0) {
            pauseMenuTypeTable.add(Name("IgnorePause"), 0);
            pauseMenuTypeTable.add(Name("InGamePause"), 1);
            pauseMenuTypeTable.add(Name("InCutscenePause"), 2);
        }
        field.setNamed(0x0, 0x2, &pauseMenuTypeTable, Name("pauseMenuType", false), 0x5c);
        fields.push(field);
        field.set(0x0, 0x2, Name("dbgNoLoadLOD", false), noTypeName(), 0x60);
        fields.push(field);
        field.set(0x0, 0x2, Name("dbgAutoTrico", false), noTypeName(), 0x64);
        fields.push(field);
        field.set(0x0, 0x2, Name("dbgEnableGI", false), noTypeName(), 0x68);
        fields.push(field);
        field.set(0x0, 0x2, Name("dbgDisablePauseMenu", false), noTypeName(), 0x6c);
        fields.push(field);
        field.set(0x0, 0x2, Name("dbgDisableTriDockMenu", false), noTypeName(), 0x70);
        fields.push(field);
        field.set(0x0, 0x2, Name("dbgDisableTitleMenu", false), noTypeName(), 0x74);
        fields.push(field);
        field.set(0x0, 0x2, Name("dbgDisableRestartSpell", false), noTypeName(), 0x78);
        fields.push(field);
        field.set(0x0, 0x2, Name("dbgDisableSmallAnimalGen", false), noTypeName(), 0x7c);
        fields.push(field);
        field.set(0x0, 0x2, Name("dbgDispTreasureState", false), noTypeName(), 0x80);
        fields.push(field);
        field.set(0x0, 0x2, Name("dbgDispFramerate", false), noTypeName(), 0x84);
        fields.push(field);
        fields.lock.unlock();
        D_5833b40 = FUN_00cbb0e0(D_5945a38, gameConfigName(), D_5949950[0].index, 0x88, &fields,
                                 0x100, FUN_00b49c30, FUN_00b49de0, 0, 2);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "CondorState" under "Object", the first of the names at 0x5949950 (0x1c0 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0):its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "actionMemorySerialize" at +0x1a0 (kind 0xa, flags 0x10200); "spearInfoListSerialize" at +0x188 (kind 0xa, flags 0x10200); "satiety" at +0x148 (kind 0x0, flags 0x0); "condorEatBarrelNum" at +0x168 (kind 0x0, flags 0x0); "condorEatPotNum" at +0x16c (kind 0x0, flags 0x0); "condorEatNum" at +0x170 (kind 0x0, flags 0x0); "condorEatTotalNum" at +0x174 (kind 0x0, flags 0x0); "condorEatBarrelTotalNum" at +0x178 (kind 0x0, flags 0x0); "condorEatNum_careCH" at +0x17c (kind 0x0, flags 0x0); "killingScoldedCount" at +0x180 (kind 0x0, flags 0x0); then the registry's entry (0xa20e74) */
inline void registerCondorState()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5826e98) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0xa, 0x10200, Name("actionMemorySerialize", false), noTypeName(), 0x1a0);
        fields.push(field);
        field.set(0xa, 0x10200, Name("spearInfoListSerialize", false), noTypeName(), 0x188);
        fields.push(field);
        field.set(0x0, 0x0, Name("satiety", false), noTypeName(), 0x148);
        fields.push(field);
        field.set(0x0, 0x0, Name("condorEatBarrelNum", false), noTypeName(), 0x168);
        fields.push(field);
        field.set(0x0, 0x0, Name("condorEatPotNum", false), noTypeName(), 0x16c);
        fields.push(field);
        field.set(0x0, 0x0, Name("condorEatNum", false), noTypeName(), 0x170);
        fields.push(field);
        field.set(0x0, 0x0, Name("condorEatTotalNum", false), noTypeName(), 0x174);
        fields.push(field);
        field.set(0x0, 0x0, Name("condorEatBarrelTotalNum", false), noTypeName(), 0x178);
        fields.push(field);
        field.set(0x0, 0x0, Name("condorEatNum_careCH", false), noTypeName(), 0x17c);
        fields.push(field);
        field.set(0x0, 0x0, Name("killingScoldedCount", false), noTypeName(), 0x180);
        fields.push(field);
        fields.lock.unlock();
        D_5826e98 = FUN_00cbb0e0(D_5945a38, condorStateName(), D_5949950[0].index, 0x1c0, &fields,
                                 0x100, FUN_00a16020, FUN_00a162a0, &D_17ac6e0, 2);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "GuideProgress" under "Object", the first of the names at 0x5949950 (0x40 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0):its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "Hash" at +0x24 (kind 0x0, flags 0x0); "norma" at +0x28 (kind 0x0, flags 0x10000); then the registry's entry (0xa214c1) */
inline void registerGuideProgress()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5833b80) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0x0, 0x0, Name("Hash", false), noTypeName(), 0x24);
        fields.push(field);
        field.set(0x0, 0x10000, Name("norma", false), noTypeName(), 0x28);
        fields.push(field);
        fields.lock.unlock();
        D_5833b80 = FUN_00cbb0e0(D_5945a38, guideProgressName(), D_5949950[0].index, 0x40, &fields,
                                 0x100, FUN_00b49df0, FUN_00b49f70, 0, 2);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "GameProgress_Breakable" under "Object", the first of the names at 0x5949950 (0x40 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0):its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "states" at +0x28 (kind 0xc, flags 0x10000); then the registry's entry (0xa219cf) */
inline void registerGameProgress_Breakable()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5826ea8) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0xc, 0x10000, Name("states", false), gameProgressBreakableValName(), 0x28);
        fields.push(field);
        fields.lock.unlock();
        D_5826ea8 = FUN_00cbb0e0(D_5945a38, gameProgressBreakableName(), D_5949950[0].index, 0x40,
                                 &fields, 0x100, FUN_00a17230, FUN_00a17380, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "GameProgress_Breakable_Val" under "Object", the first of the names at 0x5949950 (0x58 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0):its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "parent" at +0x24 (kind 0xa, flags 0x0); "parts" at +0x28 (kind 0xa, flags 0x10000); "status" at +0x40 (kind 0xa, flags 0x10000); then the registry's entry (0xa221a3) */
inline void registerGameProgress_Breakable_Val()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5826ea0) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0xa, 0x0, Name("parent", false), noTypeName(), 0x24);
        fields.push(field);
        field.set(0xa, 0x10000, Name("parts", false), noTypeName(), 0x28);
        fields.push(field);
        field.set(0xa, 0x10000, Name("status", false), noTypeName(), 0x40);
        fields.push(field);
        fields.lock.unlock();
        D_5826ea0 = FUN_00cbb0e0(D_5945a38, gameProgressBreakableValName(), D_5949950[0].index,
                                 0x58, &fields, 0x100, FUN_00a17070, FUN_00a17220, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "GameProgress" under "Object", the first of the names at 0x5949950 (0x328 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0):its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "Stage" at +0x24 (kind 0xa, flags 0x0); "Scene" at +0x28 (kind 0xa, flags 0x0); "playableSec" at +0x2c (kind 0x1, flags 0x0); "playableSubSec" at +0x30 (kind 0x4, flags 0x0); "tatooLevel" at +0x50 (kind 0x4, flags 0x0); "tatooLevelStock" at +0x38 (kind 0x4, flags 0x10000); "condorPainCounter" at +0x58 (kind 0x4, flags 0x0); "soldierKillByCondor" at +0x54 (kind 0x0, flags 0x0); "guideProgress" at +0x60 (kind 0xc, flags 0x0); "condorState" at +0x68 (kind 0xc, flags 0x0); "hungryEvent" at +0x70 (kind 0x1, flags 0x10000); "condorEatenBarrels" at +0x88 (kind 0x1, flags 0x10000); "breakableStates" at +0xa0 (kind 0xc, flags 0x0); "objectStatesSerialize" at +0x310 (kind 0xa, flags 0x10000); "SkipNextStage" at +0x2c8 (kind 0xa, flags 0x2); "SkipNextScene" at +0x2cc (kind 0xa, flags 0x2); "HaveTrigger" at +0x2d0 (kind 0x0, flags 0x2); "HaveColorSpray" at +0x2d4 (kind 0x0, flags 0x2); "CondorNear" at +0x2d8 (kind 0x0, flags 0x2); "BoyInCage" at +0x2dc (kind 0x0, flags 0x2); "BoyInCage_Force" at +0x2e0 (kind 0x0, flags 0x2); "BoyCannotDeath" at +0x2e4 (kind 0x0, flags 0x2); "CondorEatBarrelNum" at +0x2e8 (kind 0x0, flags 0x2); "CondorEatPotNum" at +0x2ec (kind 0x0, flags 0x2); "CondorEatNum" at +0x2f0 (kind 0x0, flags 0x2); "CondorEatTotalNum" at +0x2f4 (kind 0x0, flags 0x2); "CondorToiletCount" at +0x2f8 (kind 0x0, flags 0x2); "TestParticle" at +0x2fc (kind 0x0, flags 0x2); "AutoTrico" at +0x300 (kind 0x0, flags 0x2); "EnableGI" at +0x304 (kind 0x0, flags 0x2); "NightTime" at +0x308 (kind 0x0, flags 0x2); then the registry's entry (0xa253ae) */
inline void registerGameProgress()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5826eb0) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0xa, 0x0, Name("Stage", false), noTypeName(), 0x24);
        fields.push(field);
        field.set(0xa, 0x0, Name("Scene", false), noTypeName(), 0x28);
        fields.push(field);
        field.set(0x1, 0x0, Name("playableSec", false), noTypeName(), 0x2c);
        fields.push(field);
        field.set(0x4, 0x0, Name("playableSubSec", false), noTypeName(), 0x30);
        fields.push(field);
        field.set(0x4, 0x0, Name("tatooLevel", false), noTypeName(), 0x50);
        fields.push(field);
        field.set(0x4, 0x10000, Name("tatooLevelStock", false), noTypeName(), 0x38);
        fields.push(field);
        field.set(0x4, 0x0, Name("condorPainCounter", false), noTypeName(), 0x58);
        fields.push(field);
        field.set(0x0, 0x0, Name("soldierKillByCondor", false), noTypeName(), 0x54);
        fields.push(field);
        field.set(0xc, 0x0, Name("guideProgress", false), guideProgressName(), 0x60);
        fields.push(field);
        field.set(0xc, 0x0, Name("condorState", false), condorStateName(), 0x68);
        fields.push(field);
        field.set(0x1, 0x10000, Name("hungryEvent", false), noTypeName(), 0x70);
        fields.push(field);
        field.set(0x1, 0x10000, Name("condorEatenBarrels", false), noTypeName(), 0x88);
        fields.push(field);
        field.set(0xc, 0x0, Name("breakableStates", false), gameProgressBreakableName(), 0xa0);
        fields.push(field);
        field.set(0xa, 0x10000, Name("objectStatesSerialize", false), noTypeName(), 0x310);
        fields.push(field);
        field.set(0xa, 0x2, Name("SkipNextStage", false), noTypeName(), 0x2c8);
        fields.push(field);
        field.set(0xa, 0x2, Name("SkipNextScene", false), noTypeName(), 0x2cc);
        fields.push(field);
        field.set(0x0, 0x2, Name("HaveTrigger", false), noTypeName(), 0x2d0);
        fields.push(field);
        field.set(0x0, 0x2, Name("HaveColorSpray", false), noTypeName(), 0x2d4);
        fields.push(field);
        field.set(0x0, 0x2, Name("CondorNear", false), noTypeName(), 0x2d8);
        fields.push(field);
        field.set(0x0, 0x2, Name("BoyInCage", false), noTypeName(), 0x2dc);
        fields.push(field);
        field.set(0x0, 0x2, Name("BoyInCage_Force", false), noTypeName(), 0x2e0);
        fields.push(field);
        field.set(0x0, 0x2, Name("BoyCannotDeath", false), noTypeName(), 0x2e4);
        fields.push(field);
        field.set(0x0, 0x2, Name("CondorEatBarrelNum", false), noTypeName(), 0x2e8);
        fields.push(field);
        field.set(0x0, 0x2, Name("CondorEatPotNum", false), noTypeName(), 0x2ec);
        fields.push(field);
        field.set(0x0, 0x2, Name("CondorEatNum", false), noTypeName(), 0x2f0);
        fields.push(field);
        field.set(0x0, 0x2, Name("CondorEatTotalNum", false), noTypeName(), 0x2f4);
        fields.push(field);
        field.set(0x0, 0x2, Name("CondorToiletCount", false), noTypeName(), 0x2f8);
        fields.push(field);
        field.set(0x0, 0x2, Name("TestParticle", false), noTypeName(), 0x2fc);
        fields.push(field);
        field.set(0x0, 0x2, Name("AutoTrico", false), noTypeName(), 0x300);
        fields.push(field);
        field.set(0x0, 0x2, Name("EnableGI", false), noTypeName(), 0x304);
        fields.push(field);
        field.set(0x0, 0x2, Name("NightTime", false), noTypeName(), 0x308);
        fields.push(field);
        fields.lock.unlock();
        D_5826eb0 = FUN_00cbb0e0(D_5945a38, gameProgressName(), D_5949950[0].index, 0x328, &fields,
                                 0x100, FUN_00a17690, FUN_00a17920, &D_17ac6e8, 2);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "SaveData" under "Object", the first of the names at 0x5949950 (0x68 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0):its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "gameConfig" at +0x28 (kind 0xc, flags 0x0); "perpetualData" at +0x30 (kind 0xc, flags 0x0); "gameProgress" at +0x38 (kind 0xc, flags 0x0); then the registry's entry (0xa25bd7) */
inline void registerSaveData()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_58270e0) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0xc, 0x0, Name("gameConfig", false), gameConfigName(), 0x28);
        fields.push(field);
        field.set(0xc, 0x0, Name("perpetualData", false), perpetualDataName(), 0x30);
        fields.push(field);
        field.set(0xc, 0x0, Name("gameProgress", false), gameProgressName(), 0x38);
        fields.push(field);
        fields.lock.unlock();
        D_58270e0 = FUN_00cbb0e0(D_5945a38, saveDataName(), D_5949950[0].index, 0x68, &fields,
                                 0x100, FUN_00a1cfe0, FUN_00a1d2c0, 0, 2);
    }
    D_16dc090 = saved;
}

/* derived name: the registrations of "GameConfig" and "CondorState" and "GuideProgress" and "GameProgress_Breakable" and "GameProgress_Breakable_Val" and "GameProgress" and "SaveData", in this order */
// NONMATCHING: 7302/7372, 35458 bytes for 35490 in a mini with the creators' units (r2088 u_a1d.txt): six of the
// eight segments equal in size; the two three-field registrations (GameProgress_Breakable_Val at 0xa21bcb and
// SaveData at 0xa255ab) are 16 bytes short each: the three-set class (the base reloads the old index after
// four of the six `lock inc`, RRRRKK; the build keeps it in all six). FUN_00a1cfe0 (its creator) is a draft.
void FUN_00a1d2d0()
{
    registerGameConfig();
    registerCondorState();
    registerGuideProgress();
    FUN_00a19910();
    registerGameProgress_Breakable();
    registerGameProgress_Breakable_Val();
    registerGameProgress();
    registerSaveData();
}
