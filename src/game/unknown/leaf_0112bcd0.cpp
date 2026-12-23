/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_blend013d43c0.h"
#include "tlg_game_float4_operators.h"
#include "tlg_game_object016b9108_inline.h"
#include "tlg_game_object016c1640.h"
#include "tlg_game_object016cde08.h"
#include "tlg_types.h"

extern int D_5945a14; /* derived name: the count of the objects made */

Object016b9108 *FUN_00cb8ac0(const Type00503fb0 *type, int unknown, Object016b9108 *source,
                             int number); /* derived name */

/* derived name: a copy of an object, none for a type with flag 2 (as leaf_00618dc0.cpp's; 0x112be69 to 0x112be8e) */
static inline Object016b9108 *copyOf(Object016b9108 *source)
{
    if (source && !(source->type->flags & 2))
        return FUN_00cb8ac0(source->type, 1, source, __sync_add_and_fetch(&D_5945a14, 1));
    return 0;
}

/* derived names: the step of the bird's head. The step's time and its rate are kept and the instance's status begins
 * anew; the pivot set asked for is taken (the one at +0x2e8 once, else the one at +0x2e0, else the first), and the set
 * at +0x2d8, a copy of it when there is none, moves towards it by pivotSetInterp. */
// NONMATCHING: the first part alone (0x112bcd0 to 0x112c6c2 of 29,922 bytes); the rest is not written.
void Command016c1640::FUN_0112bcd0(float step)
{
    Object016c1640 *const gaze = owner;
    Object016cdd88 *const base = static_cast<Object016cdd88 *>(gaze->ref2c0.get());
    timeStep = step;
    rate = 1.0f / step;
    unknown18e4 = unknown18e0;
    unknown18e0 = 0;
    gaze->lastStatus = gaze->status;
    gaze->status = 0;
    if (unknown18->unknowncc)
        base->command |= 1;

    if (gaze->ref2e8.get()) {
        pivotSet = gaze->ref2e8.get();
        gaze->ref2e8.clear();
    } else {
        pivotSet = gaze->ref2e0.get() ? gaze->ref2e0.get() : gaze->ref2d0.get();
    }

    if ((base->ctrlFlags & 0x200) && pivotSet) {
        if (!gaze->ref2d8.get())
            gaze->ref2d8.set(copyOf(pivotSet));
        Object016cde08 &current = *gaze->ref2d8.get();
        const float weight = clampUnit013d43c0(timeStep * base->pivotSetInterp);
        const Object016cde08 &target = *pivotSet;

        for (int i = 0; i < 5; ++i) {
            const unsigned from = current.references28[i].size();
            const unsigned to = target.references28[i].size();
            const unsigned count = to < from ? to : from;
            for (unsigned j = 0; j < count; ++j) {
                Object016cdd18 *pivot = current.references28[i].at(j);
                const Object016cdd18 *other = target.references28[i].at(j);
                pivot->param = pivot->param.lerp(other->param, weight);
            }
        }

        const unsigned from = current.pitchBorder.size();
        const unsigned to = target.pitchBorder.size();
        const unsigned count = to < from ? to : from;
        for (unsigned j = 0; j < count; ++j)
            current.pitchBorder.at(j) =
                lerp013d43c0(current.pitchBorder.at(j), target.pitchBorder.at(j), weight);

        current.limitRange =
            Float2(lerp013d43c0(current.limitRange.x, target.limitRange.x, weight),
                   lerp013d43c0(current.limitRange.y, target.limitRange.y, weight));
        current.limitRatio = lerp013d43c0(current.limitRatio, target.limitRatio, weight);
        current.ofsPos += (target.ofsPos - current.ofsPos) * weight;
        current.ofsRot += (target.ofsRot - current.ofsRot) * weight;
        current.rootInterpPos += (target.rootInterpPos - current.rootInterpPos) * weight;
        current.rootInterpRot += (target.rootInterpRot - current.rootInterpRot) * weight;
        current.neckBoneLenMin =
            lerp013d43c0(current.neckBoneLenMin, target.neckBoneLenMin, weight);
        current.neckBoneLenMax =
            lerp013d43c0(current.neckBoneLenMax, target.neckBoneLenMax, weight);
        current.pivotSlideRadius =
            lerp013d43c0(current.pivotSlideRadius, target.pivotSlideRadius, weight);
        current.escapePivotName = target.escapePivotName;
        current.neckSupportAdjust = target.neckSupportAdjust;
        current.neckSupportEscape = target.neckSupportEscape;
        current.neckSupportPeep = target.neckSupportPeep;
        current.neckSupportDiversion = target.neckSupportDiversion;
        current.neckSupportBHNSInterp = target.neckSupportBHNSInterp;
        current.neckSupportTurnSideCheck = target.neckSupportTurnSideCheck;
        current.neckSupportForbidWalkFast = target.neckSupportForbidWalkFast;
        current.neckSupportForbidWalk = target.neckSupportForbidWalk;
        current.neckSupportTurnSpeedBiasEnable = target.neckSupportTurnSpeedBiasEnable;
        current.neckSupportTurnSpeedBias = target.neckSupportTurnSpeedBias;
        current.neckSupportExcludeRightPivot = target.neckSupportExcludeRightPivot;
        current.neckSupportExcludeLeftPivot = target.neckSupportExcludeLeftPivot;
        current.neckSupportPoseLimitAngle = target.neckSupportPoseLimitAngle;
        current.neckSupportPoseLimitAngleMove = target.neckSupportPoseLimitAngleMove;
        current.neckSupportTargetPivotInterpolationSpeed =
            target.neckSupportTargetPivotInterpolationSpeed;
        current.neckSupportEscapeHeadDown = target.neckSupportEscapeHeadDown;
        current.neckSupportEscapeHeadDownLimitUp = target.neckSupportEscapeHeadDownLimitUp;
        current.neckSupportEscapeHeadDownLimitDown = target.neckSupportEscapeHeadDownLimitDown;
        current.neckSupportNormalEscapePivotOnly = target.neckSupportNormalEscapePivotOnly;
        current.nsCeilHeightCheck = target.nsCeilHeightCheck;
        current.nsNeckSpeedMin = target.nsNeckSpeedMin;
        current.nsNeckSpeeddMax = target.nsNeckSpeeddMax;
        current.nsNeckAccelarationTime = target.nsNeckAccelarationTime;
        current.nsNeckSpeedMinMove = target.nsNeckSpeedMinMove;
        current.nsNeckSpeeddMaxMove = target.nsNeckSpeeddMaxMove;
        current.nsNeckAccelarationTimeMove = target.nsNeckAccelarationTimeMove;
        current.nsHeadSpeed = target.nsHeadSpeed;
        current.nsHeadSpeedMove = target.nsHeadSpeedMove;
        current.nsPivotCheckScale = target.nsPivotCheckScale;
        current.nsPivotCheckInterpScale = target.nsPivotCheckInterpScale;
    }
}
