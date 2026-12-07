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
