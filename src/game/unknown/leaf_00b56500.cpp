/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016c7020.h"
#include "tlg_game_object016cac70.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_record002033c0.h"

/* derived names: the creator and the deleter the registration hands the
 * registry (leaf_00b56280.cpp, leaf_00b564f0.cpp),
 * and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_00b56280(void *, const Name &name);
void FUN_00b564f0(Object00cb65f0 *object);
Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, Array05943280<Record002033c0> *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* the registered type of SoundTag */
extern Type00503fb0 *D_58340b8;

/* derived names: guarded name statics (0x57c9dc8 (guard 0x57c9dc0), 0x58340c8 (guard 0x58340c0), 0x58343c8 (guard 0x58343c0), 0x5833bf8 (guard 0x5833bf0), 0x5834200 (guard 0x58341f8), 0x57ca3b8 (guard 0x57ca3b0)), each registered with
 * Name's destructor 0x1331800 */
inline const Name &noTypeName() /* derived name */
{
    static Name D_57c9dc8;
    return D_57c9dc8;
}

inline const Name &soundTagParamName() /* derived name */
{
    static Name D_58340c8("SoundTag_Param", false);
    return D_58340c8;
}

inline const Name &windRecvExtName() /* derived name */
{
    static Name D_58343c8("WindRecvExt", false);
    return D_58343c8;
}

inline const Name &sndxEmitterExtName() /* derived name */
{
    static Name D_5833bf8("SndxEmitterExt", false);
    return D_5833bf8;
}

inline const Name &soundTagName() /* derived name */
{
    static Name D_5834200("SoundTag", false);
    return D_5834200;
}

inline const Name &entityExtName() /* derived name */
{
    static Name D_57ca3b8("EntityExt", false);
    return D_57ca3b8;
}

/* derived names: the named values of "tagType", "flags": guarded static tables (0x5834230, guard 0x5834228, vtable 0x16cac70; 0x58342a0, guard 0x5834298, vtable 0x16c7020; each registered
 * with its destructor through __cxa_atexit) */
inline Object016cac70 &tagTypeNames05834230() /* derived name */
{
    static Object016cac70 D_5834230;
    return D_5834230;
}

inline Object016c7020 &flagsNames058342a0() /* derived name */
{
    static Object016c7020 D_58342a0;
    return D_58342a0;
}

/* derived names: the registration of the class "SoundTag" under "EntityExt" (0x150 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0):its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "tagType" at +0x54 (kind 0x0, flags 0x0, on the table tagTypeNames); "flags" at +0x50 (kind 0x1, flags 0x0, on the table flagsNames); "file" at +0x5c (kind 0xa, flags 0x0); "request" at +0x60 (kind 0xa, flags 0x0); "minInterval" at +0x68 (kind 0x4, flags 0x0); "rate" at +0x6c (kind 0x4, flags 0x0); "subType" at +0x74 (kind 0x0, flags 0x0); "params" at +0xd8 (kind 0xc, flags 0x10000); "use_limit" at +0xa0 (kind 0x0, flags 0x0); "limit_put" at +0xa4 (kind 0x4, flags 0x0); "limit_del" at +0xa8 (kind 0x4, flags 0x0); "use_limit_ang" at +0xac (kind 0x0, flags 0x0); "limit_ang_put" at +0xb0 (kind 0x4, flags 0x0); "limit_ang_del" at +0xb4 (kind 0x4, flags 0x0); "oneshot_command" at +0xf4 (kind 0xa, flags 0x0); "oneshot_arg" at +0xf8 (kind 0xa, flags 0x0); "oneshot_arg_ext" at +0xfc (kind 0xa, flags 0x0); "dirLevel0" at +0x100 (kind 0x4, flags 0x0); "dirLevel1" at +0x104 (kind 0x4, flags 0x0); "dirAngle0" at +0x108 (kind 0x4, flags 0x0); "dirAngle1" at +0x10c (kind 0x4, flags 0x0); "distanceBias" at +0x110 (kind 0x4, flags 0x0); "wind_recv" at +0xd0 (kind 0xc, flags 0x0); "active" at +0x94 (kind 0x0, flags 0x12); "posted" at +0x8c (kind 0x0, flags 0x12); "removed" at +0x90 (kind 0x0, flags 0x12); "emitter" at +0xc0 (kind 0xc, flags 0x12); "emitter_name" at +0xc8 (kind 0xa, flags 0x12); "release" at +0xb8 (kind 0x1, flags 0x12); "maxDistance" at +0x64 (kind 0x4, flags 0x13); "command" at +0x70 (kind 0xa, flags 0x13); "debugDistance" at +0x84 (kind 0x4, flags 0x13); "interval" at +0x88 (kind 0x4, flags 0x13); "proc_file" at +0x78 (kind 0xa, flags 0x13); "proc_request" at +0x80 (kind 0xa, flags 0x13); "debugValueA" at +0x98 (kind 0x4, flags 0x12); "debugValueB" at +0x9c (kind 0x4, flags 0x12); "force_away" at +0xf0 (kind 0x0, flags 0x12); "impulse_time" at +0x114 (kind 0x4, flags 0x12); "signal" at +0x118 (kind 0x0, flags 0x12); "particle_name" at +0x120 (kind 0xa, flags 0x0); "particle_emitter" at +0x124 (kind 0xa, flags 0x12); "oldWPos" at +0x130 (kind 0x7, flags 0x3); "diff" at +0x144 (kind 0x4, flags 0x3); then the registry's entry (0xb5b240) */
void FUN_00b56500()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_58340b8) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        Object016cac70 &tagTypeTable = tagTypeNames05834230();
        if (tagTypeTable.size() == 0) {
            tagTypeTable.add(Name("Environment"), 0);
            tagTypeTable.add(Name("Physics"), 1);
            tagTypeTable.add(Name("Impulse"), 2);
            tagTypeTable.add(Name("Impulse_Recieve"), 3);
            tagTypeTable.add(Name("Physics_OneShot"), 4);
            tagTypeTable.add(Name("Physics_Rolling"), 5);
            tagTypeTable.add(Name("Wind"), 6);
            tagTypeTable.add(Name("Physics_OneShot_Limit"), 7);
            tagTypeTable.add(Name("Signal"), 8);
            tagTypeTable.add(Name("ImpulseStop"), 9);
        }
        field.setNamed(0x0, 0x0, &tagTypeTable, Name("tagType", false), 0x54);
        fields.push(field);
        Object016c7020 &flagsTable = flagsNames058342a0();
        if (flagsTable.size() == 0) {
            flagsTable.set(Name("Axis_X"), 0, 0, 0);
            flagsTable.set(Name("Axis_Y"), 1, 0, 0);
            flagsTable.set(Name("Axis_Z"), 2, 0, 0);
            flagsTable.set(Name("Axis_WORLD"), 3, 0, 0);
            flagsTable.set(Name("Disable"), 4, 0, 0);
        }
        field.setNamed(0x1, 0x0, &flagsTable, Name("flags", false), 0x50);
        fields.push(field);
        field.set(0xa, 0x0, Name("file", false), noTypeName(), 0x5c);
        fields.push(field);
        field.set(0xa, 0x0, Name("request", false), noTypeName(), 0x60);
        fields.push(field);
        field.set(0x4, 0x0, Name("minInterval", false), noTypeName(), 0x68);
        fields.push(field);
        field.set(0x4, 0x0, Name("rate", false), noTypeName(), 0x6c);
        fields.push(field);
        field.set(0x0, 0x0, Name("subType", false), noTypeName(), 0x74);
        fields.push(field);
        field.set(0xc, 0x10000, Name("params", false), soundTagParamName(), 0xd8);
        fields.push(field);
        field.set(0x0, 0x0, Name("use_limit", false), noTypeName(), 0xa0);
        fields.push(field);
        field.set(0x4, 0x0, Name("limit_put", false), noTypeName(), 0xa4);
        fields.push(field);
        field.set(0x4, 0x0, Name("limit_del", false), noTypeName(), 0xa8);
        fields.push(field);
        field.set(0x0, 0x0, Name("use_limit_ang", false), noTypeName(), 0xac);
        fields.push(field);
        field.set(0x4, 0x0, Name("limit_ang_put", false), noTypeName(), 0xb0);
        fields.push(field);
        field.set(0x4, 0x0, Name("limit_ang_del", false), noTypeName(), 0xb4);
        fields.push(field);
        field.set(0xa, 0x0, Name("oneshot_command", false), noTypeName(), 0xf4);
        fields.push(field);
        field.set(0xa, 0x0, Name("oneshot_arg", false), noTypeName(), 0xf8);
        fields.push(field);
        field.set(0xa, 0x0, Name("oneshot_arg_ext", false), noTypeName(), 0xfc);
        fields.push(field);
        field.set(0x4, 0x0, Name("dirLevel0", false), noTypeName(), 0x100);
        fields.push(field);
        field.set(0x4, 0x0, Name("dirLevel1", false), noTypeName(), 0x104);
        fields.push(field);
        field.set(0x4, 0x0, Name("dirAngle0", false), noTypeName(), 0x108);
        fields.push(field);
        field.set(0x4, 0x0, Name("dirAngle1", false), noTypeName(), 0x10c);
        fields.push(field);
        field.set(0x4, 0x0, Name("distanceBias", false), noTypeName(), 0x110);
        fields.push(field);
        field.set(0xc, 0x0, Name("wind_recv", false), windRecvExtName(), 0xd0);
        fields.push(field);
        field.set(0x0, 0x12, Name("active", false), noTypeName(), 0x94);
        fields.push(field);
        field.set(0x0, 0x12, Name("posted", false), noTypeName(), 0x8c);
        fields.push(field);
        field.set(0x0, 0x12, Name("removed", false), noTypeName(), 0x90);
        fields.push(field);
        field.set(0xc, 0x12, Name("emitter", false), sndxEmitterExtName(), 0xc0);
        fields.push(field);
        field.set(0xa, 0x12, Name("emitter_name", false), noTypeName(), 0xc8);
        fields.push(field);
        field.set(0x1, 0x12, Name("release", false), noTypeName(), 0xb8);
        fields.push(field);
        field.set(0x4, 0x13, Name("maxDistance", false), noTypeName(), 0x64);
        fields.push(field);
        field.set(0xa, 0x13, Name("command", false), noTypeName(), 0x70);
        fields.push(field);
        field.set(0x4, 0x13, Name("debugDistance", false), noTypeName(), 0x84);
        fields.push(field);
        field.set(0x4, 0x13, Name("interval", false), noTypeName(), 0x88);
        fields.push(field);
        field.set(0xa, 0x13, Name("proc_file", false), noTypeName(), 0x78);
        fields.push(field);
        field.set(0xa, 0x13, Name("proc_request", false), noTypeName(), 0x80);
        fields.push(field);
        field.set(0x4, 0x12, Name("debugValueA", false), noTypeName(), 0x98);
        fields.push(field);
        field.set(0x4, 0x12, Name("debugValueB", false), noTypeName(), 0x9c);
        fields.push(field);
        field.set(0x0, 0x12, Name("force_away", false), noTypeName(), 0xf0);
        fields.push(field);
        field.set(0x4, 0x12, Name("impulse_time", false), noTypeName(), 0x114);
        fields.push(field);
        field.set(0x0, 0x12, Name("signal", false), noTypeName(), 0x118);
        fields.push(field);
        field.set(0xa, 0x0, Name("particle_name", false), noTypeName(), 0x120);
        fields.push(field);
        field.set(0xa, 0x12, Name("particle_emitter", false), noTypeName(), 0x124);
        fields.push(field);
        field.set(0x7, 0x3, Name("oldWPos", false), noTypeName(), 0x130);
        fields.push(field);
        field.set(0x4, 0x3, Name("diff", false), noTypeName(), 0x144);
        fields.push(field);
        fields.lock.unlock();
        D_58340b8 = FUN_00cbb0e0(D_5945a38, soundTagName(), entityExtName().index, 0x150, &fields,
                                 0x100, FUN_00b56280, FUN_00b564f0, 0, 0);
    }
    D_16dc090 = saved;
}
