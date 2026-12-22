/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016c7020.h"
#include "tlg_game_object016c73f0.h"
#include "tlg_game_object016c74e0.h"
#include "tlg_game_object016cb078.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_record002033c0.h"

/* derived names: the creator and the deleter the registration hands the
 * registry when its caller gives none (leaf_00b4d250.cpp, leaf_00b4d520.cpp),
 * and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_00b4d250(void *, const Name &name);
void FUN_00b4d520(Object00cb65f0 *object);
Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, Array05943280<Record002033c0> *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* the registered type of SoundSourceLiner */
extern Type00503fb0 *D_5833e58; /* derived name */

/* derived names: guarded name statics (0x57c9dc8 (guard 0x57c9dc0), 0x5833e50 (guard 0x5833e48), 0x5834060 (guard 0x5834058), 0x5833bf8 (guard 0x5833bf0), 0x5827908 (guard 0x5827900), 0x5834070 (guard 0x5834068), 0x57ca868 (guard 0x57ca860)), each registered with Name's destructor 0x1331800 */
inline const Name &noTypeName() /* derived name */
{
    static Name D_57c9dc8;
    return D_57c9dc8;
}

inline const Name &soundSourceElementName() /* derived name */
{
    static Name D_5833e50("SoundSourceElement", false);
    return D_5833e50;
}

inline const Name &soundSourceVolumeName() /* derived name */
{
    static Name D_5834060("SoundSourceVolume", false);
    return D_5834060;
}

inline const Name &sndxEmitterExtName() /* derived name */
{
    static Name D_5833bf8("SndxEmitterExt", false);
    return D_5833bf8;
}

inline const Name &soundEntityName() /* derived name */
{
    static Name D_5827908("SoundEntity", false);
    return D_5827908;
}

inline const Name &soundSourceLinerName() /* derived name */
{
    static Name D_5834070("SoundSourceLiner", false);
    return D_5834070;
}

inline const Name &entityName() /* derived name */
{
    static Name D_57ca868("Entity", false);
    return D_57ca868;
}

/* derived names: the named values of "debugFlag", "type", "speedtype", "linrequest": guarded static tables (0x5833e68, guard 0x5833e60, vtable 0x16c7020; 0x5833f90, guard 0x5833f88, vtable 0x16c74e0; 0x5833fd8, guard 0x5833fd0, vtable 0x16cb078; 0x5834028, guard 0x5834020, vtable 0x16c73f0; each registered
 * with its destructor through __cxa_atexit) */
inline Object016c7020 &debugFlagNames05833e68() /* derived name */
{
    static Object016c7020 D_5833e68;
    return D_5833e68;
}

inline Object016c74e0 &typeNames05833f90() /* derived name */
{
    static Object016c74e0 D_5833f90;
    return D_5833f90;
}

inline Object016cb078 &speedtypeNames05833fd8() /* derived name */
{
    static Object016cb078 D_5833fd8;
    return D_5833fd8;
}

inline Object016c73f0 &linrequestNames05834028() /* derived name */
{
    static Object016c73f0 D_5834028;
    return D_5834028;
}

/* derived names: the registration of the class "SoundSourceLiner" under "Entity" (0x340 bytes), once, on the heap
 * of the table's third owner (the thread's heap switched and put back in line, as FUN_00d457d0):
 * its fields, each set on one record and appended to a locked local array under the array's lock:
 * "active" at +0x2fc (kind 0x0, flags 0x2); "debugFlag" at +0x260 (kind 0x1, on the table
 * debugFlagNames); "type" at +0x258 (kind 0x0, on the table typeNames); "speedtype" at +0x25c (kind
 * 0x0, on the table speedtypeNames); "lin_request" at +0x264 (kind 0x0, flags 0x2, on the table
 * linrequestNames); "file" at +0x268 (kind 0xa); "request" at +0x26c (kind 0xa); "radius" at +0x270
 * (kind 0x4); "distanceBias" at +0x278 (kind 0x4); "distance" at +0x274 (kind 0x4); "subType" at
 * +0x2f8 (kind 0x0); "dirLevel0" at +0x314 (kind 0x4); "dirLevel1" at +0x318 (kind 0x4);
 * "dirAngle0" at +0x31c (kind 0x4); "dirAngle1" at +0x320 (kind 0x4); "reset" at +0x324 (kind 0x0,
 * flags 0x2); "command" at +0x2f4 (kind 0xa, flags 0x3); "num_enter" at +0x2f0 (kind 0x1, flags
 * 0x2); "elements" at +0x280 (kind 0xc, flags 0x10000); "volumes" at +0x298 (kind 0xc, flags
 * 0x10003); "maxRadius" at +0x30c (kind 0x4, flags 0x3); "proc_file" at +0x300 (kind 0xa, flags
 * 0x3); "proc_request" at +0x308 (kind 0xa, flags 0x3); "emitter" at +0x2e8 (kind 0xc, flags 0x2);
 * "speed" at +0x310 (kind 0x4, flags 0x3); "num_entities" at +0x2c8 (kind 0x1, flags 0x3);
 * "watersampler" at +0x2d0 (kind 0xc, flags 0x10002); "last_waterdepth" at +0x2cc (kind 0x4, flags
 * 0x3); then the registry's entry (0xb50b1e) */
void FUN_00b4d530()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5833e58) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0x0, 0x2, Name("active", false), noTypeName(), 0x2fc);
        fields.push(field);
        Object016c7020 &debugFlagTable = debugFlagNames05833e68();
        if (debugFlagTable.size() == 0)
            debugFlagTable.set(Name("DisableDraw"), 0, 0, 0);
        field.setNamed(0x1, 0x0, &debugFlagTable, Name("debugFlag", false), 0x260);
        fields.push(field);
        Object016c74e0 &typeTable = typeNames05833f90();
        if (typeTable.size() == 0) {
            typeTable.add(Name("SourceLiner"), 0);
            typeTable.add(Name("SourceLiner_Route(NG)"), 1);
            typeTable.add(Name("SourceLiner_Dynamic"), 2);
            typeTable.add(Name("SourceLiner_Dynamic_Auto"), 3);
            typeTable.add(Name("SourceLiner_AutoDelete"), 4);
        }
        field.setNamed(0x0, 0x0, &typeTable, Name("type", false), 0x258);
        fields.push(field);
        Object016cb078 &speedtypeTable = speedtypeNames05833fd8();
        if (speedtypeTable.size() == 0) {
            speedtypeTable.add(Name("Average"), 0);
            speedtypeTable.add(Name("Max"), 1);
            speedtypeTable.add(Name("Min"), 2);
            speedtypeTable.add(Name("Difference"), 3);
            speedtypeTable.add(Name("None"), 4);
            speedtypeTable.add(Name("Water_Difference"), 5);
        }
        field.setNamed(0x0, 0x0, &speedtypeTable, Name("speedtype", false), 0x25c);
        fields.push(field);
        Object016c73f0 &linrequestTable = linrequestNames05834028();
        if (linrequestTable.size() == 0) {
            linrequestTable.add(Name("None"), 0);
            linrequestTable.add(Name("EndLoop"), 1);
            linrequestTable.add(Name("Finish"), 2);
        }
        field.setNamed(0x0, 0x2, &linrequestTable, Name("lin_request", false), 0x264);
        fields.push(field);
        field.set(0xa, 0x0, Name("file", false), noTypeName(), 0x268);
        fields.push(field);
        field.set(0xa, 0x0, Name("request", false), noTypeName(), 0x26c);
        fields.push(field);
        field.set(0x4, 0x0, Name("radius", false), noTypeName(), 0x270);
        fields.push(field);
        field.set(0x4, 0x0, Name("distanceBias", false), noTypeName(), 0x278);
        fields.push(field);
        field.set(0x4, 0x0, Name("distance", false), noTypeName(), 0x274);
        fields.push(field);
        field.set(0x0, 0x0, Name("subType", false), noTypeName(), 0x2f8);
        fields.push(field);
        field.set(0x4, 0x0, Name("dirLevel0", false), noTypeName(), 0x314);
        fields.push(field);
        field.set(0x4, 0x0, Name("dirLevel1", false), noTypeName(), 0x318);
        fields.push(field);
        field.set(0x4, 0x0, Name("dirAngle0", false), noTypeName(), 0x31c);
        fields.push(field);
        field.set(0x4, 0x0, Name("dirAngle1", false), noTypeName(), 0x320);
        fields.push(field);
        field.set(0x0, 0x2, Name("reset", false), noTypeName(), 0x324);
        fields.push(field);
        field.set(0xa, 0x3, Name("command", false), noTypeName(), 0x2f4);
        fields.push(field);
        field.set(0x1, 0x2, Name("num_enter", false), noTypeName(), 0x2f0);
        fields.push(field);
        field.set(0xc, 0x10000, Name("elements", false), soundSourceElementName(), 0x280);
        fields.push(field);
        field.set(0xc, 0x10003, Name("volumes", false), soundSourceVolumeName(), 0x298);
        fields.push(field);
        field.set(0x4, 0x3, Name("maxRadius", false), noTypeName(), 0x30c);
        fields.push(field);
        field.set(0xa, 0x3, Name("proc_file", false), noTypeName(), 0x300);
        fields.push(field);
        field.set(0xa, 0x3, Name("proc_request", false), noTypeName(), 0x308);
        fields.push(field);
        field.set(0xc, 0x2, Name("emitter", false), sndxEmitterExtName(), 0x2e8);
        fields.push(field);
        field.set(0x4, 0x3, Name("speed", false), noTypeName(), 0x310);
        fields.push(field);
        field.set(0x1, 0x3, Name("num_entities", false), noTypeName(), 0x2c8);
        fields.push(field);
        field.set(0xc, 0x10002, Name("watersampler", false), soundEntityName(), 0x2d0);
        fields.push(field);
        field.set(0x4, 0x3, Name("last_waterdepth", false), noTypeName(), 0x2cc);
        fields.push(field);
        fields.lock.unlock();
        D_5833e58 = FUN_00cbb0e0(D_5945a38, soundSourceLinerName(), entityName().index, 0x340,
                                 &fields, 0x100, FUN_00b4d250, FUN_00b4d520, 0, 0);
    }
    D_16dc090 = saved;
}
