/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016c7020.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_record002033c0.h"

/* derived names: the creator and the deleter the registration hands the
 * registry when its caller gives none (leaf_004bcf90.cpp, leaf_004bd0e0.cpp),
 * and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_004bcf90(void *, const Name &name);
void FUN_004bd0e0(Object00cb65f0 *object);
Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, Array05943280<Record002033c0> *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* the registered type of BatAi2Ext */
extern Type00503fb0 *D_57d8890;

/* derived names: guarded name statics (0x57c9dc8 (guard 0x57c9dc0), 0x57d8af0 (guard 0x57d8ae8), 0x57d8b00 (guard 0x57d8af8)), each registered with
 * Name's destructor 0x1331800 */
inline const Name &noTypeName() /* derived name */
{
    static Name D_57c9dc8;
    return D_57c9dc8;
}

inline const Name &batAi2ExtName() /* derived name */
{
    static Name D_57d8af0("BatAi2Ext", false);
    return D_57d8af0;
}

inline const Name &smallAnimalAi2ExtName() /* derived name */
{
    static Name D_57d8b00("SmallAnimalAi2Ext", false);
    return D_57d8b00;
}

/* derived names: the named values of "param_waitFlag", "debugFlags": guarded static tables (0x57d88a0, guard 0x57d8898, vtable 0x16c7020; 0x57d89c8, guard 0x57d89c0, vtable 0x16c7020; each registered
 * with its destructor through __cxa_atexit) */
inline Object016c7020 &param_waitFlagNames057d88a0() /* derived name */
{
    static Object016c7020 D_57d88a0;
    return D_57d88a0;
}

inline Object016c7020 &debugFlagsNames057d89c8() /* derived name */
{
    static Object016c7020 D_57d89c8;
    return D_57d89c8;
}

/* derived names: the registration of the class "BatAi2Ext" under "SmallAnimalAi2Ext" (0x460 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0): its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "playingAnimState" at +0x118 (kind 0xa, flags 0x0); "addRequestCommand" at +0x134 (kind 0xa, flags 0x0); "gasagasaMovePathName" at +0x220 (kind 0xa, flags 0x0); "directLeadWorkPathName" at +0x224 (kind 0xa, flags 0x1); "directLeadWorkEdgeIndex" at +0x228 (kind 0x0, flags 0x1); "baseMotionRatio" at +0x424 (kind 0x4, flags 0x1); "flyMotionRatio" at +0x428 (kind 0x4, flags 0x0); "turnSpeedRatio" at +0x42c (kind 0x4, flags 0x0); "flyModeWork.testRotDeg" at +0x2dc (kind 0x4, flags 0x0); "nearNaviPointEntities" at +0x1c0 (kind 0xa, flags 0x10001); "forwardFlySpeed" at +0x430 (kind 0x4, flags 0x0); "velocityScale" at +0x434 (kind 0x4, flags 0x0); "param_WalkTimeRndMin" at +0x43c (kind 0x4, flags 0x0); "param_WalkTimeRndMax" at +0x440 (kind 0x4, flags 0x0); "param_FlyRestTimeRndMin" at +0x444 (kind 0x4, flags 0x0); "param_FlyRestTimeRndMax" at +0x448 (kind 0x4, flags 0x0); "param_nearEscapeFlyRange" at +0x44c (kind 0x4, flags 0x0); "param_nearEscapeWalkRange" at +0x450 (kind 0x4, flags 0x0); "param_waitFlag" at +0x438 (kind 0x1, flags 0x0, on the table param_waitFlagNames); "debugFlags" at +0x420 (kind 0x1, flags 0x2, on the table debugFlagsNames); then the registry's entry (0x4bf57b) */
void FUN_004bd0f0(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags)
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_57d8890) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0xa, 0x0, Name("playingAnimState", false), noTypeName(), 0x118);
        fields.push(field);
        field.set(0xa, 0x0, Name("addRequestCommand", false), noTypeName(), 0x134);
        fields.push(field);
        field.set(0xa, 0x0, Name("gasagasaMovePathName", false), noTypeName(), 0x220);
        fields.push(field);
        field.set(0xa, 0x1, Name("directLeadWorkPathName", false), noTypeName(), 0x224);
        fields.push(field);
        field.set(0x0, 0x1, Name("directLeadWorkEdgeIndex", false), noTypeName(), 0x228);
        fields.push(field);
        field.set(0x4, 0x1, Name("baseMotionRatio", false), noTypeName(), 0x424);
        fields.push(field);
        field.set(0x4, 0x0, Name("flyMotionRatio", false), noTypeName(), 0x428);
        fields.push(field);
        field.set(0x4, 0x0, Name("turnSpeedRatio", false), noTypeName(), 0x42c);
        fields.push(field);
        field.set(0x4, 0x0, Name("flyModeWork.testRotDeg", false), noTypeName(), 0x2dc);
        fields.push(field);
        field.set(0xa, 0x10001, Name("nearNaviPointEntities", false), noTypeName(), 0x1c0);
        fields.push(field);
        field.set(0x4, 0x0, Name("forwardFlySpeed", false), noTypeName(), 0x430);
        fields.push(field);
        field.set(0x4, 0x0, Name("velocityScale", false), noTypeName(), 0x434);
        fields.push(field);
        field.set(0x4, 0x0, Name("param_WalkTimeRndMin", false), noTypeName(), 0x43c);
        fields.push(field);
        field.set(0x4, 0x0, Name("param_WalkTimeRndMax", false), noTypeName(), 0x440);
        fields.push(field);
        field.set(0x4, 0x0, Name("param_FlyRestTimeRndMin", false), noTypeName(), 0x444);
        fields.push(field);
        field.set(0x4, 0x0, Name("param_FlyRestTimeRndMax", false), noTypeName(), 0x448);
        fields.push(field);
        field.set(0x4, 0x0, Name("param_nearEscapeFlyRange", false), noTypeName(), 0x44c);
        fields.push(field);
        field.set(0x4, 0x0, Name("param_nearEscapeWalkRange", false), noTypeName(), 0x450);
        fields.push(field);
        Object016c7020 &param_waitFlagTable = param_waitFlagNames057d88a0();
        if (param_waitFlagTable.size() == 0) {
            param_waitFlagTable.set(Name("WaitStart"), 0, 0, 0);
            param_waitFlagTable.set(Name("Dummy"), 1, 0, 0);
        }
        field.setNamed(0x1, 0x0, &param_waitFlagTable, Name("param_waitFlag", false), 0x438);
        fields.push(field);
        Object016c7020 &debugFlagsTable = debugFlagsNames057d89c8();
        if (debugFlagsTable.size() == 0) {
            debugFlagsTable.set(Name("SkipWalkMode"), 0, 0, 0);
            debugFlagsTable.set(Name("DebugFlyMode_100"), 1, 0, 0);
            debugFlagsTable.set(Name("DebugFlyMode_500"), 2, 0, 0);
            debugFlagsTable.set(Name("DebugFlyMode_600"), 3, 0, 0);
        }
        field.setNamed(0x1, 0x2, &debugFlagsTable, Name("debugFlags", false), 0x420);
        fields.push(field);
        fields.lock.unlock();
        D_57d8890 = FUN_00cbb0e0(D_5945a38, batAi2ExtName(), smallAnimalAi2ExtName().index, 0x460,
                                 &fields, flags, create ? create : FUN_004bcf90,
                                 destroy ? destroy : FUN_004bd0e0, 0, 0);
    }
    D_16dc090 = saved;
}
