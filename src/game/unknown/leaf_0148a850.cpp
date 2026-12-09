/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_math.h"
#include "tlg_game_object016d6730.h"

Float4A *FUN_0135b050(const Float4A *rotation, Float4A *point); /* derived name */
Float4A *FUN_013cf1d0(Float4A *self, const Float4 &turn);       /* derived name */

/* derived names: a key's pair made relative to a parent pair: the
 * difference of the positions (the key's w kept) turned by the inverse of the
 * parent's rotation, the key's rotation turned by the parent's conjugate
 * (leaf_01002610.cpp's turnByInverse) */
struct Pose0148a850 { /* derived name */

    Pose0148a850(const Float4A &position_, const Float4A &rotation_)
        : position(position_), rotation(rotation_)
    {
    }

    /* the pose of `key` relative to `parent` */
    static Pose0148a850 relative(const Pair014715d0 &key, const Pair014715d0 &parent)
    {
        const Float4A &from = reinterpret_cast<const Float4A &>(key.first);
        const Float4A &at = reinterpret_cast<const Float4A &>(parent.first);
        const Float4A &turn = reinterpret_cast<const Float4A &>(parent.second);
        Pose0148a850 pose(Float4A(from.x - at.x, from.y - at.y, from.z - at.z, from.w),
                          Float4A(reinterpret_cast<const Float4Data &>(key.second)));
        FUN_0135b050(&turn, &pose.position);
        FUN_013cf1d0(&pose.rotation, Float4(-turn.x, -turn.y, -turn.z, turn.w));
        return pose;
    }

    Float4A position; /* +0x0 */
    Float4A rotation; /* +0x10: a quaternion */
};

/* derived name: slot 1 of the class whose vtable is at 0x16d6708: from the
 * last key down, each key's pair made relative to the key before it, the
 * first key's to the frame at +0x60, and kept as the element `element` of
 * the key's list */
// NONMATCHING: 592 bytes for 664 (round 1252S, three compiles): the loop, its counters and every call the base's;
// the key's w and rotation one `vmovups` and a dword (SLP over the lanes, the pose built from two Float4A values).
// Left: the base stores those copies before the position's three lanes, gives the loop's pose and the last one
// their own slots (frame 0xb8 for 0x78: no lifetime overlap, as temporaries) and copies the rotation through a
// 16-byte slot of its own on the way to the list; the element's index kept in a register here.
// (round 1680E, 6 diagnostic compiles, this source unchanged; the diagnostic form is kept out of the tree as
// e1680/leaf_0148a850.cpp.diag because it reads the pairs through casts.) The base's frame and its four slots are
// reproduced (0xb8; the pose at -0x70, its rotation's copy at -0x50, the conjugate at -0x40 shared by both sites,
// the last pose at -0xa0 / -0x80; the position stored to the list straight from the pose) by this shape, 673 bytes
// for 664: the pose is a TEMPORARY of the slot itself (no lifetime end: never shared), built from two four-float
// values that are themselves temporaries (the differences and the key's w; the key's rotation converted from another
// type, so every lane is read before the first store and SLP takes w and the rotation's x, y, z as one vector); a
// member turns it in place (FUN_0135b050 on the position, FUN_013cf1d0 on the rotation with the conjugate: that
// temporary is the member's own, so the inliner ends its lifetime) and RETURNS THE POSE BY VALUE through a copy
// constructor that assigns the two vectors (tlg_game_object0140dc00.h's Frame01435930 has that constructor and that
// assignment); the list's element is then assigned from the returned copy, vector by vector. MemCpyOpt forwards the
// position's copy (the pose has no lifetime end between) and cannot forward the rotation's (the store of the
// position to the list may alias the pose, whose address the calls took): that is the base's slot at -0x50.
// LEFT in that form (two things): (1) the base stores the vector (w, rotation x, y, z) and the rotation's w BEFORE the
// three differences (under SLP's block scheduler a bundle lands at its LAST member's place: so in the scalar IR the
// three differences were stored after the rotation's w: the position's x, y, z written after the whole copy, the
// plain copies of x, y, z gone); copying the whole key and subtracting in place leaves the plain copies (723 bytes,
// an eight-lane copy): excluded single-unit; (2) the element's sign extension is in the entry block in the base
// (`movsxd rcx, esi` before the count's test; here in the loop's preheader and again on the skipping edge:
// SimplifyCFG hoists it only when both successors begin with it, and the preheader begins with the lists' field
// address). WHAT THE CLEAN FORM NEEDS: one frame type of two Float4A (Frame01435930's) for the keys, the lists'
// elements and the frame at +0x60 in these classes (Pair014715d0 here, Frame016c1128 in the other units, are
// vector-typed models of the same 32 bytes: with them the returned copy is promoted to registers and the -0x50 slot
// is lost). The family: this function and 19 byte-identical copies (e1680/triage2.tsv, the 664 lines). The module
// check will also meet class K (leaf_013cf1d0.cpp and leaf_0135b050.cpp: called and never inlined in the base).
void Object016d6708::FUN_01473dd0(int element)
{
    for (int k = count - 1; k > 0; --k) {
        Pair014715d0 &out = lists28.at(k).at(element);
        const Pose0148a850 pose = Pose0148a850::relative(pairs40.at(k), pairs40.at(k - 1));
        out = reinterpret_cast<const Pair014715d0 &>(pose);
    }
    Pair014715d0 &out = lists28.at(0).at(element);
    const Pose0148a850 pose = Pose0148a850::relative(pairs40.at(0), frame60);
    out = reinterpret_cast<const Pair014715d0 &>(pose);
}

/* derived name: slot 1 of the class whose vtable is at 0x16d7bd8, its key
 * function: the same bytes over the same fields */
// NONMATCHING: as FUN_01473dd0 above, the same bytes.
void Object016d7bd8::FUN_0148a850(int element)
{
    for (int k = count - 1; k > 0; --k) {
        Pair014715d0 &out = lists28.at(k).at(element);
        const Pose0148a850 pose = Pose0148a850::relative(pairs40.at(k), pairs40.at(k - 1));
        out = reinterpret_cast<const Pair014715d0 &>(pose);
    }
    Pair014715d0 &out = lists28.at(0).at(element);
    const Pose0148a850 pose = Pose0148a850::relative(pairs40.at(0), frame60);
    out = reinterpret_cast<const Pair014715d0 &>(pose);
}
