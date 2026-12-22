/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016c7020.h"
#include "tlg_game_object016c72e0.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_record002033c0.h"

/* derived names: the creator and the deleter the registration hands the
 * registry when its caller gives none (leaf_00d5d100.cpp, leaf_00d5d250.cpp),
 * and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_00d5d100(void *, const Name &name);
void FUN_00d5d250(Object00cb65f0 *object);
Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, Array05943280<Record002033c0> *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* the registered type of SoundListenerExt */
extern Type00503fb0 *D_5949500; /* derived name */

/* derived names: guarded name statics (0x57c9dc8 (guard 0x57c9dc0), 0x580e648 (guard 0x580e640), 0x57ca3b8 (guard 0x57ca3b0)), each registered with Name's destructor 0x1331800 */
inline const Name &noTypeName() /* derived name */
{
    static Name D_57c9dc8;
    return D_57c9dc8;
}

inline const Name &soundListenerExtName() /* derived name */
{
    static Name D_580e648("SoundListenerExt", false);
    return D_580e648;
}

inline const Name &entityExtName() /* derived name */
{
    static Name D_57ca3b8("EntityExt", false);
    return D_57ca3b8;
}

/* derived names: the named values of "direction": guarded static tables (0x5949510, guard 0x5949508, vtable 0x16c72e0; each registered
 * with its destructor through __cxa_atexit) */
inline Object016c72e0 &directionNames05949510() /* derived name */
{
    static Object016c72e0 D_5949510;
    return D_5949510;
}

/* derived names: the registration of the class "SoundListenerExt" under "EntityExt" (0xa0 bytes), once, on the heap
 * of the table's third owner (the thread's heap switched and put back in line, as FUN_00d457d0):
 * its fields, each set on one record and appended to a locked local array under the array's lock:
 * "direction" at +0x58 (kind 0x0, on the table directionNames); "cutoffRadius" at +0x50 (kind 0x4);
 * "gain" at +0x54 (kind 0x4); "gamespeed_script" at +0x5c (kind 0x4); "gamespeed_spell" at +0x60
 * (kind 0x4); "sound_mode" at +0x64 (kind 0x0); "volume_bgm" at +0x68 (kind 0x4); "volume_se" at
 * +0x6c (kind 0x4); "volume_voice" at +0x70 (kind 0x4); "room1" at +0x74 (kind 0x4); "room2" at
 * +0x78 (kind 0x4); "scene" at +0x7c (kind 0xa); "spell_rate" at +0x80 (kind 0x4); "lift_rate" at
 * +0x84 (kind 0x4); "wind" at +0x88 (kind 0x4); "wind_against" at +0x8c (kind 0x4); "depth_camera"
 * at +0x90 (kind 0x4); "depth_boy" at +0x94 (kind 0x4); "depth_condor" at +0x98 (kind 0x4); then
 * the registry's entry (0xd5f286) */
void FUN_00d5d260()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5949500) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        Object016c72e0 &directionTable = directionNames05949510();
        if (directionTable.size() == 0) {
            directionTable.add(Name("ZMinus"), 0);
            directionTable.add(Name("ZPlus"), 1);
        }
        field.setNamed(0x0, 0x0, &directionTable, Name("direction", false), 0x58);
        fields.push(field);
        field.set(0x4, 0x0, Name("cutoffRadius", false), noTypeName(), 0x50);
        fields.push(field);
        field.set(0x4, 0x0, Name("gain", false), noTypeName(), 0x54);
        fields.push(field);
        field.set(0x4, 0x0, Name("gamespeed_script", false), noTypeName(), 0x5c);
        fields.push(field);
        field.set(0x4, 0x0, Name("gamespeed_spell", false), noTypeName(), 0x60);
        fields.push(field);
        field.set(0x0, 0x0, Name("sound_mode", false), noTypeName(), 0x64);
        fields.push(field);
        field.set(0x4, 0x0, Name("volume_bgm", false), noTypeName(), 0x68);
        fields.push(field);
        field.set(0x4, 0x0, Name("volume_se", false), noTypeName(), 0x6c);
        fields.push(field);
        field.set(0x4, 0x0, Name("volume_voice", false), noTypeName(), 0x70);
        fields.push(field);
        field.set(0x4, 0x0, Name("room1", false), noTypeName(), 0x74);
        fields.push(field);
        field.set(0x4, 0x0, Name("room2", false), noTypeName(), 0x78);
        fields.push(field);
        field.set(0xa, 0x0, Name("scene", false), noTypeName(), 0x7c);
        fields.push(field);
        field.set(0x4, 0x0, Name("spell_rate", false), noTypeName(), 0x80);
        fields.push(field);
        field.set(0x4, 0x0, Name("lift_rate", false), noTypeName(), 0x84);
        fields.push(field);
        field.set(0x4, 0x0, Name("wind", false), noTypeName(), 0x88);
        fields.push(field);
        field.set(0x4, 0x0, Name("wind_against", false), noTypeName(), 0x8c);
        fields.push(field);
        field.set(0x4, 0x0, Name("depth_camera", false), noTypeName(), 0x90);
        fields.push(field);
        field.set(0x4, 0x0, Name("depth_boy", false), noTypeName(), 0x94);
        fields.push(field);
        field.set(0x4, 0x0, Name("depth_condor", false), noTypeName(), 0x98);
        fields.push(field);
        fields.lock.unlock();
        D_5949500 = FUN_00cbb0e0(D_5945a38, soundListenerExtName(), entityExtName().index, 0xa0,
                                 &fields, 0x100, FUN_00d5d100, FUN_00d5d250, 0, 0);
    }
    D_16dc090 = saved;
}
