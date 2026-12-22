/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016c7020.h"
#include "tlg_game_object016c73a8.h"
#include "tlg_game_object016c7498.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_record002033c0.h"

/* derived names: the creator and the deleter the registration hands the
 * registry when its caller gives none (leaf_00d571d0.cpp, leaf_00d57320.cpp),
 * and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_00d571d0(void *, const Name &name);
void FUN_00d57320(Object00cb65f0 *object);
Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, Array05943280<Record002033c0> *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* the registered type of SoundEmitterExt */
extern Type00503fb0 *D_59490b0; /* derived name */

/* derived names: guarded name statics (0x580e648 (guard 0x580e640), 0x59490a0 (guard 0x5949098), 0x57c9dc8 (guard 0x57c9dc0), 0x59491e8 (guard 0x59491e0), 0x5833c08 (guard 0x5833c00), 0x57ca3b8 (guard 0x57ca3b0)), each registered with Name's destructor 0x1331800 */
inline const Name &soundListenerExtName() /* derived name */
{
    static Name D_580e648("SoundListenerExt", false);
    return D_580e648;
}

inline const Name &soundName() /* derived name */
{
    static Name D_59490a0("Sound", false);
    return D_59490a0;
}

inline const Name &noTypeName() /* derived name */
{
    static Name D_57c9dc8;
    return D_57c9dc8;
}

inline const Name &soundParamName() /* derived name */
{
    static Name D_59491e8("SoundParam", false);
    return D_59491e8;
}

inline const Name &soundEmitterExtName() /* derived name */
{
    static Name D_5833c08("SoundEmitterExt", false);
    return D_5833c08;
}

inline const Name &entityExtName() /* derived name */
{
    static Name D_57ca3b8("EntityExt", false);
    return D_57ca3b8;
}

/* derived names: the named values of "request", "flags", "categoryid": guarded static tables (0x59491f8, guard 0x59491f0, vtable 0x16c7498; 0x5949260, guard 0x5949258, vtable 0x16c7020; 0x5949388, guard 0x5949380, vtable 0x16c73a8; each registered
 * with its destructor through __cxa_atexit) */
inline Object016c7498 &requestNames059491f8() /* derived name */
{
    static Object016c7498 D_59491f8;
    return D_59491f8;
}

inline Object016c7020 &flagsNames05949260() /* derived name */
{
    static Object016c7020 D_5949260;
    return D_5949260;
}

inline Object016c73a8 &categoryidNames05949388() /* derived name */
{
    static Object016c73a8 D_5949388;
    return D_5949388;
}

/* derived names: the registration of the class "SoundEmitterExt" under "EntityExt" (0x180 bytes), once, on the heap
 * of the table's third owner (the thread's heap switched and put back in line, as FUN_00d457d0):
 * its fields, each set on one record and appended to a locked local array under the array's lock:
 * "listener" at +0x50 (kind 0xc, flags 0x14); "sound" at +0x70 (kind 0xc, flags 0x14); "soundFx" at
 * +0x78 (kind 0xa); "xfade" at +0x60 (kind 0xa); "xfadeIdx" at +0x64 (kind 0x1); "params" at +0xa0
 * (kind 0xc, flags 0x10000); "params_rev" at +0xb8 (kind 0xc); "params_del" at +0xc0 (kind 0xc);
 * "params_room_sub" at +0xc8 (kind 0xc); "request" at +0xd0 (kind 0x0, on the table requestNames);
 * "flags" at +0xd4 (kind 0x1, on the table flagsNames); "gain" at +0xd8 (kind 0x4); "pitch" at
 * +0xdc (kind 0x4); "maxDistance" at +0xe0 (kind 0x4); "distanceMultiplier" at +0xe4 (kind 0x4);
 * "fadeTime" at +0xe8 (kind 0x4); "loop" at +0xec (kind 0x0); "staticPoint" at +0xf4 (kind 0x0);
 * "scale" at +0xf8 (kind 0x4); "speed" at +0xfc (kind 0x4); "ang_speed" at +0x100 (kind 0x4);
 * "move_factor" at +0x120 (kind 0x4); "direction" at +0x140 (kind 0x7); "cutoffRadius" at +0x128
 * (kind 0x4); "has_line" at +0x7c (kind 0x0); "made_line" at +0x80 (kind 0x0, flags 0x14);
 * "shield_rate" at +0x88 (kind 0x4); "shield_rate_value" at +0x8c (kind 0x4); "shield_level" at
 * +0x94 (kind 0x4); "shield_level_value" at +0x98 (kind 0x4); "additional_distance" at +0x124 (kind
 * 0x4, flags 0x6); "category_id" at +0x17c (kind 0x0, flags 0x3, on the table categoryidNames);
 * "parent_orgName" at +0x170 (kind 0xa, flags 0x6); "mute" at +0x174 (kind 0x0, flags 0x2);
 * "darkness_distance" at +0x178 (kind 0x4, flags 0x2); then the registry's entry (0xd5bba9) */
void FUN_00d57330()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_59490b0) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        Object016c7498 &requestTable = requestNames059491f8();
        if (requestTable.size() == 0) {
            requestTable.add(Name("None"), 0);
            requestTable.add(Name("Play"), 1);
            requestTable.add(Name("EndLoop"), 2);
            requestTable.add(Name("Stop"), 3);
            requestTable.add(Name("Pause"), 4);
            requestTable.add(Name("Resume"), 5);
            requestTable.add(Name("Initial_Pause"), 6);
        }
        Object016c7020 &flagsTable = flagsNames05949260();
        if (flagsTable.size() == 0) {
            flagsTable.set(Name("disDoppler"), 0, 0, 0);
            flagsTable.set(Name("disPanning"), 1, 0, 0);
            flagsTable.set(Name("3D"), 2, 0, 0);
            flagsTable.set(Name("Liner"), 3, 0, 0);
            flagsTable.set(Name("LinerUpdatable"), 4, 0, 0);
            flagsTable.set(Name("enableDoppler"), 5, 0, 0);
            flagsTable.set(Name("enableParallel"), 6, 0, 0);
            flagsTable.set(Name("enableDirection"), 7, 0, 0);
            flagsTable.set(Name("disableSlow"), 8, 0, 0);
            flagsTable.set(Name("autoDirectionCondor"), 9, 0, 0);
            flagsTable.set(Name("effectShield_MAP"), 10, 0, 0);
            flagsTable.set(Name("staticPoint"), 11, 0, 0);
            flagsTable.set(Name("special_Stay"), 12, 0, 0);
            flagsTable.set(Name("Boy"), 13, 0, 0);
            flagsTable.set(Name("Condor"), 14, 0, 0);
            flagsTable.set(Name("Routable_Once"), 15, 0, 0);
            flagsTable.set(Name("Routable_Continuous"), 16, 0, 0);
            flagsTable.set(Name("Routable_Moved"), 17, 0, 0);
            flagsTable.set(Name("Routable_Disabled"), 18, 0, 0);
            flagsTable.set(Name("Condor_Voice"), 19, 0, 0);
            flagsTable.set(Name("disablePause"), 20, 0, 0);
        }
        field.set(0xc, 0x14, Name("listener", false), soundListenerExtName(), 0x50);
        fields.push(field);
        field.set(0xc, 0x14, Name("sound", false), soundName(), 0x70);
        fields.push(field);
        field.set(0xa, 0x0, Name("soundFx", false), noTypeName(), 0x78);
        fields.push(field);
        field.set(0xa, 0x0, Name("xfade", false), noTypeName(), 0x60);
        fields.push(field);
        field.set(0x1, 0x0, Name("xfadeIdx", false), noTypeName(), 0x64);
        fields.push(field);
        field.set(0xc, 0x10000, Name("params", false), soundParamName(), 0xa0);
        fields.push(field);
        field.set(0xc, 0x0, Name("params_rev", false), soundParamName(), 0xb8);
        fields.push(field);
        field.set(0xc, 0x0, Name("params_del", false), soundParamName(), 0xc0);
        fields.push(field);
        field.set(0xc, 0x0, Name("params_room_sub", false), soundParamName(), 0xc8);
        fields.push(field);
        field.setNamed(0x0, 0x0, &requestTable, Name("request", false), 0xd0);
        fields.push(field);
        field.setNamed(0x1, 0x0, &flagsTable, Name("flags", false), 0xd4);
        fields.push(field);
        field.set(0x4, 0x0, Name("gain", false), noTypeName(), 0xd8);
        fields.push(field);
        field.set(0x4, 0x0, Name("pitch", false), noTypeName(), 0xdc);
        fields.push(field);
        field.set(0x4, 0x0, Name("maxDistance", false), noTypeName(), 0xe0);
        fields.push(field);
        field.set(0x4, 0x0, Name("distanceMultiplier", false), noTypeName(), 0xe4);
        fields.push(field);
        field.set(0x4, 0x0, Name("fadeTime", false), noTypeName(), 0xe8);
        fields.push(field);
        field.set(0x0, 0x0, Name("loop", false), noTypeName(), 0xec);
        fields.push(field);
        field.set(0x0, 0x0, Name("staticPoint", false), noTypeName(), 0xf4);
        fields.push(field);
        field.set(0x4, 0x0, Name("scale", false), noTypeName(), 0xf8);
        fields.push(field);
        field.set(0x4, 0x0, Name("speed", false), noTypeName(), 0xfc);
        fields.push(field);
        field.set(0x4, 0x0, Name("ang_speed", false), noTypeName(), 0x100);
        fields.push(field);
        field.set(0x4, 0x0, Name("move_factor", false), noTypeName(), 0x120);
        fields.push(field);
        field.set(0x7, 0x0, Name("direction", false), noTypeName(), 0x140);
        fields.push(field);
        field.set(0x4, 0x0, Name("cutoffRadius", false), noTypeName(), 0x128);
        fields.push(field);
        field.set(0x0, 0x0, Name("has_line", false), noTypeName(), 0x7c);
        fields.push(field);
        field.set(0x0, 0x14, Name("made_line", false), noTypeName(), 0x80);
        fields.push(field);
        field.set(0x4, 0x0, Name("shield_rate", false), noTypeName(), 0x88);
        fields.push(field);
        field.set(0x4, 0x0, Name("shield_rate_value", false), noTypeName(), 0x8c);
        fields.push(field);
        field.set(0x4, 0x0, Name("shield_level", false), noTypeName(), 0x94);
        fields.push(field);
        field.set(0x4, 0x0, Name("shield_level_value", false), noTypeName(), 0x98);
        fields.push(field);
        field.set(0x4, 0x6, Name("additional_distance", false), noTypeName(), 0x124);
        fields.push(field);
        Object016c73a8 &categoryidTable = categoryidNames05949388();
        if (categoryidTable.size() == 0) {
            categoryidTable.add(Name("Invalid"), 0);
            categoryidTable.add(Name("Underwater"), 1);
            categoryidTable.add(Name("Environment"), 2);
            categoryidTable.add(Name("General"), 3);
        }
        field.setNamed(0x0, 0x3, &categoryidTable, Name("category_id", false), 0x17c);
        fields.push(field);
        field.set(0xa, 0x6, Name("parent_orgName", false), noTypeName(), 0x170);
        fields.push(field);
        field.set(0x0, 0x2, Name("mute", false), noTypeName(), 0x174);
        fields.push(field);
        field.set(0x4, 0x2, Name("darkness_distance", false), noTypeName(), 0x178);
        fields.push(field);
        fields.lock.unlock();
        D_59490b0 = FUN_00cbb0e0(D_5945a38, soundEmitterExtName(), entityExtName().index, 0x180,
                                 &fields, 0x100, FUN_00d571d0, FUN_00d57320, 0, 0);
    }
    D_16dc090 = saved;
}
