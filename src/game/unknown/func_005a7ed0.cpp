/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_joints0148a5e0.h"
#include "tlg_game_name.h"
#include "tlg_game_vector.h"

/* derived names: FUN_005a7ed0 is this file's static initializer. It builds
 * the vector constants of tlg_game_vector.h into the file's own copies
 * (config/header_statics.base.txt), then one name from strings, in this order,
 * each registered with Name's destructor (0x1331800). */

extern const char D_15ca367[8];

Name D_57fcc48(D_15ca367, false);

/* derived names: an entry of the list below: the name of a joint first
 * (the rest not traced) */
struct Entry005a7ad0 { /* derived name */
    Name joint;        /* +0x0 */
    u8 unknown4[0x24];
};

/* derived names: the object FUN_005269a0 hands its node's model to: the
 * named entries (+0x28), the index of the root joint ("jt_Root", +0x58),
 * and for each entry its joint's index (+0x60) and the slot of that joint
 * among the distinct joints (+0x90) listed at +0x78 */
struct Joints005a7ad0 { /* derived name */

    /* the slot of a joint among the distinct ones, the joint listed at the
     * end when it is not there yet */
    s16 slotOf(s16 joint) /* derived name */
    {
        const s16 used = distinct.size();
        for (s16 slot = 0; slot < used; ++slot) {
            if (distinct.at(slot) == joint)
                return slot;
        }
        distinct.push(joint);
        return used;
    }

    u8 unknown0[0x28];
    Array05943280<Entry005a7ad0> entries; /* +0x28 */
    u8 unknown40[0x18];
    s16 root; /* +0x58 */
    u8 unknown5a[0x6];
    Array05943280<s16> joints;   /* +0x60 */
    Array05943280<s16> distinct; /* +0x78 */
    Array05943280<s16> slots;    /* +0x90 */
};

/* derived name: the entries' joints looked up in the model (jointIndex, the
 * link's inline copy), each joint listed once among the distinct ones */
// NONMATCHING: 1012 bytes for 1024 in a mini with joints.cpp (2 compiles, round 1629B); blocks and
// registers the base's up to the search. Left: the search's guard on the distinct count tests the
// 16-bit count (`test r15w, r15w; jle`) where the build shifts it (`mov eax, r15d; shl eax, 0x10;
// test eax, eax`: InstCombine's sext of the truncated count made a shift pair first), and the found
// slot goes into r15w on its own edge (`mov r15w, cx; jmp`) where the build joins it in ax
void FUN_005a7ad0(Joints005a7ad0 *self, Model0148a5e0 *model) /* derived name */
{
    const Skeleton0148a5e0 skeleton = {model};
    const int count = self->entries.size();
    self->joints.resize(count);
    self->slots.resize(count);
    self->distinct.clear();
    self->root = skeleton.jointIndex(D_57fcc48);
    for (int i = 0; i < count; ++i) {
        const s16 joint = skeleton.jointIndex(self->entries.at(i).joint);
        self->joints.at(i) = joint;
        self->slots.at(i) = self->slotOf(joint);
    }
}
