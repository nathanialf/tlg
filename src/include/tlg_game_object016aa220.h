/* src/include/tlg_game_object016aa220.h: what a soldier knows of a target,
 * SoldierTargetInfo (game region; docs/TARGETS.md). */
#ifndef TLG_GAME_OBJECT016AA220_H
#define TLG_GAME_OBJECT016AA220_H

#include <stddef.h>

#include "tlg_types.h"
#include "tlg_math.h"
#include "tlg_simd.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object016aa0d0.h"
#include "tlg_game_object016b9108.h"

/* derived names: a place in two dimensions, copied whole */
struct Point004b5960 { /* derived name */
    float x;           /* +0x0 */
    float y;           /* +0x4 */

    Point004b5960 &operator+=(const Point004b5960 &o)
    {
        x += o.x;
        y += o.y;
        return *this;
    }
};

/* what a soldier knows of a target, registered as "SoldierTargetInfo"
 * (FUN_00490100 at 0x49866f, 0x90 bytes, its type 0x57d7ea8): the fields
 * "SoldierTarget" +0x50, "recognitionFlags" +0x58, "aiRecognitionFlags"
 * +0x5c and "precedingCount" +0x7c are the registration's, the other names
 * derived. The vtable is at 0x16aa220 (config/vtables.derived.base.txt,
 * stored by FUN_004b4ea0 and FUN_004b5010); made by its creator
 * FUN_004b4d40 (`mov edi, 0x90`) and by type in FUN_004b5760. Its
 * constructor FUN_004b4ea0 (func_004b5e30.cpp, the unit whose copy of
 * VECTOR_Z it reads) clears the fields and sets them again in its body. Its
 * destructor FUN_004b5010, the key function (leaf_004b5010.cpp), empties the
 * reference at +0x50 by compare-and-swap. */
class SoldierTargetInfo : public Object016b9108
{
  public:
    SoldierTargetInfo(const Name &name); /* FUN_004b4ea0 */
    virtual ~SoldierTargetInfo();

    /* the target while it was taken (+0x87) */
    SoldierTarget *activeTarget() const /* derived name */
    {
        return taken87 ? soldierTarget.get() : 0;
    }

    /* FUN_00430580, and FUN_00463a90, which keeps the answer as a byte
     * (0x463bb1 to 0x463c05): not shown when its target hides it, nor, while
     * bit 3 of aiRecognitionFlags is clear, with bit 8 of recognitionFlags or
     * bit 0 or 1 of aiRecognitionFlags set; else bit 0 of recognitionFlags */
    bool shown() const /* derived name */
    {
        const SoldierTarget *held = soldierTarget.get();
        if (held->slot5() && held->component.get() &&
            (held->hidden || (held->component.get()->flags5c & 1)))
            return false;
        if (!(aiRecognitionFlags & 8) && ((recognitionFlags & 0x100) || (aiRecognitionFlags & 3)))
            return false;
        return recognitionFlags & 1;
    }

    /* its own position when bit 7 of recognitionFlags is set, its target's
     * otherwise (FUN_00430580) */
    const Float4A &worldPosition() const /* derived name */
    {
        if (recognitionFlags & 0x80)
            return position;
        return soldierTarget.get()->position;
    }

    u8 unknown24[0xc];
    Float4A position; /* +0x30: zero from the constructor's body */
    Vec4 unknown40;   /* +0x40: the unit's VECTOR_Z set lane by lane by the constructor's body */
    /* +0x50: "SoldierTarget", the target this one was made for; emptied by
     * compare-and-swap in the destructor's body, then released the plain way
     * by its own destructor */
    AtomicRef0045c470<SoldierTarget> soldierTarget;
    /* +0x58: "recognitionFlags" (`test byte [r12+0x58], 1`, `test byte
     * [r12+0x59], 1`, `shr r10b, 7` in FUN_004b5960: one dword load for each
     * word, so not one run of bit-fields with +0x5c) */
    unsigned recognitionFlags;
    unsigned aiRecognitionFlags; /* +0x5c: "aiRecognitionFlags" */
    float unknown60;             /* +0x60: -inf from the constructor */
    float value64;               /* +0x64: compared with 0 (FUN_004b5960) */
    int unknown68;               /* +0x68 */
    int unknown6c;               /* +0x6c */
    int unknown70;               /* +0x70 */
    float unknown74;             /* +0x74: -inf from the constructor */
    int unknown78;               /* +0x78: compared with 4 and 6 (FUN_00ac7c90) */
    int precedingCount;          /* +0x7c: "precedingCount" */
    int unknown80;               /* +0x80 */
    /* +0x84 to +0x87: four flags, cleared by the constructor as one dword
     * after the 16 bytes at +0x50 (0x4b4ed0) */
    bool unknown84;
    bool unknown85;
    bool unknown86;
    bool taken87;          /* +0x87: the target's slot 5 when this one was made (FUN_004b5760) */
    Point004b5960 place88; /* +0x88 */
};

static_assert(offsetof(SoldierTargetInfo, soldierTarget) == 0x50 &&
                  offsetof(SoldierTargetInfo, aiRecognitionFlags) == 0x5c &&
                  offsetof(SoldierTargetInfo, precedingCount) == 0x7c &&
                  offsetof(SoldierTargetInfo, taken87) == 0x87 && sizeof(SoldierTargetInfo) == 0x90,
              "SoldierTargetInfo");

#endif
