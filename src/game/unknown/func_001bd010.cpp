/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_command003e4440.h"
#include "tlg_game_debuggeometries057c9c60.h"
#include "tlg_game_float2.h"
#include "tlg_game_heaps057c9f40.h"
#include "tlg_game_links00c63970.h"
#include "tlg_game_name.h"
#include "tlg_game_names05949950.h"
#include "tlg_game_object01388080.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016bdb18.h"
#include "tlg_game_object016c7020.h"
#include "tlg_game_object016c73f0.h"
#include "tlg_game_object016cac70.h"
#include "tlg_game_object016cbe98.h"
#include "tlg_game_record002033c0.h"
#include "tlg_libc.h"

/* derived names: the creator, the deleter and the script function of the
 * debug geometry (leaf_00204080.cpp, leaf_00204250.cpp; 0x204e00 is not
 * written), and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_00204080(void *, const Name &name);
void FUN_00204250(Object00cb65f0 *object);
int FUN_00204e00(lua_State *state);

/* derived names: the creators and the deleters of the editor's extra record of
 * an object and of the remapped buttons (leaf_001bba90.cpp, leaf_001bbbf0.cpp,
 * leaf_007b0720.cpp, leaf_007b0980.cpp), of the switch of an entity's
 * properties (leaf_00217680.cpp, leaf_00217890.cpp), of an entity's timer
 * (leaf_0082f780.cpp, leaf_0082f8f0.cpp), of what an entity of the game is
 * (leaf_00818b00.cpp, leaf_00818ce0.cpp) and of an indicator
 * (leaf_00818ea0.cpp, leaf_00819090.cpp) */
Object016b9108 *FUN_001bba90(void *, const Name &name);
void FUN_001bbbf0(Object00cb65f0 *object);
Object016b9108 *FUN_007b0720(void *, const Name &name);
void FUN_007b0980(Object00cb65f0 *object);
Object016b9108 *FUN_00217680(void *, const Name &name);
void FUN_00217890(Object00cb65f0 *object);
Object016b9108 *FUN_0082f780(void *, const Name &name);
void FUN_0082f8f0(Object00cb65f0 *object);
Object016b9108 *FUN_00818b00(void *, const Name &name);
void FUN_00818ce0(Object00cb65f0 *object);
Object016b9108 *FUN_00818ea0(void *, const Name &name);
void FUN_00819090(Object00cb65f0 *object);

Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, Array05943280<Record002033c0> *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

void FUN_00a1d2d0();                              /* not written: types registered */
void FUN_00a2b8c0();                              /* leaf_00a2b8c0.cpp: types registered */
void FUN_001bbc00(Object016b9108 *object);        /* leaf_001bbc00.cpp */
Name FUN_002034c0(const Name &name, int unknown); /* leaf_002034c0.cpp */

/* derived name: what knows the name an object's name is looked up under
 * (leaf_00c781c0.cpp calls it): null until the start sets it, 0x1bd073 */
Name (*D_593a588)(const Name &name, int unknown);

/* derived names: the angle, in degrees, of a tangent and of a tangent's
 * square, by 256ths, each read at the middle of its step (FUN_01382740 reads
 * both by a quotient, 0x13827a3), and the square roots of 0 to 1 by 1024ths
 * (FUN_010913b0 reads it by an index held to 0 .. 1024, 0x109365f) */
float D_16dd440[257];
float D_16dd850[257];
float D_16ddc60[1025];

/* derived name: the sine and the cosine of a circle's 64 steps, first and
 * last the same place. Inferred: the base asks for both at every step
 * (0x1bd9fc, 0x1bda10) and holds no store of them, so nothing reads them in
 * the whole program; the steps' counter is 64 bits wide (0x1bda15), so the
 * values were still stored by an index behind the file's own first pass over
 * its variables: a pair set by its assignment, not a plain float */
static Float2 circle[64];

/* the registered type of DebugGeometry (leaf_00204080.cpp) */
extern Type00503fb0 *D_57c9b08; /* derived name */

/* the registered types of EditorExtraInfo (leaf_001bba90.cpp), of
 * RemapButtonSet (leaf_007b0720.cpp), of PropertySwitchExt
 * (leaf_00217680.cpp), of TimerExt (leaf_0082f780.cpp), of GameObjectExt
 * (leaf_00818b00.cpp) and of IndicatorGOExt (leaf_00818ea0.cpp) */
extern Type00503fb0 *D_57c9388; /* derived name */
extern Type00503fb0 *D_5818fb8; /* derived name */
extern Type00503fb0 *D_57ca270; /* derived name */
extern Type00503fb0 *D_581c720; /* derived name */
extern Type00503fb0 *D_581b510; /* derived name */
extern Type00503fb0 *D_581b518; /* derived name */

/* derived names: the object PropertySwitchExt's registration hands the
 * registry (lea at 0x1bf8c4): its vptr 0x16c7128 alone. No other reference in
 * the text; its class is not modelled, so it is declared and its address
 * passed */
class Object016c7128;
extern Object016c7128 D_179f2b0;

/* derived names: the object GameObjectExt's registration hands on in the same
 * place (lea at 0x1c1657): its vptr 0x16ae7a8 alone, the slots of the class
 * above but the first (0x818cf0) and the second and third, which are empty.
 * No other reference in the text; declared as the one above */
class Object016ae7a8;
extern Object016ae7a8 D_17ac660;

/* derived names: the names of the ray filters (func_00ce2e60.cpp) and those
 * of the buttons' presets (func_007b1580.cpp) */
extern Object016c7020 D_59460d0;
extern Object016cac70 D_5818f50;

/* derived name: the queue of messages (func_00a2f210.cpp) */
extern AtomicRef0045c470<Object016bdb18> D_5827650;

extern Name D_59396fc; /* func_00c64800.cpp */

/* derived names: what the start is handed (0x1bd02b): the holder of objects
 * that live as long as the game. Only the reference set here is traced (lea
 * at 0x1c0475) */
struct Holder001bd010 { /* derived name */
    u8 pad0[0x10];
    AtomicRef0045c470<Object016cbe98> buttonSets; /* +0x10: "TricoButtonSets" */
};

/* derived names: guarded statics (0x57c9c48 (guard 0x57c9c40), 0x57c9c58 (guard 0x57c9c50)), each registered with Name's destructor 0x1331800 */
inline const Name &debugGeometryName() /* derived name */
{
    static Name D_57c9c48("DebugGeometry", false);
    return D_57c9c48;
}

inline const Name &debugMeshName() /* derived name */
{
    static Name D_57c9c58("DebugMesh", false);
    return D_57c9c58;
}

/* derived names: the named bits of "flags": a guarded static table
 * (0x57c9b20, guard 0x57c9b18; vtable 0x16c7020, the destructor 0x1331ee0
 * registered with __cxa_atexit) */
inline Object016c7020 &flagsNames057c9b20() /* derived name */
{
    static Object016c7020 D_57c9b20;
    return D_57c9b20;
}

/* derived names: the registration of the class "DebugGeometry" under
 * "DebugMesh" (0x540 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0): its one
 * field, "flags" at +0x100 (kind 0x1, on the table flagsNames), then the
 * registry's entry (0x1bd83d). One function for each registration: D117 */
inline void registerDebugGeometry() /* derived name */
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_57c9b08) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        Object016c7020 &flagsTable = flagsNames057c9b20();
        if (flagsTable.size() == 0) {
            flagsTable.set(Name("Refresh"), 0, 0, 0);
            flagsTable.set(Name("ZTest"), 1, 0, 0);
        }
        field.setNamed(0x1, 0x0, &flagsTable, Name("flags", false), 0x100);
        fields.push(field);
        fields.lock.unlock();
        D_57c9b08 = FUN_00cbb0e0(D_5945a38, debugGeometryName(), debugMeshName().index, 0x540,
                                 &fields, 0x100, FUN_00204080, FUN_00204250, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: guarded statics (0x57c98d8 (guard 0x57c98d0), 0x5818fc8 (guard 0x5818fc0)), each registered with Name's destructor 0x1331800 */
inline const Name &editorExtraInfoName() /* derived name */
{
    static Name D_57c98d8("EditorExtraInfo", false);
    return D_57c98d8;
}

inline const Name &remapButtonSetName() /* derived name */
{
    static Name D_5818fc8("RemapButtonSet", false);
    return D_5818fc8;
}

/* derived names: the named bits of "flags" of EditorExtraInfo: a guarded
 * static table (0x57c97b0, guard 0x57c97a8), as flagsNames057c9b20() */
inline Object016c7020 &flagsNames057c97b0() /* derived name */
{
    static Object016c7020 D_57c97b0;
    return D_57c97b0;
}

/* derived names: the registration of the class "EditorExtraInfo" under
 * "Object" (0x30 bytes), as registerDebugGeometry(): "pickerRayFilterTarget"
 * at +0x24 on the table of the ray filters, "flags" at +0x28 on its own
 * table, then the registry's entry (0x1be937) */
inline void registerEditorExtraInfo() /* derived name */
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_57c9388) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.setNamed(0x1, 0x0, &D_59460d0, Name("pickerRayFilterTarget", false), 0x24);
        fields.push(field);
        Object016c7020 &flagsTable = flagsNames057c97b0();
        if (flagsTable.size() == 0) {
            flagsTable.set(Name("ShowWaterSampler"), 0, 0, 0);
            flagsTable.set(Name("ShowRegionStatus"), 1, 0, 0);
            flagsTable.set(Name("ShowForceFieldLog"), 2, 0, 0);
            flagsTable.set(Name("ShowWaterPlaceLine"), 3, 0, 0);
            flagsTable.set(Name("DisableSpearCountLimit"), 16, 0, 0);
            flagsTable.set(Name("DisableSpearAutoExit"), 17, 0, 0);
        }
        field.setNamed(0x1, 0x0, &flagsTable, Name("flags", false), 0x28);
        fields.push(field);
        fields.lock.unlock();
        D_57c9388 = FUN_00cbb0e0(D_5945a38, editorExtraInfoName(), D_5949950[0].index, 0x30,
                                 &fields, 0x100, FUN_001bba90, FUN_001bbbf0, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "RemapButtonSet" under
 * "Object" (0x190 bytes), as registerDebugGeometry(): its one field,
 * "CurrentPresetIndex" at +0x24 (kind 0x0, flags 0x2) on the table of the
 * presets, then the registry's entry (0x1bed6a) */
inline void registerRemapButtonSet() /* derived name */
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5818fb8) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.setNamed(0x0, 0x2, &D_5818f50, Name("CurrentPresetIndex", false), 0x24);
        fields.push(field);
        fields.lock.unlock();
        D_5818fb8 = FUN_00cbb0e0(D_5945a38, remapButtonSetName(), D_5949950[0].index, 0x190,
                                 &fields, 0x100, FUN_007b0720, FUN_007b0980, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: guarded name statics (0x57ca3a8 (guard 0x57ca3a0), 0x57ca3b8 (guard 0x57ca3b0) and the empty name
 * 0x57c9dc8 (guard 0x57c9dc0)); the last two are shared with other registrations (leaf_00218e80.cpp) */
inline const Name &propertySwitchExtName() /* derived name */
{
    static Name D_57ca3a8("PropertySwitchExt", false);
    return D_57ca3a8;
}

inline const Name &entityExtName() /* derived name */
{
    static Name D_57ca3b8("EntityExt", false);
    return D_57ca3b8;
}

inline const Name &noTypeName() /* derived name */
{
    static Name D_57c9dc8;
    return D_57c9dc8;
}

/* derived names: the named bits of "flags" of PropertySwitchExt: a guarded
 * static table (0x57ca280, guard 0x57ca278), as flagsNames057c9b20() */
inline Object016c7020 &flagsNames057ca280() /* derived name */
{
    static Object016c7020 D_57ca280;
    return D_57ca280;
}

/* derived names: the registration of the class "PropertySwitchExt" under
 * "EntityExt" (0x88 bytes), as registerDebugGeometry(): "flags" at +0x34 on
 * its own table, "tags" at +0x38, "objects" at +0x58 (of the type "Object")
 * and "activeTag" at +0x50, then the registry's entry (0x1bf90b) */
inline void registerPropertySwitchExt() /* derived name */
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_57ca270) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        Object016c7020 &flagsTable = flagsNames057ca280();
        if (flagsTable.size() == 0) {
            flagsTable.set(Name("Disable"), 0, 0, 0);
            flagsTable.set(Name("ByConnect"), 1, 0, 0);
            flagsTable.set(Name("Active"), 2, 2, 0);
        }
        field.setNamed(0x1, 0x0, &flagsTable, Name("flags", false), 0x34);
        fields.push(field);
        field.set(0xa, 0x10000, Name("tags", false), noTypeName(), 0x38);
        fields.push(field);
        field.set(0xc, 0x10000, Name("objects", false), D_5949950[0], 0x58);
        fields.push(field);
        field.set(0xa, 0x3, Name("activeTag", false), noTypeName(), 0x50);
        fields.push(field);
        fields.lock.unlock();
        D_57ca270 = FUN_00cbb0e0(D_5945a38, propertySwitchExtName(), entityExtName().index, 0x88,
                                 &fields, 0x100, FUN_00217680, FUN_00217890, &D_179f2b0, 0);
    }
    D_16dc090 = saved;
}

/* derived name: a guarded name static (0x581b0a8, guard 0x581b0a0), shared
 * with the registration of BrainControlExt (leaf_00830fb0.cpp) */
inline const Name &timerExtName() /* derived name */
{
    static Name D_581b0a8("TimerExt", false);
    return D_581b0a8;
}

/* derived names: the named values of "type" of TimerExt: a guarded static
 * table (0x581c730, guard 0x581c728; vtable 0x16c73f0, its destructor
 * registered with __cxa_atexit) (the mode at +0x34 of
 * Object0082f900) */
inline Object016c73f0 &typeNames0581c730() /* derived name */
{
    static Object016c73f0 D_581c730;
    return D_581c730;
}

/* derived names: the registration of the class "TimerExt" under "EntityExt"
 * (0x48 bytes), as registerDebugGeometry(): "type" at +0x34 on its own table,
 * "counter" at +0x38 and "args" at +0x40 (of the type "Object"), then the
 * registry's entry (0x1c02fd) */
inline void registerTimerExt() /* derived name */
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_581c720) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        Object016c73f0 &typeTable = typeNames0581c730();
        if (typeTable.size() == 0) {
            typeTable.add(Name("None"), 0);
            typeTable.add(Name("Disconnect"), 1);
            typeTable.add(Name("CopyRO2W"), 2);
        }
        field.setNamed(0x0, 0x0, &typeTable, Name("type", false), 0x34);
        fields.push(field);
        field.set(0x4, 0x0, Name("counter", false), noTypeName(), 0x38);
        fields.push(field);
        field.set(0xc, 0x0, Name("args", false), D_5949950[0], 0x40);
        fields.push(field);
        fields.lock.unlock();
        D_581c720 = FUN_00cbb0e0(D_5945a38, timerExtName(), entityExtName().index, 0x48, &fields,
                                 0x100, FUN_0082f780, FUN_0082f8f0, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived name: a guarded name static (0x57ca878, guard 0x57ca870), shared
 * with other registrations (leaf_00228ef0.cpp) */
inline const Name &gameObjectExtName() /* derived name */
{
    static Name D_57ca878("GameObjectExt", false);
    return D_57ca878;
}

/* derived names: the named bits of "Flags" of GameObjectExt: a guarded
 * static table (0x581b528, guard 0x581b520), as flagsNames057c9b20() */
inline Object016c7020 &flagsNames0581b528() /* derived name */
{
    static Object016c7020 D_581b528;
    return D_581b528;
}

/* derived names: the named bits of "Flags_Temp" of GameObjectExt: a guarded
 * static table (0x581b650, guard 0x581b648), as flagsNames057c9b20() */
inline Object016c7020 &flagsNames0581b650() /* derived name */
{
    static Object016c7020 D_581b650;
    return D_581b650;
}

/* derived names: the registration of the class "GameObjectExt" under
 * "EntityExt" (0xa0 bytes), as registerDebugGeometry(): "Flags" at +0x5c and
 * "Flags_Temp" at +0x60 on their own tables, "Type" at +0x54, "SubType" at
 * +0x58, "Attributes" at +0x68 and "References" at +0x80 (arrays of the type
 * "Object"), "AliveTime" at +0x98 and "AliveTimeCount" at +0x50, then the
 * registry's entry (0x1c169e) */
inline void registerGameObjectExt() /* derived name */
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_581b510) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        Object016c7020 &flagsTable = flagsNames0581b528();
        if (flagsTable.size() == 0) {
            flagsTable.set(Name("Disable"), 0, 0, 0);
            flagsTable.set(Name("EG_AlwaysActivate"), 1, 0, 0);
        }
        field.setNamed(0x1, 0x0, &flagsTable, Name("Flags", false), 0x5c);
        fields.push(field);
        Object016c7020 &temporaryTable = flagsNames0581b650();
        if (temporaryTable.size() == 0) {
            temporaryTable.set(Name("EG_Initialize"), 0, 0, 0);
            temporaryTable.set(Name("EG_Disable"), 1, 0, 0);
        }
        field.setNamed(0x1, 0x12, &temporaryTable, Name("Flags_Temp", false), 0x60);
        fields.push(field);
        field.set(0xa, 0x0, Name("Type", false), noTypeName(), 0x54);
        fields.push(field);
        field.set(0xa, 0x0, Name("SubType", false), noTypeName(), 0x58);
        fields.push(field);
        field.set(0xc, 0x10000, Name("Attributes", false), D_5949950[0], 0x68);
        fields.push(field);
        field.set(0xc, 0x10014, Name("References", false), D_5949950[0], 0x80);
        fields.push(field);
        field.set(0x4, 0x0, Name("AliveTime", false), noTypeName(), 0x98);
        fields.push(field);
        field.set(0x4, 0x3, Name("AliveTimeCount", false), noTypeName(), 0x50);
        fields.push(field);
        fields.lock.unlock();
        D_581b510 = FUN_00cbb0e0(D_5945a38, gameObjectExtName(), entityExtName().index, 0xa0,
                                 &fields, 0x800, FUN_00818b00, FUN_00818ce0, &D_17ac660, 0);
    }
    D_16dc090 = saved;
}

/* derived name: a guarded name static (0x581b778, guard 0x581b770), shared
 * with another registration (leaf_008c25c0.cpp) */
inline const Name &indicatorGOExtName() /* derived name */
{
    static Name D_581b778("IndicatorGOExt", false);
    return D_581b778;
}

/* derived names: the registration of the class "IndicatorGOExt" under
 * "GameObjectExt" (0xb0 bytes), as registerGameObjectExt(): "ExtraAttributes"
 * at +0x9c and "ExtraReferences" at +0xa0, then the registry's entry
 * (0x1c1d87) */
inline void registerIndicatorGOExt() /* derived name */
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_581b518) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0xa, 0x0, Name("ExtraAttributes", false), noTypeName(), 0x9c);
        fields.push(field);
        field.set(0xa, 0x0, Name("ExtraReferences", false), noTypeName(), 0xa0);
        fields.push(field);
        fields.lock.unlock();
        D_581b518 = FUN_00cbb0e0(D_5945a38, indicatorGOExtName(), gameObjectExtName().index, 0xb0,
                                 &fields, 0x100, FUN_00818ea0, FUN_00819090, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived name: the game's start, once, before its loop: the resource
 * manager's two words and the look-up of names set (0x1bd05e, 0x1bd06c,
 * 0x1bd073), the tables of angles and roots worked out (0x1bd080 to
 * 0x1bd2df), then every class the game registers and every script function
 * (377 names of fields made in line, 126 calls of FUN_00c87e30, the last at
 * 0x1db843); it answers 1 (0x1db889). Its one argument goes to the manager
 * too, and holds what the start makes.
 * Nothing calls it directly */
// NONMATCHING: a draft from the head: 0x1bd010 to 0x1c1f20, 20,135 bytes of 125,078; 4,037 of the base's 4,176
// instructions there aligned (registers masked, round 2366E). Left there: the frame's size, the argument kept in it
// (0x1bd02b, read again at 0x1be1ce), what is spilled (the saved heap, 0x1bef2e), addresses the linker makes, and the
// old name of a field read twice where a registration has three fields (0x1bfe3b, 0x1bfe55; DECISIONS-2.md, D116's
// open class: 77 of 77 such registrations of the base).
// Next: 0x1c1f20, the registration of "WatchGameObjectExt" (0x1c2172)
int FUN_001bd010(Holder001bd010 *holder) /* derived name */
{
    /* read once for both words (0x1bd05a). They are untyped in its class:
     * the first is the function that takes a scene's root */
    Member05938c40_38 *resources = D_5938c40->unknown38;
    resources->unknown118[0] = reinterpret_cast<void *>(FUN_001bbc00);
    resources->unknown118[1] = holder;
    D_593a588 = FUN_002034c0;

    for (int i = 0; i < 257; ++i) {
        const float tangent = (i + 0.5f) / 256.0f;
        D_16dd440[i] = atanf(tangent) * 57.295776f;
        D_16dd850[i] = atanf(sqrtf(tangent)) * 57.295776f;
    }
    for (int i = 0; i < 1024; ++i)
        D_16ddc60[i] = sqrtf(i / 1024.0f);
    D_16ddc60[1024] = 1.0f;

    registerDebugGeometry();
    FUN_00c87e30(D_5938c40->functions, "DbgGeom_Command", FUN_00204e00, "");
    for (int i = 0; i < 64; ++i) {
        const float angle = i * (6.2831855f / 63.0f);
        circle[i] = Float2(sin(angle), cos(angle));
    }

    /* the debug geometries: the count of those made starts at 4498
     * (0x1bda23), then the list of them and the node they stand under */
    D_57c9b10 = 4498;
    D_57c9c60 = new DebugGeometries057c9c60;
    D_57c9c80.set(D_5945a38->object(Name("_debug_geometry_world"), D_5939080));
    FUN_00c55dd0(static_cast<Object016b85e0 *>(D_57c9c80.get()), D_5938c40->world.get(), 0);

    /* the queue of messages, with room for 128, linked under one name
     * (0x1bdbb5, 0x1bdca1) */
    D_5827650.set(FUN_00c63220(128));
    FUN_00c633b0(D_5938c40->links, D_59396fc, Name(), D_5827650);

    initMeshSectionHeaps();

    FUN_00a1d2d0();
    registerEditorExtraInfo();
    registerRemapButtonSet();
    registerPropertySwitchExt();
    registerTimerExt();

    /* the sets of the buttons, made of the type registered above, the type
     * read once the name is made (0x1c04a2) */
    holder->buttonSets.set(
        static_cast<Object016cbe98 *>(D_5945a38->newObject(Name("TricoButtonSets"), D_5818fb8)));
    FUN_00a2b8c0();
    registerGameObjectExt();
    registerIndicatorGOExt();
    return 1;
}
