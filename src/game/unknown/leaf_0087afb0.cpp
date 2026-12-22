/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_names05949950.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016c7020.h"
#include "tlg_game_object016c73f0.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_record002033c0.h"

/* derived names: the creators and the deleters the registrations hand the registry
 * (leaf_00879080.cpp, leaf_008791e0.cpp, leaf_00879380.cpp, leaf_008794e0.cpp, leaf_008794f0.cpp,
 * leaf_008796f0.cpp, leaf_008791f0.cpp, leaf_00879370.cpp, leaf_00879700.cpp, leaf_00879870.cpp,
 * leaf_00879880.cpp, leaf_008799d0.cpp),
 * and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_00879080(void *, const Name &name);
void FUN_008791e0(Object00cb65f0 *object);
Object016b9108 *FUN_00879380(void *, const Name &name);
void FUN_008794e0(Object00cb65f0 *object);
Object016b9108 *FUN_008794f0(void *, const Name &name);
void FUN_008796f0(Object00cb65f0 *object);
Object016b9108 *FUN_008791f0(void *, const Name &name);
void FUN_00879370(Object00cb65f0 *object);
Object016b9108 *FUN_00879700(void *, const Name &name);
void FUN_00879870(Object00cb65f0 *object);
Object016b9108 *FUN_00879880(void *, const Name &name);
void FUN_008799d0(Object00cb65f0 *object);
Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, Array05943280<Record002033c0> *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* the registered types of OpeningCreditParam, UiPartsInfoParam, MenuManagerSetting, StaffrollParam, MenuLayoutExt, MenuManager */
extern Type00503fb0 *D_581e410; /* derived name */
extern Type00503fb0 *D_581e420; /* derived name */
extern Type00503fb0 *D_581e428; /* derived name */
extern Type00503fb0 *D_581e418; /* derived name */
extern Type00503fb0 *D_581e430; /* derived name */
extern Type00503fb0 *D_581e438; /* derived name */

/* derived names: guarded name statics (0x57c9dc8 (guard 0x57c9dc0), 0x581e448 (guard 0x581e440),
 * 0x581e5c8 (guard 0x581e5c0), 0x581e458 (guard 0x581e450), 0x581e5d8 (guard 0x581e5d0), 0x581e620
 * (guard 0x581e618), 0x57ca3b8 (guard 0x57ca3b0), 0x581e758 (guard 0x581e750), 0x57c93b0 (guard
 * 0x57c93a8)), each registered with Name's destructor 0x1331800 */
inline const Name &noTypeName() /* derived name */
{
    static Name D_57c9dc8;
    return D_57c9dc8;
}

inline const Name &openingCreditParamName() /* derived name */
{
    static Name D_581e448("OpeningCreditParam", false);
    return D_581e448;
}

inline const Name &uiPartsInfoParamName() /* derived name */
{
    static Name D_581e5c8("UiPartsInfoParam", false);
    return D_581e5c8;
}

inline const Name &staffrollParamName() /* derived name */
{
    static Name D_581e458("StaffrollParam", false);
    return D_581e458;
}

inline const Name &menuManagerSettingName() /* derived name */
{
    static Name D_581e5d8("MenuManagerSetting", false);
    return D_581e5d8;
}

inline const Name &menuLayoutExtName() /* derived name */
{
    static Name D_581e620("MenuLayoutExt", false);
    return D_581e620;
}

inline const Name &entityExtName() /* derived name */
{
    static Name D_57ca3b8("EntityExt", false);
    return D_57ca3b8;
}

inline const Name &menuManagerName() /* derived name */
{
    static Name D_581e758("MenuManager", false);
    return D_581e758;
}

inline const Name &taskName() /* derived name */
{
    static Name D_57c93b0("Task", false);
    return D_57c93b0;
}

/* derived names: the named values of "resFlag", "aligment": guarded static tables (0x581e468, guard
 * 0x581e460, vtable 0x16c7020; 0x581e590, guard 0x581e588, vtable 0x16c73f0; each registered with
 * its destructor through __cxa_atexit) */
inline Object016c7020 &resFlagNames0581e468() /* derived name */
{
    static Object016c7020 D_581e468;
    return D_581e468;
}

inline Object016c73f0 &aligmentNames0581e590() /* derived name */
{
    static Object016c73f0 D_581e590;
    return D_581e590;
}

/* derived names: the named values of "mayaAligment": guarded static tables (0x581e5e8, guard
 * 0x581e5e0, vtable 0x16c73f0; each registered with its destructor through __cxa_atexit) */
inline Object016c73f0 &mayaAligmentNames0581e5e8() /* derived name */
{
    static Object016c73f0 D_581e5e8;
    return D_581e5e8;
}

/* derived names: the named values of "spellSystem": guarded static tables (0x581e630, guard
 * 0x581e628, vtable 0x16c7020; each registered with its destructor through __cxa_atexit) */
inline Object016c7020 &spellSystemNames0581e630() /* derived name */
{
    static Object016c7020 D_581e630;
    return D_581e630;
}

/* derived names: the registration of the class "OpeningCreditParam" under "Object" (0x38 bytes),
 * once, on the heap of the table's third owner (the thread's heap switched and put back in line, as
 * FUN_00d457d0): its fields, each set on one record and appended to a locked local array under the
 * array's lock: "startDemoStateName" at +0x24 (kind 0xa); "startDemoPlayTime" at +0x28 (kind 0x4);
 * "creditEntityName" at +0x2c (kind 0xa); "posX" at +0x30 (kind 0x4); "posY" at +0x34 (kind 0x4);
 * then the registry's entry (0x87b95b) */
inline void registerOpeningCreditParam()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_581e410) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0xa, 0x0, Name("startDemoStateName", false), noTypeName(), 0x24);
        fields.push(field);
        field.set(0x4, 0x0, Name("startDemoPlayTime", false), noTypeName(), 0x28);
        fields.push(field);
        field.set(0xa, 0x0, Name("creditEntityName", false), noTypeName(), 0x2c);
        fields.push(field);
        field.set(0x4, 0x0, Name("posX", false), noTypeName(), 0x30);
        fields.push(field);
        field.set(0x4, 0x0, Name("posY", false), noTypeName(), 0x34);
        fields.push(field);
        fields.lock.unlock();
        D_581e410 = FUN_00cbb0e0(D_5945a38, openingCreditParamName(), D_5949950[0].index, 0x38,
                                 &fields, 0x100, FUN_00879080, FUN_008791e0, 0, 2);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "UiPartsInfoParam" under "Object" (0x50 bytes),
 * once, on the heap of the table's third owner (the thread's heap switched and put back in line, as
 * FUN_00d457d0): its fields, each set on one record and appended to a locked local array under the
 * array's lock: "menuScene" at +0x24 (kind 0xa); "keyName" at +0x28 (kind 0xa); "resFlag" at +0x2c
 * (kind 0x1), on the table resFlagNames0581e468; "sc2LayoutEntityName" at +0x30 (kind 0xa);
 * "entityName" at +0x34 (kind 0xa); "initPosX" at +0x38 (kind 0x4); "initPosY" at +0x3c (kind 0x4);
 * "initPrioZ" at +0x4c (kind 0x4); "pivotPosX" at +0x44 (kind 0x4); "pivotPosY" at +0x48 (kind
 * 0x4); "aligment" at +0x40 (kind 0x0), on the table aligmentNames0581e590; then the registry's
 * entry (0x87cff6) */
inline void registerUiPartsInfoParam()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_581e420) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0xa, 0x0, Name("menuScene", false), noTypeName(), 0x24);
        fields.push(field);
        field.set(0xa, 0x0, Name("keyName", false), noTypeName(), 0x28);
        fields.push(field);
        Object016c7020 &resFlagTable = resFlagNames0581e468();
        if (resFlagTable.size() == 0)
            resFlagTable.set(Name("UseSc2Layout"), 0, 0, 0);
        field.setNamed(0x1, 0x0, &resFlagTable, Name("resFlag", false), 0x2c);
        fields.push(field);
        field.set(0xa, 0x0, Name("sc2LayoutEntityName", false), noTypeName(), 0x30);
        fields.push(field);
        field.set(0xa, 0x0, Name("entityName", false), noTypeName(), 0x34);
        fields.push(field);
        field.set(0x4, 0x0, Name("initPosX", false), noTypeName(), 0x38);
        fields.push(field);
        field.set(0x4, 0x0, Name("initPosY", false), noTypeName(), 0x3c);
        fields.push(field);
        field.set(0x4, 0x0, Name("initPrioZ", false), noTypeName(), 0x4c);
        fields.push(field);
        field.set(0x4, 0x0, Name("pivotPosX", false), noTypeName(), 0x44);
        fields.push(field);
        field.set(0x4, 0x0, Name("pivotPosY", false), noTypeName(), 0x48);
        fields.push(field);
        Object016c73f0 &aligmentTable = aligmentNames0581e590();
        if (aligmentTable.size() == 0) {
            aligmentTable.add(Name("Center"), 0);
            aligmentTable.add(Name("Left"), 1);
            aligmentTable.add(Name("Right"), 2);
        }
        field.setNamed(0x0, 0x0, &aligmentTable, Name("aligment", false), 0x40);
        fields.push(field);
        fields.lock.unlock();
        D_581e420 = FUN_00cbb0e0(D_5945a38, uiPartsInfoParamName(), D_5949950[0].index, 0x50,
                                 &fields, 0x100, FUN_00879380, FUN_008794e0, 0, 2);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "MenuManagerSetting" under "Object" (0x88 bytes),
 * once, on the heap of the table's third owner (the thread's heap switched and put back in line, as
 * FUN_00d457d0): its fields, each set on one record and appended to a locked local array under the
 * array's lock: "openingCreditList" at +0x28 (kind 0xc, flags 0x10000); "endingCreditList" at +0x40
 * (kind 0xc, flags 0x10000); "staffrollParam" at +0x70 (kind 0xc); "uiPartsInfoParamTbl" at +0x58
 * (kind 0xc, flags 0x10000); "openingTitleFadeIn" at +0x78 (kind 0x4); "openingTitleFadeLoop" at
 * +0x7c (kind 0x4); "openingTitleFadeOut" at +0x80 (kind 0x4); then the registry's entry (0x87de47)
 * */
inline void registerMenuManagerSetting()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_581e428) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0xc, 0x10000, Name("openingCreditList", false), openingCreditParamName(), 0x28);
        fields.push(field);
        field.set(0xc, 0x10000, Name("endingCreditList", false), openingCreditParamName(), 0x40);
        fields.push(field);
        field.set(0xc, 0x0, Name("staffrollParam", false), staffrollParamName(), 0x70);
        fields.push(field);
        field.set(0xc, 0x10000, Name("uiPartsInfoParamTbl", false), uiPartsInfoParamName(), 0x58);
        fields.push(field);
        field.set(0x4, 0x0, Name("openingTitleFadeIn", false), noTypeName(), 0x78);
        fields.push(field);
        field.set(0x4, 0x0, Name("openingTitleFadeLoop", false), noTypeName(), 0x7c);
        fields.push(field);
        field.set(0x4, 0x0, Name("openingTitleFadeOut", false), noTypeName(), 0x80);
        fields.push(field);
        fields.lock.unlock();
        D_581e428 = FUN_00cbb0e0(D_5945a38, menuManagerSettingName(), D_5949950[0].index, 0x88,
                                 &fields, 0x100, FUN_008794f0, FUN_008796f0, 0, 2);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "StaffrollParam" under "Object" (0x48 bytes), once,
 * on the heap of the table's third owner (the thread's heap switched and put back in line, as
 * FUN_00d457d0): its fields, each set on one record and appended to a locked local array under the
 * array's lock: "textureList" at +0x28 (kind 0xa, flags 0x10000); "staffrollHeight" at +0x40 (kind
 * 0x0); "staffrollTime" at +0x44 (kind 0x4); then the registry's entry (0x87e613) */
inline void registerStaffrollParam()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_581e418) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0xa, 0x10000, Name("textureList", false), noTypeName(), 0x28);
        fields.push(field);
        field.set(0x0, 0x0, Name("staffrollHeight", false), noTypeName(), 0x40);
        fields.push(field);
        field.set(0x4, 0x0, Name("staffrollTime", false), noTypeName(), 0x44);
        fields.push(field);
        fields.lock.unlock();
        D_581e418 = FUN_00cbb0e0(D_5945a38, staffrollParamName(), D_5949950[0].index, 0x48, &fields,
                                 0x100, FUN_008791f0, FUN_00879370, 0, 2);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "MenuLayoutExt" under "EntityExt" (0x60 bytes),
 * once, on the heap of the table's third owner (the thread's heap switched and put back in line, as
 * FUN_00d457d0): its fields, each set on one record and appended to a locked local array under the
 * array's lock: "mayaPosition" at +0x40 (kind 0x7, flags 0x41); "mayaAligment" at +0x50 (kind 0x0,
 * flags 0x41), on the table mayaAligmentNames0581e5e8; then the registry's entry (0x87ee7c) */
inline void registerMenuLayoutExt()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_581e430) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0x7, 0x41, Name("mayaPosition", false), noTypeName(), 0x40);
        fields.push(field);
        Object016c73f0 &mayaAligmentTable = mayaAligmentNames0581e5e8();
        if (mayaAligmentTable.size() == 0) {
            mayaAligmentTable.add(Name("Center"), 0);
            mayaAligmentTable.add(Name("Left"), 1);
            mayaAligmentTable.add(Name("Right"), 2);
        }
        field.setNamed(0x0, 0x41, &mayaAligmentTable, Name("mayaAligment", false), 0x50);
        fields.push(field);
        fields.lock.unlock();
        D_581e430 = FUN_00cbb0e0(D_5945a38, menuLayoutExtName(), entityExtName().index, 0x60,
                                 &fields, 0x100, FUN_00879700, FUN_00879870, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "MenuManager" under "Task" (0x250 bytes), once, on
 * the heap of the table's third owner (the thread's heap switched and put back in line, as
 * FUN_00d457d0): its fields, each set on one record and appended to a locked local array under the
 * array's lock: "setting" at +0x238 (kind 0xc); "firstPowerOnGame" at +0x240 (kind 0x0);
 * "forceDisableTriDock" at +0x98 (kind 0x0); "colorSprayDebugColor" at +0x228 (kind 0x9);
 * "guideProgressNumber" at +0x244 (kind 0x0); "notModifyFadeValue" at +0x248 (kind 0x0); then the
 * registry's entry (0x87fc9f) */
inline void registerMenuManager()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_581e438) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0xc, 0x0, Name("setting", false), menuManagerSettingName(), 0x238);
        fields.push(field);
        field.set(0x0, 0x0, Name("firstPowerOnGame", false), noTypeName(), 0x240);
        fields.push(field);
        field.set(0x0, 0x0, Name("forceDisableTriDock", false), noTypeName(), 0x98);
        fields.push(field);
        Object016c7020 &spellSystemTable = spellSystemNames0581e630();
        if (spellSystemTable.size() == 0)
            spellSystemTable.set(Name("SpellSystem"), 0, 0, 0);
        field.set(0x9, 0x0, Name("colorSprayDebugColor", false), noTypeName(), 0x228);
        fields.push(field);
        field.set(0x0, 0x0, Name("guideProgressNumber", false), noTypeName(), 0x244);
        fields.push(field);
        field.set(0x0, 0x0, Name("notModifyFadeValue", false), noTypeName(), 0x248);
        fields.push(field);
        fields.lock.unlock();
        D_581e438 = FUN_00cbb0e0(D_5945a38, menuManagerName(), taskName().index, 0x250, &fields,
                                 0x100, FUN_00879880, FUN_008799d0, 0, 2);
    }
    D_16dc090 = saved;
}

// NONMATCHING: 4158/4193 in the whole module (D116, D117): the Name-assign reload. At four field
// sets (0x87e175, 0x87e1c6, 0x87e2ed, 0x87e33e) the base compares the record's old name index in
// memory and reads it again after the lock inc of the new one (cmp [rbp-0xac], ebx; then mov edi,
// [rbp-0xac]; test rdi, rdi); this build loads it once before the compare (test edi, edi), 16
// bytes short. The same class as FUN_00e5fd10 and FUN_008c25c0.
/* derived name: the registrations of "OpeningCreditParam" and "UiPartsInfoParam" and "MenuManagerSetting" and "StaffrollParam" and "MenuLayoutExt" and "MenuManager", in this order */
void FUN_0087afb0()
{
    registerOpeningCreditParam();
    registerUiPartsInfoParam();
    registerMenuManagerSetting();
    registerStaffrollParam();
    registerMenuLayoutExt();
    registerMenuManager();
}
