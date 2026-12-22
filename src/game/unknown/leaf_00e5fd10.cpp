/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016c7020.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_record002033c0.h"

/* derived names: the creators and the deleters the registrations hand the registry
 * (leaf_00e628f0.cpp, leaf_00e62a80.cpp, leaf_00e62c90.cpp, leaf_00e62e40.cpp, leaf_00e63050.cpp,
 * leaf_00e631f0.cpp, leaf_00e636b0.cpp, leaf_00e63810.cpp),
 * and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_00e628f0(void *, const Name &name);
void FUN_00e62a80(Object00cb65f0 *object);
Object016b9108 *FUN_00e62c90(void *, const Name &name);
void FUN_00e62e40(Object00cb65f0 *object);
Object016b9108 *FUN_00e63050(void *, const Name &name);
void FUN_00e631f0(Object00cb65f0 *object);
Object016b9108 *FUN_00e636b0(void *, const Name &name);
void FUN_00e63810(Object00cb65f0 *object);
Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, Array05943280<Record002033c0> *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* the registered types of FlowAbs, FlowEase, FlowNormalize, FlowPlug */
extern Type00503fb0 *D_5a8c750; /* derived name */
extern Type00503fb0 *D_5a8c890; /* derived name */
extern Type00503fb0 *D_5a8caf8; /* derived name */
extern Type00503fb0 *D_5a8cc38; /* derived name */

/* derived names: guarded name statics (0x57fc058 (guard 0x57fc050), 0x5a8c888 (guard 0x5a8c880),
 * 0x57fbff0 (guard 0x57fbfe8), 0x57c9dc8 (guard 0x57c9dc0), 0x5a8caf0 (guard 0x5a8cae8), 0x5a8cc30
 * (guard 0x5a8cc28)), each registered with Name's destructor 0x1331800 */
inline const Name &flowPlugName() /* derived name */
{
    static Name D_57fc058("FlowPlug", false);
    return D_57fc058;
}

inline const Name &flowAbsName() /* derived name */
{
    static Name D_5a8c888("FlowAbs", false);
    return D_5a8c888;
}

inline const Name &bhvNodeName() /* derived name */
{
    static Name D_57fbff0("BhvNode", false);
    return D_57fbff0;
}

inline const Name &noTypeName() /* derived name */
{
    static Name D_57c9dc8;
    return D_57c9dc8;
}

inline const Name &flowEaseName() /* derived name */
{
    static Name D_5a8caf0("FlowEase", false);
    return D_5a8caf0;
}

inline const Name &flowNormalizeName() /* derived name */
{
    static Name D_5a8cc30("FlowNormalize", false);
    return D_5a8cc30;
}

/* derived names: the named values of "debugFlags": guarded static tables (0x5a8c760, guard
 * 0x5a8c758, vtable 0x16c7020; each registered with its destructor through __cxa_atexit) */
inline Object016c7020 &debugFlagsNames05a8c760() /* derived name */
{
    static Object016c7020 D_5a8c760;
    return D_5a8c760;
}

/* derived names: the named values of "debugFlags", "flowFlags": guarded static tables (0x5a8c8a0,
 * guard 0x5a8c898, vtable 0x16c7020; 0x5a8c9c8, guard 0x5a8c9c0, vtable 0x16c7020; each registered
 * with its destructor through __cxa_atexit) */
inline Object016c7020 &debugFlagsNames05a8c8a0() /* derived name */
{
    static Object016c7020 D_5a8c8a0;
    return D_5a8c8a0;
}

inline Object016c7020 &flowFlagsNames05a8c9c8() /* derived name */
{
    static Object016c7020 D_5a8c9c8;
    return D_5a8c9c8;
}

/* derived names: the named values of "debugFlags": guarded static tables (0x5a8cb08, guard
 * 0x5a8cb00, vtable 0x16c7020; each registered with its destructor through __cxa_atexit) */
inline Object016c7020 &debugFlagsNames05a8cb08() /* derived name */
{
    static Object016c7020 D_5a8cb08;
    return D_5a8cb08;
}

/* derived names: the registration of the class "FlowAbs" under "BhvNode" (0x48 bytes), once, on the
 * heap of the table's third owner (the thread's heap switched and put back in line, as
 * FUN_00d457d0): its fields, each set on one record and appended to a locked local array under the
 * array's lock: "debugFlags" at +0x28 (kind 0x1, flags 0x2), on the table debugFlagsNames05a8c760;
 * "out" at +0x30 (kind 0xc, flags 0x10000); then the registry's entry (0xe60389) */
inline void registerFlowAbs()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5a8c750) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        Object016c7020 &debugFlagsTable = debugFlagsNames05a8c760();
        if (debugFlagsTable.size() == 0)
            debugFlagsTable.set(Name("Log"), 0, 0, 0);
        field.setNamed(0x1, 0x2, &debugFlagsTable, Name("debugFlags", false), 0x28);
        fields.push(field);
        field.set(0xc, 0x10000, Name("out", false), flowPlugName(), 0x30);
        fields.push(field);
        fields.lock.unlock();
        D_5a8c750 = FUN_00cbb0e0(D_5945a38, flowAbsName(), bhvNodeName().index, 0x48, &fields,
                                 0x100, FUN_00e628f0, FUN_00e62a80, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "FlowEase" under "BhvNode" (0x70 bytes), once, on
 * the heap of the table's third owner (the thread's heap switched and put back in line, as
 * FUN_00d457d0): its fields, each set on one record and appended to a locked local array under the
 * array's lock: "debugFlags" at +0x28 (kind 0x1, flags 0x2), on the table debugFlagsNames05a8c8a0;
 * "flowFlags" at +0x2c (kind 0x1), on the table flowFlagsNames05a8c9c8; "initialValue" at +0x30
 * (kind 0x4); "duration" at +0x34 (kind 0x4); "threshold" at +0x38 (kind 0x4); "points" at +0x40
 * (kind 0x7); "out" at +0x50 (kind 0xc, flags 0x10000); then the registry's entry (0xe613d1) */
inline void registerFlowEase()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5a8c890) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        Object016c7020 &debugFlagsTable = debugFlagsNames05a8c8a0();
        if (debugFlagsTable.size() == 0)
            debugFlagsTable.set(Name("Log"), 0, 0, 0);
        Object016c7020 &flowFlagsTable = flowFlagsNames05a8c9c8();
        if (flowFlagsTable.size() == 0)
            flowFlagsTable.set(Name("EnableInitialValue"), 0, 0, 0);
        field.setNamed(0x1, 0x2, &debugFlagsTable, Name("debugFlags", false), 0x28);
        fields.push(field);
        field.setNamed(0x1, 0x0, &flowFlagsTable, Name("flowFlags", false), 0x2c);
        fields.push(field);
        field.set(0x4, 0x0, Name("initialValue", false), noTypeName(), 0x30);
        fields.push(field);
        field.set(0x4, 0x0, Name("duration", false), noTypeName(), 0x34);
        fields.push(field);
        field.set(0x4, 0x0, Name("threshold", false), noTypeName(), 0x38);
        fields.push(field);
        field.set(0x7, 0x0, Name("points", false), noTypeName(), 0x40);
        fields.push(field);
        field.set(0xc, 0x10000, Name("out", false), flowPlugName(), 0x50);
        fields.push(field);
        fields.lock.unlock();
        D_5a8c890 = FUN_00cbb0e0(D_5945a38, flowEaseName(), bhvNodeName().index, 0x70, &fields,
                                 0x100, FUN_00e62c90, FUN_00e62e40, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "FlowNormalize" under "BhvNode" (0x58 bytes), once,
 * on the heap of the table's third owner (the thread's heap switched and put back in line, as
 * FUN_00d457d0): its fields, each set on one record and appended to a locked local array under the
 * array's lock: "debugFlags" at +0x28 (kind 0x1, flags 0x2), on the table debugFlagsNames05a8cb08;
 * "divn" at +0x48 (kind 0xc); "out" at +0x30 (kind 0xc, flags 0x10000); then the registry's entry
 * (0xe61d35) */
inline void registerFlowNormalize()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5a8caf8) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        Object016c7020 &debugFlagsTable = debugFlagsNames05a8cb08();
        if (debugFlagsTable.size() == 0)
            debugFlagsTable.set(Name("Log"), 0, 0, 0);
        field.setNamed(0x1, 0x2, &debugFlagsTable, Name("debugFlags", false), 0x28);
        fields.push(field);
        field.set(0xc, 0x0, Name("divn", false), bhvNodeName(), 0x48);
        fields.push(field);
        field.set(0xc, 0x10000, Name("out", false), flowPlugName(), 0x30);
        fields.push(field);
        fields.lock.unlock();
        D_5a8caf8 = FUN_00cbb0e0(D_5945a38, flowNormalizeName(), bhvNodeName().index, 0x58, &fields,
                                 0x100, FUN_00e63050, FUN_00e631f0, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "FlowPlug" under "BhvNode" (0x40 bytes), once, on
 * the heap of the table's third owner (the thread's heap switched and put back in line, as
 * FUN_00d457d0): its fields, each set on one record and appended to a locked local array under the
 * array's lock: "source" at +0x28 (kind 0xa); "destination" at +0x2c (kind 0xa); "srcNode" at +0x30
 * (kind 0xc, flags 0x20004); "dstNode" at +0x38 (kind 0xc); then the registry's entry (0xe6273b) */
inline void registerFlowPlug()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5a8cc38) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0xa, 0x0, Name("source", false), noTypeName(), 0x28);
        fields.push(field);
        field.set(0xa, 0x0, Name("destination", false), noTypeName(), 0x2c);
        fields.push(field);
        field.set(0xc, 0x20004, Name("srcNode", false), bhvNodeName(), 0x30);
        fields.push(field);
        field.set(0xc, 0x0, Name("dstNode", false), bhvNodeName(), 0x38);
        fields.push(field);
        fields.lock.unlock();
        D_5a8cc38 = FUN_00cbb0e0(D_5945a38, flowPlugName(), bhvNodeName().index, 0x40, &fields,
                                 0x100, FUN_00e636b0, FUN_00e63810, 0, 0);
    }
    D_16dc090 = saved;
}

// NONMATCHING: 1458/2349 in the wide mini (r80/run80.sh, after D115): first at 0xe617ff (the first
// field of "FlowNormalize"): the base compares the old name index in memory and loads it again after
// the locked increment (0xe61819), this build loads it once before the compare (as
// leaf_008c25c0.cpp at 0x8c5935); 205 lines differ after it.
/* derived name: the registrations of "FlowAbs" and "FlowEase" and "FlowNormalize" and "FlowPlug", in this order */
void FUN_00e5fd10()
{
    registerFlowAbs();
    registerFlowEase();
    registerFlowNormalize();
    registerFlowPlug();
}
