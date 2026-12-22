/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_names05949950.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016c7020.h"
#include "tlg_game_object016c73f0.h"
#include "tlg_game_object016cb078.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_record002033c0.h"

/* derived names: the creator and the deleter the registration hands the
 * registry when its caller gives none (leaf_007f4f70.cpp, leaf_007f50c0.cpp),
 * and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_007f4f70(void *, const Name &name);
void FUN_007f50c0(Object00cb65f0 *object);
Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, Array05943280<Record002033c0> *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* the registered type of DemoRoot */
extern Type00503fb0 *D_58199f8; /* derived name */

/* derived names: the object the registration hands the registry as its ninth argument (lea at
 * 0x7f8d17): D_17ac630, its vptr 0x16ae188 (read at 0x17ac630), an 8-byte object: the next word,
 * 0x17ac638, is another such object's (lea at 0x80f10b); no other reference in the text; its class
 * is not modelled here, so it is declared and its address passed */
class Object016ae178;
extern Object016ae178 D_17ac630;

/* derived names: guarded name statics (0x57c9dc8 (guard 0x57c9dc0), 0x5819a28 (guard 0x5819a20), 0x5819520 (guard 0x5819518), 0x5819d38 (guard 0x5819d30), 0x5819fd0 (guard 0x5819fc8), 0x581a230 (guard 0x581a228), 0x57ca868 (guard 0x57ca860)), each registered with Name's destructor 0x1331800 */
inline const Name &noTypeName() /* derived name */
{
    static Name D_57c9dc8;
    return D_57c9dc8;
}

inline const Name &demoUseObjName() /* derived name */
{
    static Name D_5819a28("DemoUseObj", false);
    return D_5819a28;
}

inline const Name &demoUseCharaName() /* derived name */
{
    static Name D_5819520("DemoUseChara", false);
    return D_5819520;
}

inline const Name &demoStateName() /* derived name */
{
    static Name D_5819d38("DemoState", false);
    return D_5819d38;
}

inline const Name &demoCharaAnimName() /* derived name */
{
    static Name D_5819fd0("DemoCharaAnim", false);
    return D_5819fd0;
}

inline const Name &demoRootName() /* derived name */
{
    static Name D_581a230("DemoRoot", false);
    return D_581a230;
}

inline const Name &entityName() /* derived name */
{
    static Name D_57ca868("Entity", false);
    return D_57ca868;
}

/* derived names: the named values of "command", "funcs", "version", "status", "error", "cutIn", "slowInSlowOut": guarded static tables (0x5819bc0, guard 0x5819bb8, vtable 0x16cb078; 0x5819c10, guard 0x5819c08, vtable 0x16c7020; 0x5819ea8, guard 0x5819ea0, vtable 0x16c7020; 0x5819fe0, guard 0x5819fd8, vtable 0x16c7020; 0x581a108, guard 0x581a100, vtable 0x16c7020; 0x5819d48, guard 0x5819d40, vtable 0x16c7020; 0x5819e70, guard 0x5819e68, vtable 0x16c73f0; each registered
 * with its destructor through __cxa_atexit) */
inline Object016cb078 &commandNames05819bc0() /* derived name */
{
    static Object016cb078 D_5819bc0;
    return D_5819bc0;
}

inline Object016c7020 &funcsNames05819c10() /* derived name */
{
    static Object016c7020 D_5819c10;
    return D_5819c10;
}

inline Object016c7020 &versionNames05819ea8() /* derived name */
{
    static Object016c7020 D_5819ea8;
    return D_5819ea8;
}

inline Object016c7020 &statusNames05819fe0() /* derived name */
{
    static Object016c7020 D_5819fe0;
    return D_5819fe0;
}

inline Object016c7020 &errorNames0581a108() /* derived name */
{
    static Object016c7020 D_581a108;
    return D_581a108;
}

inline Object016c7020 &cutInNames05819d48() /* derived name */
{
    static Object016c7020 D_5819d48;
    return D_5819d48;
}

inline Object016c73f0 &slowInSlowOutNames05819e70() /* derived name */
{
    static Object016c73f0 D_5819e70;
    return D_5819e70;
}

/* derived names: the registration of the class "DemoRoot" under "Entity" (0x440 bytes), once, on the heap
 * of the table's third owner (the thread's heap switched and put back in line, as FUN_00d457d0):
 * its fields, each set on one record and appended to a locked local array under the array's lock:
 * "curStateName" at +0x268 (kind 0xa, flags 0x2); "dbgRequestedStateName" at +0x270 (kind 0xa,
 * flags 0x2); "command" at +0x274 (kind 0x0, flags 0x2, on the table commandNames); "funcs" at
 * +0x27c (kind 0x1, on the table funcsNames); "useObjList" at +0x280 (kind 0xc, flags 0x10010);
 * "useCharaList" at +0x298 (kind 0xc, flags 0x10010); "states" at +0x2b0 (kind 0xc, flags 0x10000);
 * "readyPos" at +0x2d0 (kind 0x7); "finishPos" at +0x2e0 (kind 0x7); "finishRot" at +0x2f0 (kind
 * 0x7, flags 0x20); "preLoadObjs" at +0x300 (kind 0xa, flags 0x10000); "areas" at +0x318 (kind
 * 0xa); "version" at +0x31c (kind 0x1, on the table versionNames); "assets" at +0x248 (kind 0xc,
 * flags 0x10012); "playObjList" at +0x330 (kind 0xc, flags 0x10003); "playCharaList" at +0x348
 * (kind 0xc, flags 0x10003); "playLightList" at +0x360 (kind 0xa, flags 0x10003); "playGraphList"
 * at +0x378 (kind 0xa, flags 0x10003); "playTimer" at +0x3c0 (kind 0x4, flags 0x2); "volID" at
 * +0x418 (kind 0xa, flags 0x3); "status" at +0x3c4 (kind 0x1, flags 0x3, on the table statusNames);
 * "error" at +0x3d0 (kind 0x1, flags 0x3, on the table errorNames); "invalidCharaList" at +0x3d8
 * (kind 0xa, flags 0x10003); "invalidObjList" at +0x3f0 (kind 0xa, flags 0x10003); "isUpdateList"
 * at +0x408 (kind 0x0, flags 0x2); "needSave" at +0x40c (kind 0x0, flags 0x2); "loaded" at +0x414
 * (kind 0x0, flags 0x2); then the registry's entry (0x7f8d5e) */
void FUN_007f50d0()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_58199f8) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0xa, 0x2, Name("curStateName", false), noTypeName(), 0x268);
        fields.push(field);
        field.set(0xa, 0x2, Name("dbgRequestedStateName", false), noTypeName(), 0x270);
        fields.push(field);
        Object016cb078 &commandTable = commandNames05819bc0();
        if (commandTable.size() == 0) {
            commandTable.add(Name("None"), 0);
            commandTable.add(Name("Play"), 1);
            commandTable.add(Name("Skip"), 2);
            commandTable.add(Name("Reset"), 3);
            commandTable.add(Name("Replay"), 4);
            commandTable.add(Name("Init"), 5);
        }
        field.setNamed(0x0, 0x2, &commandTable, Name("command", false), 0x274);
        fields.push(field);
        Object016c7020 &funcsTable = funcsNames05819c10();
        if (funcsTable.size() == 0) {
            funcsTable.set(Name("InvalidateGraph"), 0, 0, 0);
            funcsTable.set(Name("ResetUseInfo"), 1, 0, 0);
        }
        field.setNamed(0x1, 0x0, &funcsTable, Name("funcs", false), 0x27c);
        fields.push(field);
        field.set(0xc, 0x10010, Name("useObjList", false), demoUseObjName(), 0x280);
        fields.push(field);
        field.set(0xc, 0x10010, Name("useCharaList", false), demoUseCharaName(), 0x298);
        fields.push(field);
        field.set(0xc, 0x10000, Name("states", false), demoStateName(), 0x2b0);
        fields.push(field);
        Object016c7020 &cutInTable = cutInNames05819d48();
        if (cutInTable.size() == 0) {
            cutInTable.set(Name("CutIn"), 0, 0, 0);
            cutInTable.set(Name("CutOut"), 1, 0, 0);
            cutInTable.set(Name("RodLocal"), 2, 0, 0);
            cutInTable.set(Name("Loop"), 3, 0, 0);
            cutInTable.set(Name("JointNext"), 4, 0, 0);
        }
        Object016c73f0 &slowInSlowOutTable = slowInSlowOutNames05819e70();
        if (slowInSlowOutTable.size() == 0) {
            slowInSlowOutTable.add(Name("SlowIn-SlowOut"), 0);
            slowInSlowOutTable.add(Name("FastIn-SlowOut"), 1);
            slowInSlowOutTable.add(Name("SlowIn-FastOut"), 2);
        }
        field.set(0x7, 0x0, Name("readyPos", false), noTypeName(), 0x2d0);
        fields.push(field);
        field.set(0x7, 0x0, Name("finishPos", false), noTypeName(), 0x2e0);
        fields.push(field);
        field.set(0x7, 0x20, Name("finishRot", false), noTypeName(), 0x2f0);
        fields.push(field);
        field.set(0xa, 0x10000, Name("preLoadObjs", false), noTypeName(), 0x300);
        fields.push(field);
        field.set(0xa, 0x0, Name("areas", false), noTypeName(), 0x318);
        fields.push(field);
        Object016c7020 &versionTable = versionNames05819ea8();
        if (versionTable.size() == 0) {
            versionTable.set(Name("RefUseObj"), 0, 0, 0);
            versionTable.set(Name("RefUseChara"), 1, 0, 0);
            versionTable.set(Name("RemoveRootCamInfo"), 2, 0, 0);
        }
        field.setNamed(0x1, 0x0, &versionTable, Name("version", false), 0x31c);
        fields.push(field);
        field.set(0xc, 0x10012, Name("assets", false), D_5949950[0], 0x248);
        fields.push(field);
        field.set(0xc, 0x10003, Name("playObjList", false), demoUseObjName(), 0x330);
        fields.push(field);
        field.set(0xc, 0x10003, Name("playCharaList", false), demoCharaAnimName(), 0x348);
        fields.push(field);
        field.set(0xa, 0x10003, Name("playLightList", false), noTypeName(), 0x360);
        fields.push(field);
        field.set(0xa, 0x10003, Name("playGraphList", false), noTypeName(), 0x378);
        fields.push(field);
        field.set(0x4, 0x2, Name("playTimer", false), noTypeName(), 0x3c0);
        fields.push(field);
        field.set(0xa, 0x3, Name("volID", false), noTypeName(), 0x418);
        fields.push(field);
        Object016c7020 &statusTable = statusNames05819fe0();
        if (statusTable.size() == 0) {
            statusTable.set(Name("PlayingChara"), 0, 0, 0);
            statusTable.set(Name("PlayingObj"), 1, 0, 0);
            statusTable.set(Name("PlayingCamera"), 2, 0, 0);
            statusTable.set(Name("PlayingLight"), 3, 0, 0);
            statusTable.set(Name("ChangeState"), 4, 0, 0);
        }
        field.setNamed(0x1, 0x3, &statusTable, Name("status", false), 0x3c4);
        fields.push(field);
        Object016c7020 &errorTable = errorNames0581a108();
        if (errorTable.size() == 0) {
            errorTable.set(Name("CharaNameEmpty"), 0, 0, 0);
            errorTable.set(Name("CharaNotExist"), 1, 0, 0);
            errorTable.set(Name("ObjNameEmpty"), 2, 0, 0);
            errorTable.set(Name("ObjNotExist"), 3, 0, 0);
        }
        field.setNamed(0x1, 0x3, &errorTable, Name("error", false), 0x3d0);
        fields.push(field);
        field.set(0xa, 0x10003, Name("invalidCharaList", false), noTypeName(), 0x3d8);
        fields.push(field);
        field.set(0xa, 0x10003, Name("invalidObjList", false), noTypeName(), 0x3f0);
        fields.push(field);
        field.set(0x0, 0x2, Name("isUpdateList", false), noTypeName(), 0x408);
        fields.push(field);
        field.set(0x0, 0x2, Name("needSave", false), noTypeName(), 0x40c);
        fields.push(field);
        field.set(0x0, 0x2, Name("loaded", false), noTypeName(), 0x414);
        fields.push(field);
        fields.lock.unlock();
        D_58199f8 = FUN_00cbb0e0(D_5945a38, demoRootName(), entityName().index, 0x440, &fields,
                                 0x100, FUN_007f4f70, FUN_007f50c0, &D_17ac630, 0);
    }
    D_16dc090 = saved;
}
