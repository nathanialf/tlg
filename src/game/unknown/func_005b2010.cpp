/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_name.h"
#include "tlg_game_value016cb108.h"
#include "tlg_game_vector.h"

/* derived names: FUN_005b2010 is this file's static initializer. It builds
 * the vector constants of tlg_game_vector.h into the file's own copies
 * (config/header_statics.base.txt), two names, each registered with Name's
 * destructor (0x1331800), then the 434 entries of the 41 name tables that
 * Object016abb00's constructor (leaf_005b14b0.cpp) hands to its base: the
 * values the boy's running banks (S32 flags of other parameters) and the
 * object's own members, by their offsets, are compared with. An entry's
 * description is made of its name, its source and its kind the same way in
 * all of them, so the entries are written by macros, one for each of the
 * five combinations used. */

/* derived names: an entry on another parameter's active flag */
#define INTERFACE_S32(name, value)                                                                 \
    {0, VALUE_S32, SOURCE_INTERFACE, {0, name}, 0, value, "sif: " name ".actvflag (S32)"}

/* derived names: an entry on the object's member at an offset */
#define VARIABLE_S32(name, offset, value)                                                          \
    {0, VALUE_S32, SOURCE_VARIABLE, {0, name}, offset, value, "var: " name " (S32)"}
#define VARIABLE_F32(name, offset, value)                                                          \
    {0, VALUE_F32, SOURCE_VARIABLE, {0, name}, offset, value, "var: " name " (F32)"}
#define VARIABLE_BOOL(name, offset, value)                                                         \
    {0, VALUE_BOOL, SOURCE_VARIABLE, {0, name}, offset, value, "var: " name " (Bool)"}
#define VARIABLE_VECTOR4(name, offset)                                                             \
    {0,      VALUE_VECTOR4,   SOURCE_VARIABLE,          {0, name},                                 \
     offset, Value016cb108(), "var: " name " (Vector4)"}

Name D_57fd630("Interest", false);
Name D_57fd634("Pulse_Triger", false);

static NameEntry016cb108 D_57fd640[132] = {
    INTERFACE_S32("boyA_runBank", 0),
    INTERFACE_S32("boyA_procPose", 0),
    INTERFACE_S32("boyA_slopeStand", 0),
    INTERFACE_S32("boyA_gaze", 0),
    INTERFACE_S32("boyA_jiggle", 0),
    INTERFACE_S32("boyA_pointingCam", 0),
    INTERFACE_S32("boyA_lift", 0),
    INTERFACE_S32("boyA_grab", 0),
    INTERFACE_S32("boyA_homingHand", 0),
    INTERFACE_S32("boyA_hang", 0),
    INTERFACE_S32("boyA_hangEdge", 0),
    INTERFACE_S32("boyA_choice", 0),
    INTERFACE_S32("boyA_revisePose", 0),
    INTERFACE_S32("boyA_touchWall", 0),
    INTERFACE_S32("boyA_whiteBoard", 1),
    INTERFACE_S32("boyA_jointMiddle", 1),
    INTERFACE_S32("boyA_indicatorAnimFing", 1),
    VARIABLE_S32("mot_type", 0x19c, 0),
    VARIABLE_S32("partial_mot_type", 0x1a4, 0),
    VARIABLE_F32("common.homingHandSubRatio", 0x1604, 0.0f),
    VARIABLE_F32("predictHand.handPosLf[0]", 0x19c0, 0.0f),
    VARIABLE_F32("predictHand.handPosLf[1]", 0x19c4, 0.0f),
    VARIABLE_F32("predictHand.handPosLf[2]", 0x19c8, 0.0f),
    VARIABLE_F32("predictHand.handPosRt[0]", 0x1a60, 0.0f),
    VARIABLE_F32("predictHand.handPosRt[1]", 0x1a64, 0.0f),
    VARIABLE_F32("predictHand.handPosRt[2]", 0x1a68, 0.0f),
    VARIABLE_F32("predictHand.handQuatLf[0]", 0x1b00, 0.0f),
    VARIABLE_F32("predictHand.handQuatLf[1]", 0x1b04, 0.0f),
    VARIABLE_F32("predictHand.handQuatLf[2]", 0x1b08, 0.0f),
    VARIABLE_F32("predictHand.handQuatLf[3]", 0x1b0c, 0.0f),
    VARIABLE_F32("predictHand.handQuatRt[0]", 0x1bd0, 0.0f),
    VARIABLE_F32("predictHand.handQuatRt[1]", 0x1bd4, 0.0f),
    VARIABLE_F32("predictHand.handQuatRt[2]", 0x1bd8, 0.0f),
    VARIABLE_F32("predictHand.handQuatRt[3]", 0x1bdc, 0.0f),
    VARIABLE_BOOL("common.io_slopeStand.disable_after_proc_flag", 0x1d4, false),
    VARIABLE_F32("common.io_slopeStand.influence_T", 0x1d8, 1.0f),
    VARIABLE_F32("common.io_slopeStand.influence_L", 0x210, 1.0f),
    VARIABLE_F32("common.io_slopeStand.influence_R", 0x248, 1.0f),
    VARIABLE_F32("common.lift.influenceItemControl", 0x720, 0.0f),
    VARIABLE_F32("common.lift.posControl", 0x758, 0.0f),
    VARIABLE_F32("common.lift.vecControl[0]", 0x790, 0.0f),
    VARIABLE_F32("common.lift.vecControl[1]", 0x794, 0.0f),
    VARIABLE_F32("common.lift.vecControl[2]", 0x798, 0.0f),
    VARIABLE_F32("common.lift.rotControl", 0x830, 0.0f),
    VARIABLE_F32("common.lift.slideR", 0x868, 0.0f),
    VARIABLE_F32("common.lift.slideL", 0x8a0, 0.0f),
    VARIABLE_F32("common.lift.attachOffsetRatio", 0x8d8, 0.0f),
    VARIABLE_F32("hangEdge.influenceRt", 0x1778, 0.0f),
    VARIABLE_F32("hangEdge.influenceLf", 0x1740, 0.0f),
    VARIABLE_F32("hangEdge.relayRt", 0x17e8, 0.0f),
    VARIABLE_F32("hangEdge.relayLf", 0x17b0, 0.0f),
    VARIABLE_F32("pointingCam.influence", 0x1860, 0.0f),
    VARIABLE_F32("pointingCam.influenceReady", 0x1898, 0.0f),
    VARIABLE_S32("pointingCam.paramSetType", 0x18d0, 0),
    VARIABLE_F32("common.gaze.influenceHead", 0x280, 1.0f),
    VARIABLE_F32("common.gaze.influenceBody", 0x2b8, 1.0f),
    VARIABLE_F32("common.gaze.influenceEye", 0x2f0, 1.0f),
    VARIABLE_F32("common.gaze.gazeSpeed", 0x4e8, 1.0f),
    VARIABLE_F32("common.gaze.yawCancel", 0x638, 0.0f),
    VARIABLE_F32("common.gaze.modRoot", 0x328, 1.0f),
    VARIABLE_F32("common.gaze.modSpine", 0x360, 1.0f),
    VARIABLE_F32("common.gaze.modSpine1", 0x398, 1.0f),
    VARIABLE_F32("common.gaze.modSpine2", 0x3d0, 1.0f),
    VARIABLE_F32("common.gaze.modSpine3", 0x408, 1.0f),
    VARIABLE_F32("common.gaze.modShoulder_Rt", 0x440, 1.0f),
    VARIABLE_F32("common.gaze.modShoulder_Lf", 0x478, 1.0f),
    VARIABLE_F32("common.gaze.modNeck", 0x4b0, 1.0f),
    VARIABLE_BOOL("common.gaze.outSideControlEnable", 0x670, false),
    VARIABLE_F32("common.gaze.outSideControlPos[0]", 0x680, 0.0f),
    VARIABLE_F32("common.gaze.outSideControlPos[1]", 0x684, 0.0f),
    VARIABLE_F32("common.gaze.outSideControlPos[2]", 0x688, 0.0f),
    VARIABLE_BOOL("common.gaze.forceVisible", 0x694, false),
    VARIABLE_BOOL("common.gaze.forceActive", 0x698, false),
    VARIABLE_VECTOR4("common.gaze.forceGazePos", 0x6a0),
    VARIABLE_F32("common.gaze.fixHandRt", 0x520, 0.0f),
    VARIABLE_F32("common.gaze.fixHandLf", 0x558, 0.0f),
    VARIABLE_F32("common.gaze.fixFootRt", 0x590, 1.0f),
    VARIABLE_F32("common.gaze.fixFootLf", 0x5c8, 1.0f),
    VARIABLE_S32("common.choice.id", 0x1600, 0),
    VARIABLE_F32("common.revisePose.triggerAdjust", 0x14b8, 1.0f),
    VARIABLE_F32("common.homingHand.influenceRt", 0x910, 0.0f),
    VARIABLE_F32("common.homingHand.influenceLf", 0x948, 0.0f),
    VARIABLE_F32("common.homingHand.influenceFootRt", 0x980, 0.0f),
    VARIABLE_F32("common.homingHand.influenceFootLf", 0x9b8, 0.0f),
    VARIABLE_F32("common.homingHand.restoreHead", 0xe40, 0.5f),
    VARIABLE_F32("common.homingHand.lowerBody", 0x9f0, 0.0f),
    VARIABLE_F32("common.homingHand.stoop", 0xa28, 0.0f),
    VARIABLE_F32("common.homingHand.spineTwist", 0xb30, 1.0f),
    VARIABLE_F32("common.homingHand.spineRoll", 0xb68, 1.0f),
    VARIABLE_F32("common.homingHand.spinePitch", 0xba0, 1.0f),
    VARIABLE_F32("common.homingHand.adjustRoot", 0xbd8, 0.0f),
    VARIABLE_F32("common.homingHand.adjustRootVertical", 0xc10, 0.0f),
    VARIABLE_F32("common.homingHand.bodySlide", 0xc48, 0.0f),
    VARIABLE_F32("common.homingHand.wristModifyRt", 0xc80, 0.0f),
    VARIABLE_F32("common.homingHand.wristModifyLf", 0xcb8, 0.0f),
    VARIABLE_F32("common.homingHand.shoulderRt", 0xcf0, 1.0f),
    VARIABLE_F32("common.homingHand.shoulderLf", 0xd28, 1.0f),
    VARIABLE_F32("common.homingHand.spineIK", 0xd60, 0.0f),
    VARIABLE_F32("common.homingHand.stretch", 0xd98, 0.0f),
    VARIABLE_F32("common.homingHand.handRt", 0xdd0, 1.0f),
    VARIABLE_F32("common.homingHand.handLf", 0xe08, 1.0f),
    VARIABLE_F32("common.homingHand.restoreHead", 0xe40, 0.5f),
    VARIABLE_F32("common.homingHand.detach[0]", 0xa60, 0.0f),
    VARIABLE_F32("common.homingHand.detach[1]", 0xa64, 0.0f),
    VARIABLE_F32("common.homingHand.detach[2]", 0xa68, 0.0f),
    VARIABLE_F32("common.homingHand.detach[3]", 0xa6c, 0.0f),
    VARIABLE_F32("common.homingHandSub.influenceRt", 0xee0, 0.0f),
    VARIABLE_F32("common.homingHandSub.influenceLf", 0xf18, 0.0f),
    VARIABLE_F32("common.homingHandSub.influenceFootRt", 0xf50, 0.0f),
    VARIABLE_F32("common.homingHandSub.influenceFootLf", 0xf88, 0.0f),
    VARIABLE_F32("common.homingHandSub.restoreHead", 0x1410, 0.5f),
    VARIABLE_F32("common.homingHandSub.lowerBody", 0xfc0, 0.0f),
    VARIABLE_F32("common.homingHandSub.stoop", 0xff8, 0.0f),
    VARIABLE_F32("common.homingHandSub.spineTwist", 0x1100, 1.0f),
    VARIABLE_F32("common.homingHandSub.spineRoll", 0x1138, 1.0f),
    VARIABLE_F32("common.homingHandSub.spinePitch", 0x1170, 1.0f),
    VARIABLE_F32("common.homingHandSub.adjustRoot", 0x11a8, 0.0f),
    VARIABLE_F32("common.homingHandSub.adjustRootVertical", 0x11e0, 0.0f),
    VARIABLE_F32("common.homingHandSub.bodySlide", 0x1218, 0.0f),
    VARIABLE_F32("common.homingHandSub.wristModifyRt", 0x1250, 0.0f),
    VARIABLE_F32("common.homingHandSub.wristModifyLf", 0x1288, 0.0f),
    VARIABLE_F32("common.homingHandSub.shoulderRt", 0x12c0, 1.0f),
    VARIABLE_F32("common.homingHandSub.shoulderLf", 0x12f8, 1.0f),
    VARIABLE_F32("common.homingHandSub.spineIK", 0x1330, 0.0f),
    VARIABLE_F32("common.homingHandSub.stretch", 0x1368, 0.0f),
    VARIABLE_F32("common.homingHandSub.handRt", 0x13a0, 1.0f),
    VARIABLE_F32("common.homingHandSub.handLf", 0x13d8, 1.0f),
    VARIABLE_F32("common.homingHandSub.restoreHead", 0x1410, 0.5f),
    VARIABLE_F32("common.homingHandSub.detach[0]", 0x1030, 0.0f),
    VARIABLE_F32("common.homingHandSub.detach[1]", 0x1034, 0.0f),
    VARIABLE_F32("common.homingHandSub.detach[2]", 0x1038, 0.0f),
    VARIABLE_F32("common.homingHandSub.detach[3]", 0x103c, 0.0f),
};

static NameEntry016cb108 D_5801000[8] = {
    INTERFACE_S32("boyA_slopeStand", 1),        INTERFACE_S32("boyA_gaze", 1),
    INTERFACE_S32("boyA_touchWall", 1),         INTERFACE_S32("boyA_choice", 2),
    INTERFACE_S32("boyA_homingHand", 2),        INTERFACE_S32("boyA_revisePose", 1),
    INTERFACE_S32("boyA_indicatorAnimFing", 1), VARIABLE_S32("mot_type", 0x19c, 1),
};

static NameEntry016cb108 D_5801380[8] = {
    INTERFACE_S32("boyA_slopeStand", 1),        INTERFACE_S32("boyA_gaze", 1),
    INTERFACE_S32("boyA_touchWall", 1),         INTERFACE_S32("boyA_choice", 2),
    INTERFACE_S32("boyA_homingHand", 2),        INTERFACE_S32("boyA_revisePose", 1),
    INTERFACE_S32("boyA_indicatorAnimFing", 1), VARIABLE_S32("mot_type", 0x19c, 2),
};

static NameEntry016cb108 D_5801700[7] = {
    INTERFACE_S32("boyA_slopeStand", 1), INTERFACE_S32("boyA_gaze", 1),
    INTERFACE_S32("boyA_runBank", 1),    INTERFACE_S32("boyA_choice", 2),
    INTERFACE_S32("boyA_homingHand", 2), INTERFACE_S32("boyA_revisePose", 1),
    VARIABLE_S32("mot_type", 0x19c, 3),
};

static NameEntry016cb108 D_5801a10[8] = {
    INTERFACE_S32("boyA_slopeStand", 1),        INTERFACE_S32("boyA_gaze", 1),
    INTERFACE_S32("boyA_touchWall", 1),         INTERFACE_S32("boyA_choice", 2),
    INTERFACE_S32("boyA_homingHand", 2),        INTERFACE_S32("boyA_revisePose", 1),
    INTERFACE_S32("boyA_indicatorAnimFing", 1), VARIABLE_S32("mot_type", 0x19c, 4),
};

static NameEntry016cb108 D_5801d90[6] = {
    INTERFACE_S32("boyA_gaze", 2),       INTERFACE_S32("boyA_choice", 2),
    INTERFACE_S32("boyA_homingHand", 2), INTERFACE_S32("boyA_revisePose", 1),
    INTERFACE_S32("boyA_slopeStand", 1), VARIABLE_S32("mot_type", 0x19c, 7),
};

static NameEntry016cb108 D_5802030[5] = {
    INTERFACE_S32("boyA_gaze", 2),       INTERFACE_S32("boyA_choice", 2),
    INTERFACE_S32("boyA_homingHand", 2), INTERFACE_S32("boyA_revisePose", 1),
    VARIABLE_S32("mot_type", 0x19c, 8),
};

static NameEntry016cb108 D_5802260[8] = {
    INTERFACE_S32("boyA_slopeStand", 1),        INTERFACE_S32("boyA_gaze", 1),
    INTERFACE_S32("boyA_touchWall", 1),         INTERFACE_S32("boyA_choice", 2),
    INTERFACE_S32("boyA_homingHand", 2),        INTERFACE_S32("boyA_revisePose", 1),
    INTERFACE_S32("boyA_indicatorAnimFing", 1), VARIABLE_S32("mot_type", 0x19c, 9),
};

static NameEntry016cb108 D_58025e0[10] = {
    INTERFACE_S32("boyA_slopeStand", 1),
    INTERFACE_S32("boyA_gaze", 1),
    INTERFACE_S32("boyA_touchWall", 1),
    INTERFACE_S32("boyA_choice", 2),
    INTERFACE_S32("boyA_homingHand", 2),
    INTERFACE_S32("boyA_revisePose", 1),
    INTERFACE_S32("boyA_indicatorAnimFing", 1),
    VARIABLE_S32("mot_type", 0x19c, 10),
    VARIABLE_F32("common.gaze.influenceHead", 0x280, 0.0f),
    VARIABLE_F32("common.gaze.influenceBody", 0x2b8, 0.0f),
};

static NameEntry016cb108 D_5802a40[5] = {
    INTERFACE_S32("boyA_hangEdge", 1),   INTERFACE_S32("boyA_homingHand", 2),
    INTERFACE_S32("boyA_revisePose", 1), INTERFACE_S32("boyA_jiggle", 1),
    VARIABLE_S32("mot_type", 0x19c, 11),
};

static NameEntry016cb108 D_5802c70[11] = {
    INTERFACE_S32("boyA_slopeStand", 1),
    INTERFACE_S32("boyA_gaze", 1),
    INTERFACE_S32("boyA_choice", 2),
    INTERFACE_S32("boyA_homingHand", 2),
    INTERFACE_S32("boyA_revisePose", 1),
    INTERFACE_S32("boyA_indicatorAnimFing", 1),
    INTERFACE_S32("boyA_touchWall", 1),
    VARIABLE_S32("mot_type", 0x19c, 6),
    VARIABLE_F32("common.gaze.influenceHead", 0x280, 1.0f),
    VARIABLE_F32("common.gaze.influenceBody", 0x2b8, 0.5f),
    VARIABLE_F32("common.gaze.modNeck", 0x4b0, 0.2f),
};

static NameEntry016cb108 D_5803140[12] = {
    INTERFACE_S32("boyA_slopeStand", 1),
    INTERFACE_S32("boyA_gaze", 1),
    INTERFACE_S32("boyA_choice", 2),
    INTERFACE_S32("boyA_homingHand", 2),
    INTERFACE_S32("boyA_revisePose", 1),
    INTERFACE_S32("boyA_indicatorAnimFing", 1),
    INTERFACE_S32("boyA_lift", 1),
    VARIABLE_S32("mot_type", 0x19c, 13),
    VARIABLE_F32("common.homingHand.influenceRt", 0x910, 0.0f),
    VARIABLE_F32("common.homingHand.influenceLf", 0x948, 0.0f),
    VARIABLE_F32("common.gaze.influenceHead", 0x280, 0.5f),
    VARIABLE_F32("common.gaze.influenceBody", 0x2b8, 0.0f),
};

static NameEntry016cb108 D_5803680[10] = {
    INTERFACE_S32("boyA_gaze", 2),
    INTERFACE_S32("boyA_choice", 2),
    INTERFACE_S32("boyA_homingHand", 2),
    INTERFACE_S32("boyA_revisePose", 1),
    INTERFACE_S32("boyA_lift", 1),
    VARIABLE_S32("mot_type", 0x19c, 13),
    VARIABLE_F32("common.homingHand.influenceRt", 0x910, 0.0f),
    VARIABLE_F32("common.homingHand.influenceLf", 0x948, 0.0f),
    VARIABLE_F32("common.gaze.influenceHead", 0x280, 0.5f),
    VARIABLE_F32("common.gaze.influenceBody", 0x2b8, 0.0f),
};

static NameEntry016cb108 D_5803ae0[11] = {
    INTERFACE_S32("boyA_slopeStand", 1), INTERFACE_S32("boyA_gaze", 1),
    INTERFACE_S32("boyA_choice", 2),     INTERFACE_S32("boyA_homingHand", 2),
    INTERFACE_S32("boyA_revisePose", 1), INTERFACE_S32("boyA_indicatorAnimFing", 1),
    INTERFACE_S32("boyA_gaze", 0),       INTERFACE_S32("boyA_hang", 1),
    INTERFACE_S32("boyA_homingHand", 2), INTERFACE_S32("boyA_slopeStand", 0),
    VARIABLE_S32("mot_type", 0x19c, 17),
};

static NameEntry016cb108 D_5803fb0[10] = {
    INTERFACE_S32("boyA_slopeStand", 1), INTERFACE_S32("boyA_gaze", 1),
    INTERFACE_S32("boyA_choice", 2),     INTERFACE_S32("boyA_homingHand", 2),
    INTERFACE_S32("boyA_revisePose", 1), INTERFACE_S32("boyA_indicatorAnimFing", 1),
    INTERFACE_S32("boyA_gaze", 0),       INTERFACE_S32("boyA_hang", 1),
    INTERFACE_S32("boyA_homingHand", 2), VARIABLE_S32("mot_type", 0x19c, 18),
};

static NameEntry016cb108 D_5804410[13] = {
    INTERFACE_S32("boyA_slopeStand", 1),
    INTERFACE_S32("boyA_gaze", 1),
    INTERFACE_S32("boyA_choice", 2),
    INTERFACE_S32("boyA_homingHand", 2),
    INTERFACE_S32("boyA_revisePose", 1),
    INTERFACE_S32("boyA_indicatorAnimFing", 1),
    INTERFACE_S32("boyA_lift", 1),
    VARIABLE_S32("mot_type", 0x19c, 14),
    VARIABLE_F32("common.gaze.modSpine", 0x360, 9.0f),
    VARIABLE_F32("common.gaze.modSpine1", 0x398, 0.7f),
    VARIABLE_F32("common.gaze.modSpine2", 0x3d0, 0.8f),
    VARIABLE_F32("common.gaze.modSpine3", 0x408, 0.9f),
    VARIABLE_F32("common.gaze.modNeck", 0x4b0, 0.9f),
};

static NameEntry016cb108 D_58049c0[9] = {
    INTERFACE_S32("boyA_slopeStand", 1), INTERFACE_S32("boyA_gaze", 1),
    INTERFACE_S32("boyA_choice", 2),     INTERFACE_S32("boyA_homingHand", 2),
    INTERFACE_S32("boyA_revisePose", 1), INTERFACE_S32("boyA_indicatorAnimFing", 1),
    INTERFACE_S32("boyA_grab", 1),       INTERFACE_S32("boyA_gaze", 0),
    VARIABLE_S32("mot_type", 0x19c, 28),
};

static NameEntry016cb108 D_5804db0[8] = {
    INTERFACE_S32("boyA_slopeStand", 1), INTERFACE_S32("boyA_gaze", 1),
    INTERFACE_S32("boyA_choice", 2),     INTERFACE_S32("boyA_homingHand", 2),
    INTERFACE_S32("boyA_revisePose", 1), INTERFACE_S32("boyA_indicatorAnimFing", 1),
    INTERFACE_S32("boyA_grab", 1),       VARIABLE_S32("mot_type", 0x19c, 15),
};

static NameEntry016cb108 D_5805130[9] = {
    INTERFACE_S32("boyA_slopeStand", 1),  INTERFACE_S32("boyA_gaze", 1),
    INTERFACE_S32("boyA_choice", 2),      INTERFACE_S32("boyA_homingHand", 2),
    INTERFACE_S32("boyA_revisePose", 1),  INTERFACE_S32("boyA_indicatorAnimFing", 1),
    INTERFACE_S32("boyA_pointingCam", 1), INTERFACE_S32("boyA_gaze", 1),
    VARIABLE_S32("mot_type", 0x19c, 16),
};

static NameEntry016cb108 D_5805520[11] = {
    INTERFACE_S32("boyA_slopeStand", 1), INTERFACE_S32("boyA_gaze", 1),
    INTERFACE_S32("boyA_choice", 2),     INTERFACE_S32("boyA_homingHand", 2),
    INTERFACE_S32("boyA_revisePose", 1), INTERFACE_S32("boyA_indicatorAnimFing", 1),
    INTERFACE_S32("boyA_hang", 1),       INTERFACE_S32("boyA_slopeStand", 0),
    INTERFACE_S32("boyA_gaze", 0),       INTERFACE_S32("boyA_lift", 1),
    VARIABLE_S32("mot_type", 0x19c, 31),
};

static NameEntry016cb108 D_58059f0[3] = {
    INTERFACE_S32("boyA_pointingCam", 1),
    INTERFACE_S32("boyA_gaze", 1),
    VARIABLE_S32("partial_mot_type", 0x1a4, 1),
};

static NameEntry016cb108 D_5805b40[3] = {
    INTERFACE_S32("boyA_pointingCam", 1),
    INTERFACE_S32("boyA_gaze", 1),
    VARIABLE_S32("partial_mot_type", 0x1a4, 2),
};

static NameEntry016cb108 D_5805c90[2] = {
    INTERFACE_S32("boyA_pointingCam", 1),
    VARIABLE_S32("partial_mot_type", 0x1a4, 3),
};

static NameEntry016cb108 D_5805d70[1] = {
    VARIABLE_S32("partial_mot_type", 0x1a4, 4),
};

static NameEntry016cb108 D_5805de0[10] = {
    INTERFACE_S32("boyA_slopeStand", 1), INTERFACE_S32("boyA_gaze", 1),
    INTERFACE_S32("boyA_choice", 2),     INTERFACE_S32("boyA_homingHand", 2),
    INTERFACE_S32("boyA_revisePose", 1), INTERFACE_S32("boyA_indicatorAnimFing", 1),
    INTERFACE_S32("boyA_slopeStand", 0), INTERFACE_S32("boyA_lift", 1),
    VARIABLE_S32("mot_type", 0x19c, 19), VARIABLE_F32("common.gaze.influenceBody", 0x2b8, 0.0f),
};

static NameEntry016cb108 D_5806240[9] = {
    INTERFACE_S32("boyA_slopeStand", 1),
    INTERFACE_S32("boyA_gaze", 1),
    INTERFACE_S32("boyA_choice", 2),
    INTERFACE_S32("boyA_homingHand", 2),
    INTERFACE_S32("boyA_revisePose", 1),
    INTERFACE_S32("boyA_indicatorAnimFing", 1),
    INTERFACE_S32("boyA_lift", 1),
    VARIABLE_S32("mot_type", 0x19c, 19),
    VARIABLE_F32("common.gaze.influenceBody", 0x2b8, 0.0f),
};

static NameEntry016cb108 D_5806630[8] = {
    INTERFACE_S32("boyA_slopeStand", 1), INTERFACE_S32("boyA_gaze", 1),
    INTERFACE_S32("boyA_choice", 2),     INTERFACE_S32("boyA_homingHand", 2),
    INTERFACE_S32("boyA_revisePose", 1), INTERFACE_S32("boyA_indicatorAnimFing", 1),
    INTERFACE_S32("boyA_slopeStand", 0), VARIABLE_S32("mot_type", 0x19c, 20),
};

static NameEntry016cb108 D_58069b0[8] = {
    INTERFACE_S32("boyA_slopeStand", 1), INTERFACE_S32("boyA_gaze", 1),
    INTERFACE_S32("boyA_choice", 2),     INTERFACE_S32("boyA_homingHand", 2),
    INTERFACE_S32("boyA_revisePose", 1), INTERFACE_S32("boyA_indicatorAnimFing", 1),
    INTERFACE_S32("boyA_gaze", 0),       VARIABLE_S32("mot_type", 0x19c, 21),
};

static NameEntry016cb108 D_5806d30[9] = {
    INTERFACE_S32("boyA_slopeStand", 1),        INTERFACE_S32("boyA_gaze", 1),
    INTERFACE_S32("boyA_touchWall", 1),         INTERFACE_S32("boyA_choice", 2),
    INTERFACE_S32("boyA_homingHand", 2),        INTERFACE_S32("boyA_revisePose", 1),
    INTERFACE_S32("boyA_indicatorAnimFing", 1), INTERFACE_S32("boyA_jiggle", 1),
    VARIABLE_S32("mot_type", 0x19c, 22),
};

static NameEntry016cb108 D_5807120[10] = {
    INTERFACE_S32("boyA_slopeStand", 1),
    INTERFACE_S32("boyA_gaze", 1),
    INTERFACE_S32("boyA_touchWall", 1),
    INTERFACE_S32("boyA_choice", 2),
    INTERFACE_S32("boyA_homingHand", 2),
    INTERFACE_S32("boyA_revisePose", 1),
    INTERFACE_S32("boyA_indicatorAnimFing", 1),
    INTERFACE_S32("boyA_procPose", 1),
    INTERFACE_S32("boyA_jiggle", 1),
    VARIABLE_S32("mot_type", 0x19c, 23),
};

static NameEntry016cb108 D_5807580[8] = {
    INTERFACE_S32("boyA_slopeStand", 1), INTERFACE_S32("boyA_gaze", 1),
    INTERFACE_S32("boyA_choice", 2),     INTERFACE_S32("boyA_homingHand", 2),
    INTERFACE_S32("boyA_revisePose", 1), INTERFACE_S32("boyA_indicatorAnimFing", 1),
    INTERFACE_S32("boyA_slopeStand", 0), VARIABLE_S32("mot_type", 0x19c, 24),
};

static NameEntry016cb108 D_5807900[8] = {
    INTERFACE_S32("boyA_slopeStand", 1), INTERFACE_S32("boyA_gaze", 1),
    INTERFACE_S32("boyA_choice", 2),     INTERFACE_S32("boyA_homingHand", 2),
    INTERFACE_S32("boyA_revisePose", 1), INTERFACE_S32("boyA_indicatorAnimFing", 1),
    INTERFACE_S32("boyA_gaze", 0),       VARIABLE_S32("mot_type", 0x19c, 25),
};

static NameEntry016cb108 D_5807c80[8] = {
    INTERFACE_S32("boyA_slopeStand", 1), INTERFACE_S32("boyA_gaze", 1),
    INTERFACE_S32("boyA_runBank", 1),    INTERFACE_S32("boyA_choice", 2),
    INTERFACE_S32("boyA_homingHand", 2), INTERFACE_S32("boyA_revisePose", 1),
    INTERFACE_S32("boyA_runBank", 1),    VARIABLE_S32("mot_type", 0x19c, 27),
};

static NameEntry016cb108 D_5808000[10] = {
    INTERFACE_S32("boyA_slopeStand", 1),
    INTERFACE_S32("boyA_gaze", 1),
    INTERFACE_S32("boyA_touchWall", 1),
    INTERFACE_S32("boyA_choice", 2),
    INTERFACE_S32("boyA_homingHand", 2),
    INTERFACE_S32("boyA_revisePose", 1),
    INTERFACE_S32("boyA_indicatorAnimFing", 1),
    INTERFACE_S32("boyA_runBank", 0),
    INTERFACE_S32("boyA_jiggle", 1),
    VARIABLE_S32("mot_type", 0x19c, 26),
};

static NameEntry016cb108 D_5808460[9] = {
    INTERFACE_S32("boyA_slopeStand", 1),
    INTERFACE_S32("boyA_gaze", 1),
    INTERFACE_S32("boyA_choice", 2),
    INTERFACE_S32("boyA_homingHand", 2),
    INTERFACE_S32("boyA_revisePose", 1),
    INTERFACE_S32("boyA_indicatorAnimFing", 1),
    INTERFACE_S32("boyA_slopeStand", 0),
    VARIABLE_S32("mot_type", 0x19c, 29),
    VARIABLE_S32("pointingCam.paramSetType", 0x18d0, 1),
};

static NameEntry016cb108 D_5808850[13] = {
    INTERFACE_S32("boyA_slopeStand", 1),
    INTERFACE_S32("boyA_gaze", 1),
    INTERFACE_S32("boyA_choice", 2),
    INTERFACE_S32("boyA_homingHand", 2),
    INTERFACE_S32("boyA_revisePose", 1),
    INTERFACE_S32("boyA_indicatorAnimFing", 1),
    INTERFACE_S32("boyA_slopeStand", 0),
    INTERFACE_S32("boyA_lift", 1),
    VARIABLE_S32("mot_type", 0x19c, 13),
    VARIABLE_F32("common.homingHand.influenceRt", 0x910, 0.0f),
    VARIABLE_F32("common.homingHand.influenceLf", 0x948, 0.0f),
    VARIABLE_F32("common.gaze.influenceHead", 0x280, 0.5f),
    VARIABLE_F32("common.gaze.influenceBody", 0x2b8, 0.0f),
};

static NameEntry016cb108 D_5808e00[2] = {
    VARIABLE_BOOL("common.io_slopeStand.disable_after_proc_flag", 0x1d4, true),
    VARIABLE_S32("mot_type", 0x19c, 32),
};

static NameEntry016cb108 D_5808ee0[4] = {
    INTERFACE_S32("boyA_slopeStand", 1),
    INTERFACE_S32("boyA_gaze", 1),
    INTERFACE_S32("boyA_revisePose", 1),
    VARIABLE_S32("mot_type", 0x19c, 30),
};

static NameEntry016cb108 D_58090a0[1] = {
    VARIABLE_S32("mot_type", 0x19c, 33),
};

static NameEntry016cb108 D_5809110[3] = {
    INTERFACE_S32("boyA_slopeStand", 1),
    INTERFACE_S32("boyA_gaze", 1),
    VARIABLE_S32("mot_type", 0x19c, 33),
};

static NameEntry016cb108 D_5809260[4] = {
    INTERFACE_S32("boyA_slopeStand", 1),
    INTERFACE_S32("boyA_gaze", 1),
    INTERFACE_S32("boyA_revisePose", 1),
    VARIABLE_S32("mot_type", 0x19c, 33),
};

NameTable016cb108 D_17a8330[41] = {
    {D_57fd640, 132}, {D_5801000, 8},  {D_5801380, 8},  {D_5801700, 7},  {D_5801a10, 8},
    {D_5801d90, 6},   {D_5802030, 5},  {D_5802260, 8},  {D_58025e0, 10}, {D_5802a40, 5},
    {D_5802c70, 11},  {D_5803140, 12}, {D_5803680, 10}, {D_5804410, 13}, {D_5804db0, 8},
    {D_5805130, 9},   {D_5807900, 8},  {D_5803ae0, 11}, {D_5803fb0, 10}, {D_5805de0, 10},
    {D_5806240, 9},   {D_5806630, 8},  {D_58069b0, 8},  {D_5806d30, 9},  {D_5807120, 10},
    {D_5807580, 8},   {D_5808850, 13}, {D_5808000, 10}, {D_5807c80, 8},  {D_58049c0, 9},
    {D_5808460, 9},   {D_5808ee0, 4},  {D_5805520, 11}, {D_5808e00, 2},  {D_58090a0, 1},
    {D_5809110, 3},   {D_5809260, 4},  {D_5805d70, 1},  {D_5805b40, 3},  {D_58059f0, 3},
    {D_5805c90, 2},
};
