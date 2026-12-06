/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016be818.h"
#include "tlg_game_node.h"
#include "tlg_game_workerhooks05a8dbc0.h"

/* derived names: the step and the result as the game's motor function
 * takes them: the step's first float, eight of its info's and three of its
 * own copied in; the result's six floats copied in and back */
struct MotorStep00e98da0 { /* derived name */
    float unknown0;
    float info[8];
    float unknown24;
    float unknown28;
    float unknown2c;
};

struct MotorResult00e98da0 { /* derived name */
    float values[6];
};

/* derived name: the step info's floats as the copy reads them (+0x0, +0x4,
 * +0xc, +0x14, +0x1c, +0x20, +0x24, +0x28) */
struct StepInfo00e98da0 { /* derived name */
    float unknown0;
    float unknown4;
    u8 unknown8[0x4];
    float unknownc;
    u8 unknown10[0x4];
    float unknown14;
    u8 unknown18[0x4];
    float unknown1c;
    float unknown20;
    float unknown24;
    float unknown28;
};

/* derived name: the callback motors' function (Object016be818's kind 0
 * motor, FUN_00eb1170): with a motor function set and the motor's object
 * known, the object's target held by a counted reference while the step is
 * copied, the function called on it and the result copied back. */
// NONMATCHING: defined so the callback motor's construction takes its address as the base
// does (cookbook 13580). Compared in round 1219B (one compile, single unit): 366 bytes against
// 386, 40/108; the output kept in r12 where the base has rbx from the entry, the rest not worked.
void FUN_00e98da0(const hkpCallbackConstraintMotor *motor, const MotorInput0017d190 *input,
                  MotorOutput0017d190 *output)
{
    if (!D_5a8dbc0->motorStep)
        return;
    Object016be818 *owner = reinterpret_cast<Object016be818 *>(motor->userData0);
    if (!owner)
        return;
    Ref00503fb0<Target00ea8480> target(owner->target);
    if (!target.get())
        return;
    const StepInfo00e98da0 *info = reinterpret_cast<const StepInfo00e98da0 *>(input->stepInfo);
    MotorStep00e98da0 step;
    step.unknown0 = input->unknown0;
    step.info[0] = info->unknown0;
    step.info[1] = info->unknown4;
    step.info[2] = info->unknownc;
    step.info[3] = info->unknown14;
    step.info[4] = info->unknown1c;
    step.info[5] = info->unknown20;
    step.info[6] = info->unknown24;
    step.info[7] = info->unknown28;
    step.unknown24 = input->unknown10;
    step.unknown28 = input->unknown18;
    step.unknown2c = input->unknown1c;
    MotorResult00e98da0 result = *reinterpret_cast<MotorResult00e98da0 *>(output);
    if (D_5a8dbc0->motorStep)
        D_5a8dbc0->motorStep(target.get(), &step, &result);
    *reinterpret_cast<MotorResult00e98da0 *>(output) = result;
}
