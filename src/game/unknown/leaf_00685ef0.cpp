/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_names05949950.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016c7020.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_record002033c0.h"

/* derived names: the creator and the deleter the registration hands the
 * registry when its caller gives none (leaf_00685d90.cpp, leaf_00685ee0.cpp),
 * and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_00685d90(void *, const Name &name);
void FUN_00685ee0(Object00cb65f0 *object);
Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, Array05943280<Record002033c0> *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* the registered type of PointingCameraParam */
extern Type00503fb0 *D_5813f48; /* derived name */

/* derived names: guarded name statics (0x57c9dc8 (guard 0x57c9dc0), 0x58141b0 (guard 0x58141a8)), each registered with Name's destructor 0x1331800 */
inline const Name &noTypeName() /* derived name */
{
    static Name D_57c9dc8;
    return D_57c9dc8;
}

inline const Name &pointingCameraParamName() /* derived name */
{
    static Name D_58141b0("PointingCameraParam", false);
    return D_58141b0;
}

/* derived names: the named bits of "chasePulseflags", "pulseViewflags": guarded static slot tables (0x5813f60, guard 0x5813f58; 0x5814088, guard 0x5814080; vtable 0x16c7020, the
 * destructor 0x1331ee0 registered with __cxa_atexit) */
inline Object016c7020 &chasePulseflagsNames05813f60() /* derived name */
{
    static Object016c7020 D_5813f60;
    return D_5813f60;
}

inline Object016c7020 &pulseViewflagsNames05814088() /* derived name */
{
    static Object016c7020 D_5814088;
    return D_5814088;
}

/* derived names: the registration of the class "PointingCameraParam" under "Object" (0x2e0 bytes), once, on the heap
 * of the table's third owner (the thread's heap switched and put back in line, as FUN_00d457d0):
 * its fields, each set on one record and appended to a locked local array under the array's lock:
 * "Common_collRadius" at +0x24 (kind 0x4); "Base_Pointing_rodLength" at +0x28 (kind 0x4);
 * "Base_Pointing_baseFov" at +0x2c (kind 0x4); "Base_Pointing_SpringRodPos_Str" at +0x34 (kind
 * 0x4); "Base_Pointing_SpringRodPos_Range" at +0x38 (kind 0x5); "Base_Pointing_SpringRodPos_Fric"
 * at +0x40 (kind 0x5); "Base_Pointing_SpringRodLength_Str" at +0x4c (kind 0x4);
 * "Base_Pointing_SpringRodLength_Range" at +0x50 (kind 0x5); "Base_Pointing_SpringRodLength_Fric"
 * at +0x58 (kind 0x5); "Base_Pointing_SpringCamDir_Str" at +0x64 (kind 0x4);
 * "Base_Pointing_SpringCamDir_Range" at +0x68 (kind 0x5); "Base_Pointing_SpringCamDir_Fric" at
 * +0x70 (kind 0x5); "Base_PointingOnCondor_rodLength" at +0x78 (kind 0x4);
 * "Base_PointingOnCondor_baseFov" at +0x7c (kind 0x4); "Base_PointingOnCondor_SpringRodPos_Str" at
 * +0x84 (kind 0x4); "Base_PointingOnCondor_SpringRodPos_Range" at +0x88 (kind 0x5);
 * "Base_PointingOnCondor_SpringRodPos_Fric" at +0x90 (kind 0x5);
 * "Base_PointingOnCondor_SpringRodLength_Str" at +0x9c (kind 0x4);
 * "Base_PointingOnCondor_SpringRodLength_Range" at +0xa0 (kind 0x5);
 * "Base_PointingOnCondor_SpringRodLength_Fric" at +0xa8 (kind 0x5);
 * "Base_PointingOnCondor_SpringCamDir_Str" at +0xb4 (kind 0x4);
 * "Base_PointingOnCondor_SpringCamDir_Range" at +0xb8 (kind 0x5);
 * "Base_PointingOnCondor_SpringCamDir_Fric" at +0xc0 (kind 0x5); "Base_Trigger_rodLength" at +0xc8
 * (kind 0x4); "Base_Trigger_baseFov" at +0xcc (kind 0x4); "Base_Trigger_SpringRodPos_Str" at +0xd4
 * (kind 0x4); "Base_Trigger_SpringRodPos_Range" at +0xd8 (kind 0x5);
 * "Base_Trigger_SpringRodPos_Fric" at +0xe0 (kind 0x5); "Base_Trigger_SpringRodLength_Str" at +0xec
 * (kind 0x4); "Base_Trigger_SpringRodLength_Range" at +0xf0 (kind 0x5);
 * "Base_Trigger_SpringRodLength_Fric" at +0xf8 (kind 0x5); "Base_Trigger_SpringCamDir_Str" at
 * +0x104 (kind 0x4); "Base_Trigger_SpringCamDir_Range" at +0x108 (kind 0x5);
 * "Base_Trigger_SpringCamDir_Fric" at +0x110 (kind 0x5); "Base_TriggerOnCondor_rodLength" at +0x118
 * (kind 0x4); "Base_TriggerOnCondor_baseFov" at +0x11c (kind 0x4);
 * "Base_TriggerOnCondor_SpringRodPos_Str" at +0x124 (kind 0x4);
 * "Base_TriggerOnCondor_SpringRodPos_Range" at +0x128 (kind 0x5);
 * "Base_TriggerOnCondor_SpringRodPos_Fric" at +0x130 (kind 0x5);
 * "Base_TriggerOnCondor_SpringRodLength_Str" at +0x13c (kind 0x4);
 * "Base_TriggerOnCondor_SpringRodLength_Range" at +0x140 (kind 0x5);
 * "Base_TriggerOnCondor_SpringRodLength_Fric" at +0x148 (kind 0x5);
 * "Base_TriggerOnCondor_SpringCamDir_Str" at +0x154 (kind 0x4);
 * "Base_TriggerOnCondor_SpringCamDir_Range" at +0x158 (kind 0x5);
 * "Base_TriggerOnCondor_SpringCamDir_Fric" at +0x160 (kind 0x5); "Zoom_fovOfs" at +0x168 (kind
 * 0x4); "Zoom_waitTimer" at +0x16c (kind 0x4); "Zoom_inTimer" at +0x170 (kind 0x4);
 * "Zoom_stayTimer" at +0x174 (kind 0x4); "Zoom_outTimer" at +0x178 (kind 0x4);
 * "GazeTrico_readyTime" at +0x17c (kind 0x4); "GazeTrico_interpIn" at +0x180 (kind 0x4);
 * "GazeTrico_time" at +0x184 (kind 0x4); "GazeTrico_interpOut" at +0x188 (kind 0x4);
 * "GazeTrico_yawOfsDeg" at +0x18c (kind 0x4); "GazeTrico_addRodLength" at +0x190 (kind 0x4);
 * "ChasePulse_flags" at +0x194 (kind 0x1, on the table chasePulseflagsNames);
 * "ChasePulse_gazeInterpVel" at +0x198 (kind 0x4); "ChasePulse_gazeOfsDist" at +0x19c (kind 0x4);
 * "ChasePulse_gazeOfsYawDeg" at +0x1a0 (kind 0x4); "ChasePulse_gazeRodLength" at +0x1a4 (kind 0x4);
 * "ChasePulse_gazeRodPitchDeg" at +0x1a8 (kind 0x4); "ChasePulse_chaseDelay" at +0x1ac (kind 0x4);
 * "ChasePulse_chaseTime" at +0x1b0 (kind 0x4); "ChasePulse_chaseRodInterp" at +0x1b4 (kind 0x4);
 * "ChasePulse_gazeTime" at +0x1b8 (kind 0x4); "ChasePulse_backTime" at +0x1bc (kind 0x4);
 * "EyeContact_interpIn" at +0x1c0 (kind 0x4); "EyeContact_interpOut" at +0x1c4 (kind 0x4);
 * "EyeContact_yawRangeDeg" at +0x1c8 (kind 0x4); "EyeContact_addRodLength" at +0x1cc (kind 0x4);
 * "EyeContact_pitchMax" at +0x1d0 (kind 0x4); "PulseView_flags" at +0x1e0 (kind 0x1, on the table
 * pulseViewflagsNames); "PulseView_interpIn" at +0x1e4 (kind 0x4); "PulseView_interpOut" at +0x1e8
 * (kind 0x4); "PulseView_keyInputRatio" at +0x1ec (kind 0x4); "PulseView_rodLength" at +0x1f0 (kind
 * 0x5); "PulseView_rodPitchLimit" at +0x1f8 (kind 0x5); "PulseView_ratio" at +0x200 (kind 0x5);
 * "PulseView_range" at +0x208 (kind 0x5); "PulseView_gazeRatio" at +0x210 (kind 0x5);
 * "PulseView_targetRatio" at +0x218 (kind 0x4); "PulseView_gazeLimitAngle" at +0x21c (kind 0x5);
 * "PulseView_invisibleTime" at +0x224 (kind 0x4); "PulseView_invisibleDist" at +0x228 (kind 0x4);
 * "PulseView_lengthWaitTime" at +0x22c (kind 0x4); "PulseView_lengthWaitDist" at +0x230 (kind 0x4);
 * "PulseView_extraShortenLen" at +0x234 (kind 0x4); "PulseView_triggerOfs" at +0x240 (kind 0x7);
 * "PulseView_springRodPos_Str" at +0x254 (kind 0x4); "PulseView_springRodPos_Range" at +0x258 (kind
 * 0x5); "PulseView_springRodPos_Fric" at +0x260 (kind 0x5); "PulseView_springRodLength_Str" at
 * +0x26c (kind 0x4); "PulseView_springRodLength_Range" at +0x270 (kind 0x5);
 * "PulseView_springRodLength_Fric" at +0x278 (kind 0x5); "PulseView_springCamDir_Str" at +0x284
 * (kind 0x4); "PulseView_springCamDir_Range" at +0x288 (kind 0x5); "PulseView_springCamDir_Fric" at
 * +0x290 (kind 0x5); "PulseView_springPosRatio_Str" at +0x29c (kind 0x4);
 * "PulseView_springPosRatio_Range" at +0x2a0 (kind 0x5); "PulseView_springPosRatio_Fric" at +0x2a8
 * (kind 0x5); "PulseView_springTargetPos_Str" at +0x2b4 (kind 0x4);
 * "PulseView_springTargetPos_Range" at +0x2b8 (kind 0x5); "PulseView_springTargetPos_Fric" at
 * +0x2c0 (kind 0x5); "PulseView_springGazePos_Str" at +0x2cc (kind 0x4);
 * "PulseView_springGazePos_Range" at +0x2d0 (kind 0x5); "PulseView_springGazePos_Fric" at +0x2d8
 * (kind 0x5); then the registry's entry (0x6903b3) */
// NONMATCHING: module only: 8705/8708 in the wide mini with leaf_00d0c810.cpp, 42594 bytes as the base: the
// family's post-RA residual (the record's names zero store after `mov r13d, 1`)
void FUN_00685ef0()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0];
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2];
    if (!D_5813f48) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0x4, 0x0, Name("Common_collRadius", false), noTypeName(), 0x24);
        fields.push(field);
        field.set(0x4, 0x0, Name("Base_Pointing_rodLength", false), noTypeName(), 0x28);
        fields.push(field);
        field.set(0x4, 0x0, Name("Base_Pointing_baseFov", false), noTypeName(), 0x2c);
        fields.push(field);
        field.set(0x4, 0x0, Name("Base_Pointing_SpringRodPos_Str", false), noTypeName(), 0x34);
        fields.push(field);
        field.set(0x5, 0x0, Name("Base_Pointing_SpringRodPos_Range", false), noTypeName(), 0x38);
        fields.push(field);
        field.set(0x5, 0x0, Name("Base_Pointing_SpringRodPos_Fric", false), noTypeName(), 0x40);
        fields.push(field);
        field.set(0x4, 0x0, Name("Base_Pointing_SpringRodLength_Str", false), noTypeName(), 0x4c);
        fields.push(field);
        field.set(0x5, 0x0, Name("Base_Pointing_SpringRodLength_Range", false), noTypeName(), 0x50);
        fields.push(field);
        field.set(0x5, 0x0, Name("Base_Pointing_SpringRodLength_Fric", false), noTypeName(), 0x58);
        fields.push(field);
        field.set(0x4, 0x0, Name("Base_Pointing_SpringCamDir_Str", false), noTypeName(), 0x64);
        fields.push(field);
        field.set(0x5, 0x0, Name("Base_Pointing_SpringCamDir_Range", false), noTypeName(), 0x68);
        fields.push(field);
        field.set(0x5, 0x0, Name("Base_Pointing_SpringCamDir_Fric", false), noTypeName(), 0x70);
        fields.push(field);
        field.set(0x4, 0x0, Name("Base_PointingOnCondor_rodLength", false), noTypeName(), 0x78);
        fields.push(field);
        field.set(0x4, 0x0, Name("Base_PointingOnCondor_baseFov", false), noTypeName(), 0x7c);
        fields.push(field);
        field.set(0x4, 0x0, Name("Base_PointingOnCondor_SpringRodPos_Str", false), noTypeName(),
                  0x84);
        fields.push(field);
        field.set(0x5, 0x0, Name("Base_PointingOnCondor_SpringRodPos_Range", false), noTypeName(),
                  0x88);
        fields.push(field);
        field.set(0x5, 0x0, Name("Base_PointingOnCondor_SpringRodPos_Fric", false), noTypeName(),
                  0x90);
        fields.push(field);
        field.set(0x4, 0x0, Name("Base_PointingOnCondor_SpringRodLength_Str", false), noTypeName(),
                  0x9c);
        fields.push(field);
        field.set(0x5, 0x0, Name("Base_PointingOnCondor_SpringRodLength_Range", false),
                  noTypeName(), 0xa0);
        fields.push(field);
        field.set(0x5, 0x0, Name("Base_PointingOnCondor_SpringRodLength_Fric", false), noTypeName(),
                  0xa8);
        fields.push(field);
        field.set(0x4, 0x0, Name("Base_PointingOnCondor_SpringCamDir_Str", false), noTypeName(),
                  0xb4);
        fields.push(field);
        field.set(0x5, 0x0, Name("Base_PointingOnCondor_SpringCamDir_Range", false), noTypeName(),
                  0xb8);
        fields.push(field);
        field.set(0x5, 0x0, Name("Base_PointingOnCondor_SpringCamDir_Fric", false), noTypeName(),
                  0xc0);
        fields.push(field);
        field.set(0x4, 0x0, Name("Base_Trigger_rodLength", false), noTypeName(), 0xc8);
        fields.push(field);
        field.set(0x4, 0x0, Name("Base_Trigger_baseFov", false), noTypeName(), 0xcc);
        fields.push(field);
        field.set(0x4, 0x0, Name("Base_Trigger_SpringRodPos_Str", false), noTypeName(), 0xd4);
        fields.push(field);
        field.set(0x5, 0x0, Name("Base_Trigger_SpringRodPos_Range", false), noTypeName(), 0xd8);
        fields.push(field);
        field.set(0x5, 0x0, Name("Base_Trigger_SpringRodPos_Fric", false), noTypeName(), 0xe0);
        fields.push(field);
        field.set(0x4, 0x0, Name("Base_Trigger_SpringRodLength_Str", false), noTypeName(), 0xec);
        fields.push(field);
        field.set(0x5, 0x0, Name("Base_Trigger_SpringRodLength_Range", false), noTypeName(), 0xf0);
        fields.push(field);
        field.set(0x5, 0x0, Name("Base_Trigger_SpringRodLength_Fric", false), noTypeName(), 0xf8);
        fields.push(field);
        field.set(0x4, 0x0, Name("Base_Trigger_SpringCamDir_Str", false), noTypeName(), 0x104);
        fields.push(field);
        field.set(0x5, 0x0, Name("Base_Trigger_SpringCamDir_Range", false), noTypeName(), 0x108);
        fields.push(field);
        field.set(0x5, 0x0, Name("Base_Trigger_SpringCamDir_Fric", false), noTypeName(), 0x110);
        fields.push(field);
        field.set(0x4, 0x0, Name("Base_TriggerOnCondor_rodLength", false), noTypeName(), 0x118);
        fields.push(field);
        field.set(0x4, 0x0, Name("Base_TriggerOnCondor_baseFov", false), noTypeName(), 0x11c);
        fields.push(field);
        field.set(0x4, 0x0, Name("Base_TriggerOnCondor_SpringRodPos_Str", false), noTypeName(),
                  0x124);
        fields.push(field);
        field.set(0x5, 0x0, Name("Base_TriggerOnCondor_SpringRodPos_Range", false), noTypeName(),
                  0x128);
        fields.push(field);
        field.set(0x5, 0x0, Name("Base_TriggerOnCondor_SpringRodPos_Fric", false), noTypeName(),
                  0x130);
        fields.push(field);
        field.set(0x4, 0x0, Name("Base_TriggerOnCondor_SpringRodLength_Str", false), noTypeName(),
                  0x13c);
        fields.push(field);
        field.set(0x5, 0x0, Name("Base_TriggerOnCondor_SpringRodLength_Range", false), noTypeName(),
                  0x140);
        fields.push(field);
        field.set(0x5, 0x0, Name("Base_TriggerOnCondor_SpringRodLength_Fric", false), noTypeName(),
                  0x148);
        fields.push(field);
        field.set(0x4, 0x0, Name("Base_TriggerOnCondor_SpringCamDir_Str", false), noTypeName(),
                  0x154);
        fields.push(field);
        field.set(0x5, 0x0, Name("Base_TriggerOnCondor_SpringCamDir_Range", false), noTypeName(),
                  0x158);
        fields.push(field);
        field.set(0x5, 0x0, Name("Base_TriggerOnCondor_SpringCamDir_Fric", false), noTypeName(),
                  0x160);
        fields.push(field);
        field.set(0x4, 0x0, Name("Zoom_fovOfs", false), noTypeName(), 0x168);
        fields.push(field);
        field.set(0x4, 0x0, Name("Zoom_waitTimer", false), noTypeName(), 0x16c);
        fields.push(field);
        field.set(0x4, 0x0, Name("Zoom_inTimer", false), noTypeName(), 0x170);
        fields.push(field);
        field.set(0x4, 0x0, Name("Zoom_stayTimer", false), noTypeName(), 0x174);
        fields.push(field);
        field.set(0x4, 0x0, Name("Zoom_outTimer", false), noTypeName(), 0x178);
        fields.push(field);
        field.set(0x4, 0x0, Name("GazeTrico_readyTime", false), noTypeName(), 0x17c);
        fields.push(field);
        field.set(0x4, 0x0, Name("GazeTrico_interpIn", false), noTypeName(), 0x180);
        fields.push(field);
        field.set(0x4, 0x0, Name("GazeTrico_time", false), noTypeName(), 0x184);
        fields.push(field);
        field.set(0x4, 0x0, Name("GazeTrico_interpOut", false), noTypeName(), 0x188);
        fields.push(field);
        field.set(0x4, 0x0, Name("GazeTrico_yawOfsDeg", false), noTypeName(), 0x18c);
        fields.push(field);
        field.set(0x4, 0x0, Name("GazeTrico_addRodLength", false), noTypeName(), 0x190);
        fields.push(field);
        Object016c7020 &chasePulseflagsTable = chasePulseflagsNames05813f60();
        if (chasePulseflagsTable.size() == 0) {
            chasePulseflagsTable.set(Name("FixGazeRodPitch"), 0, 0, 0);
            chasePulseflagsTable.set(Name("GazeMinDistFromTrico"), 1, 0, 0);
        }
        field.setNamed(0x1, 0x0, &chasePulseflagsTable, Name("ChasePulse_flags", false), 0x194);
        fields.push(field);
        field.set(0x4, 0x0, Name("ChasePulse_gazeInterpVel", false), noTypeName(), 0x198);
        fields.push(field);
        field.set(0x4, 0x0, Name("ChasePulse_gazeOfsDist", false), noTypeName(), 0x19c);
        fields.push(field);
        field.set(0x4, 0x0, Name("ChasePulse_gazeOfsYawDeg", false), noTypeName(), 0x1a0);
        fields.push(field);
        field.set(0x4, 0x0, Name("ChasePulse_gazeRodLength", false), noTypeName(), 0x1a4);
        fields.push(field);
        field.set(0x4, 0x0, Name("ChasePulse_gazeRodPitchDeg", false), noTypeName(), 0x1a8);
        fields.push(field);
        field.set(0x4, 0x0, Name("ChasePulse_chaseDelay", false), noTypeName(), 0x1ac);
        fields.push(field);
        field.set(0x4, 0x0, Name("ChasePulse_chaseTime", false), noTypeName(), 0x1b0);
        fields.push(field);
        field.set(0x4, 0x0, Name("ChasePulse_chaseRodInterp", false), noTypeName(), 0x1b4);
        fields.push(field);
        field.set(0x4, 0x0, Name("ChasePulse_gazeTime", false), noTypeName(), 0x1b8);
        fields.push(field);
        field.set(0x4, 0x0, Name("ChasePulse_backTime", false), noTypeName(), 0x1bc);
        fields.push(field);
        field.set(0x4, 0x0, Name("EyeContact_interpIn", false), noTypeName(), 0x1c0);
        fields.push(field);
        field.set(0x4, 0x0, Name("EyeContact_interpOut", false), noTypeName(), 0x1c4);
        fields.push(field);
        field.set(0x4, 0x0, Name("EyeContact_yawRangeDeg", false), noTypeName(), 0x1c8);
        fields.push(field);
        field.set(0x4, 0x0, Name("EyeContact_addRodLength", false), noTypeName(), 0x1cc);
        fields.push(field);
        field.set(0x4, 0x0, Name("EyeContact_pitchMax", false), noTypeName(), 0x1d0);
        fields.push(field);
        Object016c7020 &pulseViewflagsTable = pulseViewflagsNames05814088();
        if (pulseViewflagsTable.size() == 0) {
            pulseViewflagsTable.set(Name("RatioByRodLength"), 0, 0, 0);
            pulseViewflagsTable.set(Name("AvoidCondor"), 1, 0, 0);
        }
        field.setNamed(0x1, 0x0, &pulseViewflagsTable, Name("PulseView_flags", false), 0x1e0);
        fields.push(field);
        field.set(0x4, 0x0, Name("PulseView_interpIn", false), noTypeName(), 0x1e4);
        fields.push(field);
        field.set(0x4, 0x0, Name("PulseView_interpOut", false), noTypeName(), 0x1e8);
        fields.push(field);
        field.set(0x4, 0x0, Name("PulseView_keyInputRatio", false), noTypeName(), 0x1ec);
        fields.push(field);
        field.set(0x5, 0x0, Name("PulseView_rodLength", false), noTypeName(), 0x1f0);
        fields.push(field);
        field.set(0x5, 0x0, Name("PulseView_rodPitchLimit", false), noTypeName(), 0x1f8);
        fields.push(field);
        field.set(0x5, 0x0, Name("PulseView_ratio", false), noTypeName(), 0x200);
        fields.push(field);
        field.set(0x5, 0x0, Name("PulseView_range", false), noTypeName(), 0x208);
        fields.push(field);
        field.set(0x5, 0x0, Name("PulseView_gazeRatio", false), noTypeName(), 0x210);
        fields.push(field);
        field.set(0x4, 0x0, Name("PulseView_targetRatio", false), noTypeName(), 0x218);
        fields.push(field);
        field.set(0x5, 0x0, Name("PulseView_gazeLimitAngle", false), noTypeName(), 0x21c);
        fields.push(field);
        field.set(0x4, 0x0, Name("PulseView_invisibleTime", false), noTypeName(), 0x224);
        fields.push(field);
        field.set(0x4, 0x0, Name("PulseView_invisibleDist", false), noTypeName(), 0x228);
        fields.push(field);
        field.set(0x4, 0x0, Name("PulseView_lengthWaitTime", false), noTypeName(), 0x22c);
        fields.push(field);
        field.set(0x4, 0x0, Name("PulseView_lengthWaitDist", false), noTypeName(), 0x230);
        fields.push(field);
        field.set(0x4, 0x0, Name("PulseView_extraShortenLen", false), noTypeName(), 0x234);
        fields.push(field);
        field.set(0x7, 0x0, Name("PulseView_triggerOfs", false), noTypeName(), 0x240);
        fields.push(field);
        field.set(0x4, 0x0, Name("PulseView_springRodPos_Str", false), noTypeName(), 0x254);
        fields.push(field);
        field.set(0x5, 0x0, Name("PulseView_springRodPos_Range", false), noTypeName(), 0x258);
        fields.push(field);
        field.set(0x5, 0x0, Name("PulseView_springRodPos_Fric", false), noTypeName(), 0x260);
        fields.push(field);
        field.set(0x4, 0x0, Name("PulseView_springRodLength_Str", false), noTypeName(), 0x26c);
        fields.push(field);
        field.set(0x5, 0x0, Name("PulseView_springRodLength_Range", false), noTypeName(), 0x270);
        fields.push(field);
        field.set(0x5, 0x0, Name("PulseView_springRodLength_Fric", false), noTypeName(), 0x278);
        fields.push(field);
        field.set(0x4, 0x0, Name("PulseView_springCamDir_Str", false), noTypeName(), 0x284);
        fields.push(field);
        field.set(0x5, 0x0, Name("PulseView_springCamDir_Range", false), noTypeName(), 0x288);
        fields.push(field);
        field.set(0x5, 0x0, Name("PulseView_springCamDir_Fric", false), noTypeName(), 0x290);
        fields.push(field);
        field.set(0x4, 0x0, Name("PulseView_springPosRatio_Str", false), noTypeName(), 0x29c);
        fields.push(field);
        field.set(0x5, 0x0, Name("PulseView_springPosRatio_Range", false), noTypeName(), 0x2a0);
        fields.push(field);
        field.set(0x5, 0x0, Name("PulseView_springPosRatio_Fric", false), noTypeName(), 0x2a8);
        fields.push(field);
        field.set(0x4, 0x0, Name("PulseView_springTargetPos_Str", false), noTypeName(), 0x2b4);
        fields.push(field);
        field.set(0x5, 0x0, Name("PulseView_springTargetPos_Range", false), noTypeName(), 0x2b8);
        fields.push(field);
        field.set(0x5, 0x0, Name("PulseView_springTargetPos_Fric", false), noTypeName(), 0x2c0);
        fields.push(field);
        field.set(0x4, 0x0, Name("PulseView_springGazePos_Str", false), noTypeName(), 0x2cc);
        fields.push(field);
        field.set(0x5, 0x0, Name("PulseView_springGazePos_Range", false), noTypeName(), 0x2d0);
        fields.push(field);
        field.set(0x5, 0x0, Name("PulseView_springGazePos_Fric", false), noTypeName(), 0x2d8);
        fields.push(field);
        fields.lock.unlock();
        D_5813f48 = FUN_00cbb0e0(D_5945a38, pointingCameraParamName(), D_5949950[0].index, 0x2e0,
                                 &fields, 0x100, FUN_00685d90, FUN_00685ee0, 0, 0);
    }
    D_16dc090 = saved;
}
