/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016c7020.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_record002033c0.h"

/* derived names: the creator and the deleter the registration hands the
 * registry when its caller gives none (leaf_008587e0.cpp, leaf_008589c0.cpp),
 * and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_008587e0(void *, const Name &name);
void FUN_008589c0(Object00cb65f0 *object);
Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, Array05943280<Record002033c0> *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* the registered type of SND_SoundFlags */
extern Type00503fb0 *D_581d718; /* derived name */

/* derived names: guarded name statics (0x57c9dc8 (guard 0x57c9dc0), 0x57ca3b8 (guard 0x57ca3b0), 0x581d740 (guard 0x581d738)), each registered with Name's destructor 0x1331800 */
inline const Name &noTypeName() /* derived name */
{
    static Name D_57c9dc8;
    return D_57c9dc8;
}

inline const Name &entityExtName() /* derived name */
{
    static Name D_57ca3b8("EntityExt", false);
    return D_57ca3b8;
}

inline const Name &sNDSoundFlagsName() /* derived name */
{
    static Name D_581d740("SND_SoundFlags", false);
    return D_581d740;
}

/* derived names: the registration of the class "SND_SoundFlags" under "EntityExt" (0x160 bytes), once, on the heap
 * of the table's third owner (the thread's heap switched and put back in line, as FUN_00d457d0):
 * its fields, each set on one record and appended to a locked local array under the array's lock:
 * "player_is_tense" at +0x34 (kind 0x0); "player_is_sad" at +0x38 (kind 0x0); "player_is_sneak" at
 * +0x3c (kind 0x0); "player_is_injured" at +0x40 (kind 0x0); "player_is_serious" at +0x44 (kind
 * 0x0); "player_is_confuse" at +0x48 (kind 0x0); "player_is_question" at +0x4c (kind 0x0);
 * "player_land_event" at +0x50 (kind 0x0); "item_material" at +0x54 (kind 0x0); "sound_wait_bgm" at
 * +0x58 (kind 0x0); "sound_play_bgm" at +0x5c (kind 0x0); "boy_water_entity" at +0x60 (kind 0xa);
 * "boy_no_inside_water" at +0x64 (kind 0x0); "boy_inside_water_root" at +0x70 (kind 0x0);
 * "boy_inside_water_lf" at +0x68 (kind 0x0); "boy_inside_water_rt" at +0x6c (kind 0x0);
 * "boy_depth_water_head" at +0x74 (kind 0x4); "boy_depth_water_root" at +0x80 (kind 0x4);
 * "boy_depth_water_lf" at +0x78 (kind 0x4); "boy_depth_water_rt" at +0x7c (kind 0x4);
 * "boy_sensor_wet" at +0xa0 (kind 0xc, flags 0x20004); "boy_wet_water_root" at +0xb0 (kind 0x4);
 * "boy_wet_water_lf" at +0xa8 (kind 0x4); "boy_wet_water_rt" at +0xac (kind 0x4);
 * "condor_water_entity" at +0xb4 (kind 0xa); "condor_inside_water_root" at +0xc8 (kind 0x0);
 * "condor_inside_water_hl" at +0xb8 (kind 0x0); "condor_inside_water_hr" at +0xbc (kind 0x0);
 * "condor_inside_water_fl" at +0xc0 (kind 0x0); "condor_inside_water_fr" at +0xc4 (kind 0x0);
 * "condor_depth_water_root" at +0xdc (kind 0x4); "condor_depth_water_hl" at +0xcc (kind 0x4);
 * "condor_depth_water_hr" at +0xd0 (kind 0x4); "condor_depth_water_fl" at +0xd4 (kind 0x4);
 * "condor_depth_water_fr" at +0xd8 (kind 0x4); "condor_sensor_wet" at +0x100 (kind 0xc, flags
 * 0x20004); "condor_wet_water_root" at +0x118 (kind 0x4); "condor_wet_water_hl" at +0x108 (kind
 * 0x4); "condor_wet_water_hr" at +0x10c (kind 0x4); "condor_wet_water_fl" at +0x110 (kind 0x4);
 * "condor_wet_water_fr" at +0x114 (kind 0x4); "condor_tail_drag_num" at +0x11c (kind 0x1);
 * "condor_tail_drag_speed" at +0x120 (kind 0x4); "pulse_material" at +0x124 (kind 0x1);
 * "particle_stop_condor_foot" at +0x128 (kind 0x0); "effect_stop" at +0x12c (kind 0x0); "patFlags"
 * at +0x130 (kind 0xa, flags 0x10000); "treasure_foot" at +0x148 (kind 0x0); "material_no_water" at
 * +0x14c (kind 0x0); "material_armor" at +0x150 (kind 0x0); "material_change" at +0x154 (kind 0x0);
 * "camera_under_water" at +0x158 (kind 0x0); "num_voice" at +0x15c (kind 0x0); then the registry's
 * entry (0x85dbb9) */
void FUN_008589d0()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_581d718) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0x0, 0x0, Name("player_is_tense", false), noTypeName(), 0x34);
        fields.push(field);
        field.set(0x0, 0x0, Name("player_is_sad", false), noTypeName(), 0x38);
        fields.push(field);
        field.set(0x0, 0x0, Name("player_is_sneak", false), noTypeName(), 0x3c);
        fields.push(field);
        field.set(0x0, 0x0, Name("player_is_injured", false), noTypeName(), 0x40);
        fields.push(field);
        field.set(0x0, 0x0, Name("player_is_serious", false), noTypeName(), 0x44);
        fields.push(field);
        field.set(0x0, 0x0, Name("player_is_confuse", false), noTypeName(), 0x48);
        fields.push(field);
        field.set(0x0, 0x0, Name("player_is_question", false), noTypeName(), 0x4c);
        fields.push(field);
        field.set(0x0, 0x0, Name("player_land_event", false), noTypeName(), 0x50);
        fields.push(field);
        field.set(0x0, 0x0, Name("item_material", false), noTypeName(), 0x54);
        fields.push(field);
        field.set(0x0, 0x0, Name("sound_wait_bgm", false), noTypeName(), 0x58);
        fields.push(field);
        field.set(0x0, 0x0, Name("sound_play_bgm", false), noTypeName(), 0x5c);
        fields.push(field);
        field.set(0xa, 0x0, Name("boy_water_entity", false), noTypeName(), 0x60);
        fields.push(field);
        field.set(0x0, 0x0, Name("boy_no_inside_water", false), noTypeName(), 0x64);
        fields.push(field);
        field.set(0x0, 0x0, Name("boy_inside_water_root", false), noTypeName(), 0x70);
        fields.push(field);
        field.set(0x0, 0x0, Name("boy_inside_water_lf", false), noTypeName(), 0x68);
        fields.push(field);
        field.set(0x0, 0x0, Name("boy_inside_water_rt", false), noTypeName(), 0x6c);
        fields.push(field);
        field.set(0x4, 0x0, Name("boy_depth_water_head", false), noTypeName(), 0x74);
        fields.push(field);
        field.set(0x4, 0x0, Name("boy_depth_water_root", false), noTypeName(), 0x80);
        fields.push(field);
        field.set(0x4, 0x0, Name("boy_depth_water_lf", false), noTypeName(), 0x78);
        fields.push(field);
        field.set(0x4, 0x0, Name("boy_depth_water_rt", false), noTypeName(), 0x7c);
        fields.push(field);
        field.set(0xc, 0x20004, Name("boy_sensor_wet", false), entityExtName(), 0xa0);
        fields.push(field);
        field.set(0x4, 0x0, Name("boy_wet_water_root", false), noTypeName(), 0xb0);
        fields.push(field);
        field.set(0x4, 0x0, Name("boy_wet_water_lf", false), noTypeName(), 0xa8);
        fields.push(field);
        field.set(0x4, 0x0, Name("boy_wet_water_rt", false), noTypeName(), 0xac);
        fields.push(field);
        field.set(0xa, 0x0, Name("condor_water_entity", false), noTypeName(), 0xb4);
        fields.push(field);
        field.set(0x0, 0x0, Name("condor_inside_water_root", false), noTypeName(), 0xc8);
        fields.push(field);
        field.set(0x0, 0x0, Name("condor_inside_water_hl", false), noTypeName(), 0xb8);
        fields.push(field);
        field.set(0x0, 0x0, Name("condor_inside_water_hr", false), noTypeName(), 0xbc);
        fields.push(field);
        field.set(0x0, 0x0, Name("condor_inside_water_fl", false), noTypeName(), 0xc0);
        fields.push(field);
        field.set(0x0, 0x0, Name("condor_inside_water_fr", false), noTypeName(), 0xc4);
        fields.push(field);
        field.set(0x4, 0x0, Name("condor_depth_water_root", false), noTypeName(), 0xdc);
        fields.push(field);
        field.set(0x4, 0x0, Name("condor_depth_water_hl", false), noTypeName(), 0xcc);
        fields.push(field);
        field.set(0x4, 0x0, Name("condor_depth_water_hr", false), noTypeName(), 0xd0);
        fields.push(field);
        field.set(0x4, 0x0, Name("condor_depth_water_fl", false), noTypeName(), 0xd4);
        fields.push(field);
        field.set(0x4, 0x0, Name("condor_depth_water_fr", false), noTypeName(), 0xd8);
        fields.push(field);
        field.set(0xc, 0x20004, Name("condor_sensor_wet", false), entityExtName(), 0x100);
        fields.push(field);
        field.set(0x4, 0x0, Name("condor_wet_water_root", false), noTypeName(), 0x118);
        fields.push(field);
        field.set(0x4, 0x0, Name("condor_wet_water_hl", false), noTypeName(), 0x108);
        fields.push(field);
        field.set(0x4, 0x0, Name("condor_wet_water_hr", false), noTypeName(), 0x10c);
        fields.push(field);
        field.set(0x4, 0x0, Name("condor_wet_water_fl", false), noTypeName(), 0x110);
        fields.push(field);
        field.set(0x4, 0x0, Name("condor_wet_water_fr", false), noTypeName(), 0x114);
        fields.push(field);
        field.set(0x1, 0x0, Name("condor_tail_drag_num", false), noTypeName(), 0x11c);
        fields.push(field);
        field.set(0x4, 0x0, Name("condor_tail_drag_speed", false), noTypeName(), 0x120);
        fields.push(field);
        field.set(0x1, 0x0, Name("pulse_material", false), noTypeName(), 0x124);
        fields.push(field);
        field.set(0x0, 0x0, Name("particle_stop_condor_foot", false), noTypeName(), 0x128);
        fields.push(field);
        field.set(0x0, 0x0, Name("effect_stop", false), noTypeName(), 0x12c);
        fields.push(field);
        field.set(0xa, 0x10000, Name("patFlags", false), noTypeName(), 0x130);
        fields.push(field);
        field.set(0x0, 0x0, Name("treasure_foot", false), noTypeName(), 0x148);
        fields.push(field);
        field.set(0x0, 0x0, Name("material_no_water", false), noTypeName(), 0x14c);
        fields.push(field);
        field.set(0x0, 0x0, Name("material_armor", false), noTypeName(), 0x150);
        fields.push(field);
        field.set(0x0, 0x0, Name("material_change", false), noTypeName(), 0x154);
        fields.push(field);
        field.set(0x0, 0x0, Name("camera_under_water", false), noTypeName(), 0x158);
        fields.push(field);
        field.set(0x0, 0x0, Name("num_voice", false), noTypeName(), 0x15c);
        fields.push(field);
        fields.lock.unlock();
        D_581d718 = FUN_00cbb0e0(D_5945a38, sNDSoundFlagsName(), entityExtName().index, 0x160,
                                 &fields, 0x100, FUN_008587e0, FUN_008589c0, 0, 0);
    }
    D_16dc090 = saved;
}
