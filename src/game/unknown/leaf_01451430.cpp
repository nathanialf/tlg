/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_localframe.h"
#include "tlg_game_placeframe.h"

/* derived names: a 0x190-byte record FUN_01184060 holds an array of (its
 * pointer at +0x380 of the caller's object, four calls 0x118c539..0x118c750):
 * a parent frame and the frame the result is placed under; the rest is not
 * traced */
struct Plane01451430 { /* derived name */
    u8 unknown0[0x130];
    Frame016c1128 parent; /* +0x130 */
    Frame016c1128 placer; /* +0x150 */
    u8 unknown170[0x20];
};

/* derived name: a frame taken into its parent's space in place
 * (func_0113d440.cpp's toParentSpace on the caller's own frame) */
static inline void takeUnder(Frame016c1128 &frame, const Frame016c1128 &parent) /* derived name */
{
    frame.unknown0 =
        Float4A(frame.unknown0.x - parent.unknown0.x, frame.unknown0.y - parent.unknown0.y,
                frame.unknown0.z - parent.unknown0.z, frame.unknown0.w);
    FUN_0135b050(&parent.unknown10, &frame.unknown0);
    FUN_013cf1d0(&frame.unknown10.xyzw, Float4A(-parent.unknown10.xyzw.x, -parent.unknown10.xyzw.y,
                                                -parent.unknown10.xyzw.z, parent.unknown10.xyzw.w));
}

/* derived name: tlg_game_placeframe.h's place on the caller's own frame: the
 * offset a value built from the lanes, then assigned (y and w read before the
 * four lanes are stored, 0x1451533), and the placed frame's two vectors read
 * before either is stored back (0x14515b8) */
static inline void placeUnder(Frame016c1128 &frame, const Frame016c1128 &under) /* derived name */
{
    Float4A offset;
    const Frame016c1128 parent(static_cast<const Float4Data &>(under.unknown0),
                               static_cast<const Float4Data &>(under.unknown10.xyzw));
    Frame016c1128 placed(static_cast<const Float4Data &>(parent.unknown0),
                         static_cast<const Float4Data &>(parent.unknown10.xyzw));
    offset = Float4A(static_cast<const Float4Data &>(frame.unknown0));
    FUN_0134b990(&placed.unknown10.xyzw, &offset);
    const float x = parent.unknown0.x + offset.x;
    const float y = parent.unknown0.y + offset.y;
    const float z = parent.unknown0.z + offset.z;
    placed.unknown0.x = x;
    placed.unknown0.y = y;
    placed.unknown0.z = z;
    FUN_00616e70(&placed.unknown10.xyzw, &frame.unknown10.xyzw);
    const Vec4 position = placed.unknown0.vector();
    const Vec4 rotation = placed.unknown10.xyzw.vector();
    _mm_store_ps(&frame.unknown0.x, position);
    _mm_store_ps(&frame.unknown10.xyzw.x, rotation);
}

/* derived names: a frame taken into the record's space, moved onto its y
 * axis (x and z made zero, 0x1451513) and placed under the record's second
 * frame, by value */
// NONMATCHING: 444 bytes for 445, 83 of 94 lines aligned (round 2156D). The base's function is file-local and returns
// the frame by value: no `mov rax` at the end, and the parent's two spills after the offset's stores, which only a
// `noalias` result allows (ArgumentPromotion.cpp:209 to :261 of 3.7.1 makes it of `sret` for a local function; with the
// result a plain pointer three lines differ). All four of its callers are in FUN_01184060 (0x118c539 to 0x118c750), not
// written, so it stays external here. Left in the text: the address of the placed frame's rotation is formed before the
// parent is loaded (0x1451520); moved there in this text's own IR, with `noalias`, all 94 lines are the base's.
Frame016c1128 FUN_01451430(const Plane01451430 &self, const Frame016c1128 &frame) /* derived name */
{
    Frame016c1128 result(frame);
    takeUnder(result, self.parent);
    result.unknown0.x = 0.0f;
    result.unknown0.z = 0.0f;
    placeUnder(result, self.placer);
    return result;
}
