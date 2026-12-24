/* src/include/tlg_game_object013f9a30.h: the class whose vtable is at
 * 0x16d5548 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT013F9A30_H
#define TLG_GAME_OBJECT013F9A30_H

#include "tlg_types.h"
#include "tlg_game_array.h"
#include "tlg_game_blend013d43c0.h"
#include "tlg_game_touchwallparam.h"

/* derived names: the class whose vtable is at 0x16d5548
 * (config/vtables.derived.base.txt). Its complete destructor (FUN_013f9a30,
 * leaf_013f9a30.cpp) stores the vtable and releases the array at +0x18 (its
 * block, tlg_game_block.h). The destructor is the class's key function, so
 * that file emits the vtable; the deleting one is the compiler's. 0x48
 * bytes: Object01052d30 holds one at +0x470, before its Name at +0x4b8
 * (FUN_01052d30). The other members are not traced. */
/* derived name: the values a step moves toward a TouchWallParam's, each kept with the one it
 * leaves from (FUN_010532f0, 0x105434a to 0x1054839, 0x1058f74 to 0x10594fe), under the names of that class's fields
 * and at twice their offsets: 472 floats (FUN_013f6fd0), twice its 0x3b0 bytes */
struct Blends013f9a30 { /* derived name */
    u8 unknown0[0x60];
    Blend013d43c0<float> diskHeight; /* +0x60 */
    u8 unknown68[0x18];
    Blend013d43c0<float> applySlopeStandOffset; /* +0x80 */
    u8 unknown88[0x58];
    Blend013d43c0<Vector4Loop> basePosOffset; /* +0xe0 */
    u8 unknown100[0x20];
    Blend013d43c0<Vector4Loop> diskOffsetsVec; /* +0x120 */
    u8 unknown140[0x20];
    Blend013d43c0<Vector4Loop> diskSlopeAnglesVec; /* +0x160: in degrees */
    u8 unknown180[0x328];
    Blend013d43c0<float> maxTwistAngle; /* +0x4a8 */
    u8 unknown4b0[0x8];
    Blend013d43c0<float> twistStartAngle; /* +0x4b8 */
    u8 unknown4c0[0x8];
    Blend013d43c0<float> twistEndAngle; /* +0x4c8 */
    u8 unknown4d0[0x8];
    Blend013d43c0<float> twistWeightRoot; /* +0x4d8 */
    u8 unknown4e0[0x8];
    Blend013d43c0<float> twistWeightSpine; /* +0x4e8 */
    u8 unknown4f0[0x8];
    Blend013d43c0<float> twistWeightSpine1; /* +0x4f8 */
    u8 unknown500[0x8];
    Blend013d43c0<float> twistWeightSpine2; /* +0x508 */
    u8 unknown510[0x8];
    Blend013d43c0<float> twistWeightSpine3; /* +0x518 */
    u8 unknown520[0x8];
    Blend013d43c0<float> twistForceCloseToWall; /* +0x528 */
    u8 unknown530[0x8];
    Blend013d43c0<float> rollStartAngle; /* +0x538 */
    u8 unknown540[0x8];
    Blend013d43c0<float> rollMidAngle; /* +0x548 */
    u8 unknown550[0x8];
    Blend013d43c0<float> rollEndAngle; /* +0x558 */
    u8 unknown560[0x8];
    Blend013d43c0<float> rollStartDistance; /* +0x568 */
    u8 unknown570[0x8];
    Blend013d43c0<float> rollMidDistance; /* +0x578 */
    u8 unknown580[0x8];
    Blend013d43c0<float> rollEndDistance; /* +0x588 */
    u8 unknown590[0x8];
    Blend013d43c0<float> rollWeightPelvis; /* +0x598 */
    u8 unknown5a0[0x8];
    Blend013d43c0<float> rollWeightRoot; /* +0x5a8 */
    u8 unknown5b0[0x8];
    Blend013d43c0<float> rollWeightSpine; /* +0x5b8 */
    u8 unknown5c0[0x8];
    Blend013d43c0<float> rollWeightSpine1; /* +0x5c8 */
    u8 unknown5d0[0x8];
    Blend013d43c0<float> rollWeightSpine2; /* +0x5d8 */
    u8 unknown5e0[0x8];
    Blend013d43c0<float> rollWeightSpine3; /* +0x5e8 */
    u8 unknown5f0[0x8];
    Blend013d43c0<float> rollStartHeight; /* +0x5f8 */
    u8 unknown600[0x8];
    Blend013d43c0<float> rollMidHeight; /* +0x608 */
    u8 unknown610[0x8];
    Blend013d43c0<float> rollEndHeight; /* +0x618 */
    u8 unknown620[0x8];
    Blend013d43c0<float> rollHeightRatioStart; /* +0x628 */
    u8 unknown630[0x8];
    Blend013d43c0<float> rollHeightRatioMid; /* +0x638 */
    u8 unknown640[0x8];
    Blend013d43c0<float> rollHeightRatioEnd; /* +0x648 */
    u8 unknown650[0x8];
    Blend013d43c0<float> rootSlideHorizontalStartOffset; /* +0x658 */
    u8 unknown660[0x8];
    Blend013d43c0<float> rootSlideVerticalStartOffset; /* +0x668 */
    u8 unknown670[0x8];
    Blend013d43c0<float> rootSlideHorizontalMidOffset; /* +0x678 */
    u8 unknown680[0x8];
    Blend013d43c0<float> rootSlideVerticalMidOffset; /* +0x688 */
    u8 unknown690[0x8];
    Blend013d43c0<float> rootSlideHorizontalEndOffset; /* +0x698 */
    u8 unknown6a0[0x8];
    Blend013d43c0<float> rootSlideVerticalEndOffset; /* +0x6a8 */
    u8 unknown6b0[0x8];
    Blend013d43c0<float> rootSlideStartDistance; /* +0x6b8 */
    u8 unknown6c0[0x8];
    Blend013d43c0<float> rootSlideMidDistance; /* +0x6c8 */
    u8 unknown6d0[0x8];
    Blend013d43c0<float> rootSlideEndDistance; /* +0x6d8 */
    u8 unknown6e0[0x8];
    u8 unknown6e8[0x78];
};

class Object013f9a30 /* derived name */
{
  public:
    virtual ~Object013f9a30();

    /* slot 2 (FUN_013f6fd0): the values made 472 zeros, the block reallocated
     * to exactly 472 when the capacity differs */
    virtual void reset(); /* derived name */

    Blends013f9a30 &blends() const /* derived name */
    {
        return **blends8;
    }

    float time() const /* derived name */
    {
        return time30;
    }

    const TouchWallParam *target() const /* derived name */
    {
        return target40;
    }

  private:
    Blends013f9a30 **blends8; /* +0x8 */
    u8 unknown10[0x8];
    Array05943280<u32> values18; /* +0x18: owned by the object, released by the destructor */
    float time30;                /* +0x30: 0 to 1 */
    u8 unknown34[0xc];
    const TouchWallParam *target40; /* +0x40 */
};

#endif
