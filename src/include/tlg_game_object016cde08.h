/* src/include/tlg_game_object016cde08.h: the class whose vtable is at
 * 0x16cde08 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016CDE08_H
#define TLG_GAME_OBJECT016CDE08_H

#include "tlg_types.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_float2.h"
#include "tlg_game_object016b9108_inline.h"
#include "tlg_game_vector.h"
#include "tlg_math.h"

inline Object016cdd18::Param::Param()
    : choice(VECTOR_W), tip(VECTOR_W), bank(0.0f), yaw(0.0f), ofs(0.0f), pitchLimit(90.0f),
      yawLimit(180.0f), upLimit(45.0f), downLimit(45.0f), frontLimit(90.0f), backLimit(90.0f),
      neckMoveSpeed(10.0f), headRotSpeed(10.0f), unknown4c(0)
{
}

/* derived names: the class whose vtable is at 0x16cde08
 * (config/vtables.derived.base.txt, stored by its creator FUN_009b64b0,
 * func_009f43e0.cpp, and its destructor FUN_013842f0), derived from
 * Object016b9108: its five slots are the two destructors and the base's
 * three. 0x1d0 bytes: from the constructor: an array of five locked
 * arrays of counted references at +0x28, a locked array of floats at +0xa0 and one of
 * Names at +0xb8, an empty Name at +0xd0, 0 and 1 at +0xd8, two copies of
 * the unit's VECTOR_W (func_009f43e0.cpp's, 0x5822b10) at +0xe0 and +0xf0,
 * the floats
 * from +0x100 to +0x120, an empty Name at +0x124 and the ints and floats from +0x128 to
 * +0x1c8 read from the creator's stores; then six angles, -90 and on in
 * steps of 36, appended to the array of floats (its growth reads the block's
 * header, 0x9b6996). The field names but +0x28's are the registration's
 * ("BirdHeadPivotSet", 0x5822430; regs.txt). The destructor is
 * implicit: the complete one, FUN_013842e0, is a jump to the base-object
 * one, FUN_013842f0 (the Names, the array of Names, the array of floats'
 * block, the five arrays through their destructor FUN_0134f620, then the
 * root's destructor in line), and the deleting one, FUN_01384520, calls
 * it: its cost is over the inline limit of 325 (the inline hint). The
 * class has no key function, so the creator's unit emits the vtable with
 * them. */
class Object016cde08 : public Object016b9108 /* derived name */
{
  public:
    /* derived name: the pivot set a name names, empty when there is none of this type (object016cde08_find.cpp) */
    static AtomicRef0045c470<Object016cde08> find(const Name &name);

    Object016cde08(const Name &name)
        : Object016b9108(name), limitRange(0.0f, 0.0f), limitRatio(1.0f),
          ofsPos(Float4Data(VECTOR_W.data())), ofsRot(Float4Data(VECTOR_W.data())),
          rootInterpPos(20.0f, 5.0f, 5.0f, 1.0f), rootInterpRot(1.0f, 1.0f, 1.0f, 1.0f),
          pivotSlideRadius(3.5f), neckSupportAdjust(1), neckSupportEscape(1), neckSupportPeep(1),
          neckSupportDiversion(1), neckSupportBHNSInterp(1), neckSupportTurnSideCheck(1),
          neckSupportForbidWalkFast(0), neckSupportForbidWalk(0), neckSupportTurnSpeedBiasEnable(0),
          neckSupportTurnSpeedBias(1.0f), neckSupportExcludeRightPivot(0),
          neckSupportExcludeLeftPivot(0), neckSupportPoseLimitAngle(100.0f),
          neckSupportPoseLimitAngleMove(135.0f), neckSupportTargetPivotInterpolationSpeed(5.0f),
          neckSupportEscapeHeadDown(0), neckSupportEscapeHeadDownLimitUp(-55.0f),
          neckSupportEscapeHeadDownLimitDown(55.0f), neckSupportNormalEscapePivotOnly(0),
          nsCeilHeightCheck(1), nsNeckSpeedMin(6.0f), nsNeckSpeeddMax(16.0f),
          nsNeckAccelarationTime(0.7f), nsNeckSpeedMinMove(6.0f), nsNeckSpeeddMaxMove(16.0f),
          nsNeckAccelarationTimeMove(0.7f), nsHeadSpeed(11.0f), nsHeadSpeedMove(11.0f),
          nsPivotCheckScale(1.0f), nsPivotCheckInterpScale(1.25f, 1.25f, 1.25f, 1.0f),
          neckBoneLenMin(0.25f), neckBoneLenMax(0.5f), forceParentCheck(0)
    {
        for (int i = 0; i < 6; ++i)
            pitchBorder.pushOwned(i * 36.0f + -90.0f);
    }

  private:
    u8 unknown24[0x4];

  public:
    /* +0x28: one member of five arrays: the destructor forms the first's
     * address before it destroys the last (`lea r14, [r15+0x28]`) */
    RefArray0134f620<Object016cdd18> references28[5];
    Array01343a80<float> pitchBorder;               /* +0xa0 */
    Array01343a80<Name> cond;                       /* +0xb8 */
    Name label;                                     /* +0xd0 */
    Float2 limitRange;                              /* +0xd4: "limitRange" (record kind 5) */
    float limitRatio;                               /* +0xdc: "limitRatio" */
    Float4 ofsPos;                                  /* +0xe0: "ofsPos": a copy of VECTOR_W */
    Float4 ofsRot;                                  /* +0xf0: "ofsRot": a copy of VECTOR_W */
    Float4 rootInterpPos;                           /* +0x100: (20, 5, 5, 1) from the constructor */
    Float4 rootInterpRot;                           /* +0x110: ones from the constructor */
    float pivotSlideRadius;                         /* +0x120: 3.5 from the constructor */
    Name escapePivotName;                           /* +0x124 */
    int neckSupportAdjust;                          /* +0x128: 1 from the constructor */
    int neckSupportEscape;                          /* +0x12c: 1 from the constructor */
    int neckSupportPeep;                            /* +0x130: 1 from the constructor */
    int neckSupportDiversion;                       /* +0x134: 1 from the constructor */
    int neckSupportBHNSInterp;                      /* +0x138: 1 from the constructor */
    int neckSupportTurnSideCheck;                   /* +0x13c: 1 from the constructor */
    int neckSupportForbidWalkFast;                  /* +0x140: 0 from the constructor */
    int neckSupportForbidWalk;                      /* +0x144: 0 from the constructor */
    int neckSupportTurnSpeedBiasEnable;             /* +0x148: "neckSupportTurnSpeedBiasEnable" */
    float neckSupportTurnSpeedBias;                 /* +0x14c: 1 from the constructor */
    int neckSupportExcludeRightPivot;               /* +0x150: 0 from the constructor */
    int neckSupportExcludeLeftPivot;                /* +0x154: 0 from the constructor */
    float neckSupportPoseLimitAngle;                /* +0x158: 100 from the constructor */
    float neckSupportPoseLimitAngleMove;            /* +0x15c: 135 from the constructor */
    float neckSupportTargetPivotInterpolationSpeed; /* +0x160: 5 from the constructor */
    int neckSupportEscapeHeadDown;                  /* +0x164: "neckSupportEscapeHeadDown" */
    float neckSupportEscapeHeadDownLimitUp;         /* +0x168: -55 from the constructor */
    float neckSupportEscapeHeadDownLimitDown;       /* +0x16c: 55 from the constructor */
    int neckSupportNormalEscapePivotOnly;           /* +0x170: 0 from the constructor */
    int nsCeilHeightCheck;                          /* +0x174: 1 from the constructor */
    float nsNeckSpeedMin;                           /* +0x178: 6 from the constructor */
    float nsNeckSpeeddMax;                          /* +0x17c: 16 (the registration's spelling) */
    float nsNeckAccelarationTime;                   /* +0x180: 0.7 */
    float nsNeckSpeedMinMove;                       /* +0x184: 6 */
    float nsNeckSpeeddMaxMove;                      /* +0x188: 16 */
    float nsNeckAccelarationTimeMove;               /* +0x18c: 0.7 */
    float nsHeadSpeed;                              /* +0x190: 11 */
    float nsHeadSpeedMove;                          /* +0x194: 11 */
    u8 unknown198[0x8];
    Float4A nsPivotCheckScale;       /* +0x1a0: ones from the constructor */
    Float4A nsPivotCheckInterpScale; /* +0x1b0: "nsPivotCheckInterpScale" */
    float neckBoneLenMin;            /* +0x1c0: "neckBoneLenMin" */
    float neckBoneLenMax;            /* +0x1c4: "neckBoneLenMax" */
    int forceParentCheck;            /* +0x1c8: 0 from the constructor */
    u8 unknown1cc[0x4];
};

#endif
