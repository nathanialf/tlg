/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_names05949950.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016c72e0.h"
#include "tlg_game_object016cb0c0.h"
#include "tlg_game_object016cea00.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_record002033c0.h"

/* derived names: the creator and the deleter the registration hands the
 * registry (leaf_00af1910.cpp, leaf_00af1a60.cpp),
 * and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_00af1910(void *, const Name &name);
void FUN_00af1a60(Object00cb65f0 *object);

Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, Array05943280<Record002033c0> *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* the registered type of PaAssociationData */
extern Type00503fb0 *D_582fed8;

/* derived names: guarded name statics (0x57fbe80 (guard 0x57fbe78)), each registered with
 * Name's destructor 0x1331800 */
inline const Name &paAssociationDataName() /* derived name */
{
    static Name D_57fbe80("PaAssociationData", false);
    return D_57fbe80;
}

/* derived names: the named values of "pAPlayer", "pACondor", "pASoldier", "pACondorTail", "pAMisc", "pACondorArmor": guarded static tables (0x582fee8, guard 0x582fee0, vtable 0x16cea00; 0x5830050, guard 0x5830048, vtable 0x16cea48; 0x58302a8, guard 0x58302a0, vtable 0x16cea90; 0x5830330, guard 0x5830328, vtable 0x16cb0c0; 0x5830388, guard 0x5830380, vtable 0x16cead8; 0x58303b0, guard 0x58303a8, vtable 0x16c72e0; each registered
 * with its destructor through __cxa_atexit) */
inline Object016cea00 &pAPlayerNames0582fee8() /* derived name */
{
    static Object016cea00 D_582fee8;
    return D_582fee8;
}

inline Object016cea48 &pACondorNames05830050() /* derived name */
{
    static Object016cea48 D_5830050;
    return D_5830050;
}

inline Object016cea90 &pASoldierNames058302a8() /* derived name */
{
    static Object016cea90 D_58302a8;
    return D_58302a8;
}

inline Object016cb0c0 &pACondorTailNames05830330() /* derived name */
{
    static Object016cb0c0 D_5830330;
    return D_5830330;
}

inline Object0138ec40 &pAMiscNames05830388() /* derived name */
{
    static Object0138ec40 D_5830388;
    return D_5830388;
}

inline Object016c72e0 &pACondorArmorNames058303b0() /* derived name */
{
    static Object016c72e0 D_58303b0;
    return D_58303b0;
}

/* derived names: the registration of the class "PaAssociationData" under "Object", the first of the names at 0x5949950 (0x58 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0):its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "PAPlayer" at +0x24 (kind 0x0, flags 0x0, on the table pAPlayerNames); "PAPlayerSub0" at +0x3c (kind 0x0, flags 0x0, on the table pAPlayerNames); "PACondor" at +0x28 (kind 0x0, flags 0x0, on the table pACondorNames); "PACondorSub0" at +0x40 (kind 0x0, flags 0x0, on the table pACondorNames); "PASoldier" at +0x2c (kind 0x0, flags 0x0, on the table pASoldierNames); "PASoldierSub0" at +0x44 (kind 0x0, flags 0x0, on the table pASoldierNames); "PACondorTail" at +0x30 (kind 0x0, flags 0x0, on the table pACondorTailNames); "PACondorTailSub0" at +0x48 (kind 0x0, flags 0x0, on the table pACondorTailNames); "PACondorArmor" at +0x38 (kind 0x0, flags 0x0, on the table pACondorArmorNames); "PACondorArmorSub0" at +0x50 (kind 0x0, flags 0x0, on the table pACondorArmorNames); "PAMisc" at +0x34 (kind 0x0, flags 0x0, on the table pAMiscNames); "PAMiscSub0" at +0x4c (kind 0x0, flags 0x0, on the table pAMiscNames); then the registry's entry (0xaf79f0) */
void FUN_00af1a70()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_582fed8) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        Object016cea00 &pAPlayerTable = pAPlayerNames0582fee8();
        if (pAPlayerTable.size() == 0) {
            pAPlayerTable.add(Name("PAPackage::Player::RESET"), 0);
            pAPlayerTable.add(Name("PAPackage::Player::STAND"), 1);
            pAPlayerTable.add(Name("PAPackage::Player::WALK"), 2);
            pAPlayerTable.add(Name("PAPackage::Player::RUN"), 3);
            pAPlayerTable.add(Name("PAPackage::Player::RUN_STOP"), 4);
            pAPlayerTable.add(Name("PAPackage::Player::JUMP"), 5);
            pAPlayerTable.add(Name("PAPackage::Player::FALL"), 6);
            pAPlayerTable.add(Name("PAPackage::Player::LAND"), 7);
            pAPlayerTable.add(Name("PAPackage::Player::STAND_EDGE"), 8);
            pAPlayerTable.add(Name("PAPackage::Player::HANG_EDGE"), 9);
            pAPlayerTable.add(Name("PAPackage::Player::SQUAT"), 10);
            pAPlayerTable.add(Name("PAPackage::Player::LIFT"), 11);
            pAPlayerTable.add(Name("PAPackage::Player::FALL_LIFT"), 12);
            pAPlayerTable.add(Name("PAPackage::Player::THROW"), 13);
            pAPlayerTable.add(Name("PAPackage::Player::GRAB"), 14);
            pAPlayerTable.add(Name("PAPackage::Player::GESTURE"), 15);
            pAPlayerTable.add(Name("PAPackage::Player::SWITCH"), 16);
            pAPlayerTable.add(Name("PAPackage::Player::CLIMB"), 17);
            pAPlayerTable.add(Name("PAPackage::Player::CLIMB_STAND"), 18);
            pAPlayerTable.add(Name("PAPackage::Player::CHAIN"), 19);
            pAPlayerTable.add(Name("PAPackage::Player::STAND_CHAIN"), 20);
            pAPlayerTable.add(Name("PAPackage::Player::LADDER"), 21);
            pAPlayerTable.add(Name("PAPackage::Player::MOVE_DIFF"), 22);
            pAPlayerTable.add(Name("PAPackage::Player::ON_BEAM"), 23);
            pAPlayerTable.add(Name("PAPackage::Player::ON_CONDOR"), 24);
            pAPlayerTable.add(Name("PAPackage::Player::SWIM"), 25);
            pAPlayerTable.add(Name("PAPackage::Player::SWIM_LIFT"), 26);
            pAPlayerTable.add(Name("PAPackage::Player::STRAFE_WALK"), 27);
            pAPlayerTable.add(Name("PAPackage::Player::STRAFE_RUN"), 28);
            pAPlayerTable.add(Name("PAPackage::Player::CARRY_CHAIN"), 29);
            pAPlayerTable.add(Name("PAPackage::Player::HANG_COLLAR"), 30);
            pAPlayerTable.add(Name("PAPackage::Player::TIRED"), 31);
            pAPlayerTable.add(Name("PAPackage::Player::PULL_SPEAR"), 32);
            pAPlayerTable.add(Name("PAPackage::Player::CAPTURE_BY_SOLDIER"), 33);
            pAPlayerTable.add(Name("PAPackage::Player::DEMO"), 34);
            pAPlayerTable.add(Name("PAPackage::Player::DEMO_MINIMUM_PA"), 35);
            pAPlayerTable.add(Name("PAPackage::Player::DEMO_TRIGGER"), 36);
            pAPlayerTable.add(Name("PAPackage::Player::S_CALL"), 37);
            pAPlayerTable.add(Name("PAPackage::Player::S_INSTRUCTION_READY"), 38);
            pAPlayerTable.add(Name("PAPackage::Player::S_INSTRUCTION"), 39);
            pAPlayerTable.add(Name("PAPackage::Player::S_TRITRIGGER"), 40);
        }
        Object016cea48 &pACondorTable = pACondorNames05830050();
        if (pACondorTable.size() == 0) {
            pACondorTable.add(Name("PAPackage::Condor::RESET"), 0);
            pACondorTable.add(Name("PAPackage::Condor::BOOT"), 1);
            pACondorTable.add(Name("PAPackage::Condor::PA_MINIMUM"), 2);
            pACondorTable.add(Name("PAPackage::Condor::STAND"), 3);
            pACondorTable.add(Name("PAPackage::Condor::WALK"), 4);
            pACondorTable.add(Name("PAPackage::Condor::WALK_TO_STOP"), 5);
            pACondorTable.add(Name("PAPackage::Condor::GALLOP_SLOW"), 6);
            pACondorTable.add(Name("PAPackage::Condor::GALLOP_FAST"), 7);
            pACondorTable.add(Name("PAPackage::Condor::WALK_FORCE_STOP"), 8);
            pACondorTable.add(Name("PAPackage::Condor::BRAKE"), 9);
            pACondorTable.add(Name("PAPackage::Condor::WALK_BACK"), 10);
            pACondorTable.add(Name("PAPackage::Condor::STEP_BACK"), 11);
            pACondorTable.add(Name("PAPackage::Condor::STEP_BACK_TO_STOP"), 12);
            pACondorTable.add(Name("PAPackage::Condor::SLIDE"), 13);
            pACondorTable.add(Name("PAPackage::Condor::TURN_LEFT"), 14);
            pACondorTable.add(Name("PAPackage::Condor::TURN_RIGHT"), 15);
            pACondorTable.add(Name("PAPackage::Condor::SIT"), 16);
            pACondorTable.add(Name("PAPackage::Condor::SIT_SLIDE"), 17);
            pACondorTable.add(Name("PAPackage::Condor::SIT_TURN_LEFT"), 18);
            pACondorTable.add(Name("PAPackage::Condor::SIT_TURN_RIGHT"), 19);
            pACondorTable.add(Name("PAPackage::Condor::RISE"), 20);
            pACondorTable.add(Name("PAPackage::Condor::LIE_DOWN"), 21);
            pACondorTable.add(Name("PAPackage::Condor::SLEEP"), 22);
            pACondorTable.add(Name("PAPackage::Condor::JUMP_SWITCH"), 23);
            pACondorTable.add(Name("PAPackage::Condor::JUMP_STANDBY"), 24);
            pACondorTable.add(Name("PAPackage::Condor::JUMP"), 25);
            pACondorTable.add(Name("PAPackage::Condor::JUMP_BLEND"), 26);
            pACondorTable.add(Name("PAPackage::Condor::JUMP_ERROR"), 27);
            pACondorTable.add(Name("PAPackage::Condor::COLUMN"), 28);
            pACondorTable.add(Name("PAPackage::Condor::COLUMN_TURN_LEFT"), 29);
            pACondorTable.add(Name("PAPackage::Condor::COLUMN_TURN_RIGHT"), 30);
            pACondorTable.add(Name("PAPackage::Condor::INTEREST_ACTION"), 31);
            pACondorTable.add(Name("PAPackage::Condor::INTEREST_ACTION_EXTEND_Y"), 32);
            pACondorTable.add(Name("PAPackage::Condor::ATTACK"), 33);
            pACondorTable.add(Name("PAPackage::Condor::TOUCH"), 34);
            pACondorTable.add(Name("PAPackage::Condor::PEEP"), 35);
            pACondorTable.add(Name("PAPackage::Condor::PLAYER_CARE"), 36);
            pACondorTable.add(Name("PAPackage::Condor::IN_TUNNEL"), 37);
            pACondorTable.add(Name("PAPackage::Condor::SMELL"), 38);
            pACondorTable.add(Name("PAPackage::Condor::DEMO"), 39);
            pACondorTable.add(Name("PAPackage::Condor::DEMO_GAZE"), 40);
            pACondorTable.add(Name("PAPackage::Condor::DEMO_SLEEP"), 41);
            pACondorTable.add(Name("PAPackage::Condor::DEMO_TO_GAME"), 42);
            pACondorTable.add(Name("PAPackage::Condor::CUTSCENE"), 43);
            pACondorTable.add(Name("PAPackage::Condor::STAFF_ROLL"), 44);
            pACondorTable.add(Name("PAPackage::Condor::SWIM_STAND"), 45);
            pACondorTable.add(Name("PAPackage::Condor::SWIM_SLIDE"), 46);
            pACondorTable.add(Name("PAPackage::Condor::SWIM_TURN_LEFT"), 47);
            pACondorTable.add(Name("PAPackage::Condor::SWIM_TURN_RIGHT"), 48);
            pACondorTable.add(Name("PAPackage::Condor::SWIM_ACTION"), 49);
            pACondorTable.add(Name("PAPackage::Condor::SWIM_IN_OUT"), 50);
            pACondorTable.add(Name("PAPackage::Condor::SWIM_TO_DEMO"), 51);
            pACondorTable.add(Name("PAPackage::Condor::P_WING_OFF"), 52);
            pACondorTable.add(Name("PAPackage::Condor::E_DISABLE_GAZE"), 53);
            pACondorTable.add(Name("PAPackage::Condor::E_FACE_CANCEL"), 54);
            pACondorTable.add(Name("PAPackage::Condor::E_CHEEK"), 55);
            pACondorTable.add(Name("PAPackage::Condor::E_SMELL"), 56);
            pACondorTable.add(Name("PAPackage::Condor::E_EAT"), 57);
            pACondorTable.add(Name("PAPackage::Condor::E_EAT_RECEIVE"), 58);
            pACondorTable.add(Name("PAPackage::Condor::E_HOLDING"), 59);
            pACondorTable.add(Name("PAPackage::Condor::E_PLAYER_CATCH"), 60);
            pACondorTable.add(Name("PAPackage::Condor::E_PLAYER_CARE"), 61);
            pACondorTable.add(Name("PAPackage::Condor::E_EXCITE"), 62);
            pACondorTable.add(Name("PAPackage::Condor::ECDR_LW_RESET"), 63);
            pACondorTable.add(Name("PAPackage::Condor::ECDR_LW_BOOT"), 64);
            pACondorTable.add(Name("PAPackage::Condor::ECDR_LW_STAND"), 65);
            pACondorTable.add(Name("PAPackage::Condor::ECDR_LW_SLIDE"), 66);
            pACondorTable.add(Name("PAPackage::Condor::ECDR_LW_INTEREST_ACTION"), 67);
            pACondorTable.add(Name("PAPackage::Condor::ECDR_LW_GLIDE"), 68);
            pACondorTable.add(Name("PAPackage::Condor::ECDR_LW_DEMO"), 69);
            pACondorTable.add(Name("PAPackage::Condor::ECDR_LW_DEMO_CONTACT"), 70);
        }
        Object016cea90 &pASoldierTable = pASoldierNames058302a8();
        if (pASoldierTable.size() == 0) {
            pASoldierTable.add(Name("PAPackage::Soldier::RESET"), 0);
            pASoldierTable.add(Name("PAPackage::Soldier::STAND"), 1);
            pASoldierTable.add(Name("PAPackage::Soldier::WALK"), 2);
            pASoldierTable.add(Name("PAPackage::Soldier::RUN"), 3);
            pASoldierTable.add(Name("PAPackage::Soldier::FALL"), 4);
            pASoldierTable.add(Name("PAPackage::Soldier::LAND"), 5);
            pASoldierTable.add(Name("PAPackage::Soldier::SPEAR_THRUST"), 6);
            pASoldierTable.add(Name("PAPackage::Soldier::SPEAR_THROW"), 7);
            pASoldierTable.add(Name("PAPackage::Soldier::LIFT"), 8);
            pASoldierTable.add(Name("PAPackage::Soldier::FALL_LIFT"), 9);
            pASoldierTable.add(Name("PAPackage::Soldier::CAPTURE"), 10);
            pASoldierTable.add(Name("PAPackage::Soldier::READY_SHIELD"), 11);
            pASoldierTable.add(Name("PAPackage::Soldier::CAPTURE_BY_CONDOR"), 12);
        }
        Object016cb0c0 &pACondorTailTable = pACondorTailNames05830330();
        if (pACondorTailTable.size() == 0) {
            pACondorTailTable.add(Name("PAPackage::CondorTail::RESET"), 0);
            pACondorTailTable.add(Name("PAPackage::CondorTail::BOOT"), 1);
            pACondorTailTable.add(Name("PAPackage::CondorTail::DEFAULT"), 2);
            pACondorTailTable.add(Name("PAPackage::CondorTail::HANG"), 3);
            pACondorTailTable.add(Name("PAPackage::CondorTail::PULSE_LIFT"), 4);
            pACondorTailTable.add(Name("PAPackage::CondorTail::PULSE_AIM"), 5);
            pACondorTailTable.add(Name("PAPackage::CondorTail::PULSE_LOWER"), 6);
        }
        Object0138ec40 &pAMiscTable = pAMiscNames05830388();
        if (pAMiscTable.size() == 0)
            pAMiscTable.add(Name("PAPackage::Misc::RESET"), 0);
        Object016c72e0 &pACondorArmorTable = pACondorArmorNames058303b0();
        if (pACondorArmorTable.size() == 0) {
            pACondorArmorTable.add(Name("PAPackage::CondorArmor::RESET"), 0);
            pACondorArmorTable.add(Name("PAPackage::CondorArmor::PROSSESSION_OFF"), 1);
        }
        field.setNamed(0x0, 0x0, &pAPlayerTable, Name("PAPlayer", false), 0x24);
        fields.push(field);
        field.setNamed(0x0, 0x0, &pAPlayerTable, Name("PAPlayerSub0", false), 0x3c);
        fields.push(field);
        field.setNamed(0x0, 0x0, &pACondorTable, Name("PACondor", false), 0x28);
        fields.push(field);
        field.setNamed(0x0, 0x0, &pACondorTable, Name("PACondorSub0", false), 0x40);
        fields.push(field);
        field.setNamed(0x0, 0x0, &pASoldierTable, Name("PASoldier", false), 0x2c);
        fields.push(field);
        field.setNamed(0x0, 0x0, &pASoldierTable, Name("PASoldierSub0", false), 0x44);
        fields.push(field);
        field.setNamed(0x0, 0x0, &pACondorTailTable, Name("PACondorTail", false), 0x30);
        fields.push(field);
        field.setNamed(0x0, 0x0, &pACondorTailTable, Name("PACondorTailSub0", false), 0x48);
        fields.push(field);
        field.setNamed(0x0, 0x0, &pACondorArmorTable, Name("PACondorArmor", false), 0x38);
        fields.push(field);
        field.setNamed(0x0, 0x0, &pACondorArmorTable, Name("PACondorArmorSub0", false), 0x50);
        fields.push(field);
        field.setNamed(0x0, 0x0, &pAMiscTable, Name("PAMisc", false), 0x34);
        fields.push(field);
        field.setNamed(0x0, 0x0, &pAMiscTable, Name("PAMiscSub0", false), 0x4c);
        fields.push(field);
        fields.lock.unlock();
        D_582fed8 = FUN_00cbb0e0(D_5945a38, paAssociationDataName(), D_5949950[0].index, 0x58,
                                 &fields, 0x100, FUN_00af1910, FUN_00af1a60, 0, 0);
    }
    D_16dc090 = saved;
}
