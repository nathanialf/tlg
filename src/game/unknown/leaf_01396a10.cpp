/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016cf260.h"
#include "tlg_simd.h"

/* derived names: a pose of the object at +0x30 (0x50 bytes: FUN_01396630
 * steps by `lea rax, [rax+rax*4]; shl rax, 4`): four rows copied, the fifth
 * not read there */
struct Pose016cf260 {
    Vec4 rows[4];   /* +0x0 */
    Vec4 unknown40; /* +0x40 */
};

/* derived names: the object at +0x30 (RefHolder013974c0's reference) as
 * FUN_01396630 reads it: its poses at +0x18, two sets of the rig's count
 * (the second from rig->count on) */
struct Poses016cf260 : Counted00c14bc0 {
    u8 unknownc[0x18 - 0xc];
    Pose016cf260 *poses; /* +0x18 */
};

/* derived names: a group of the rig (0x40 bytes: `shl r8, 6`), two lists of
 * pose indices, the rig's current one picked; FUN_00b3d320 clears both
 * lists' counts and the three ints after them */
struct Group016cf260 {
    Array05943280<unsigned> lists[2]; /* +0x0, +0x18 */
    int unknown30;                    /* +0x30 */
    int unknown34;                    /* +0x34 */
    int unknown38;                    /* +0x38 */
};

/* derived names: the object at +0x20 (Object016cc6c0's reference) as
 * FUN_01396630 and FUN_00b3d320 read it; the same offsets as slot 9's
 * Description01395e80 (tlg_game_object016cf260.h: +0xc, +0x10, the entries'
 * block at +0x20, 0x40-byte entries of two lists) */
struct Rig016cf260 : Counted00c14bc0 {
    const Array05943280<unsigned> &list(int group) const
    {
        return groups[group].lists[current];
    }

    unsigned count;   /* +0xc: the poses of a set */
    unsigned current; /* +0x10: the list of each group in use */
    u8 unknown14[0x20 - 0x14];
    Group016cf260 *groups; /* +0x20 */
};

/* derived names: an entry of the target FUN_01396630 writes, two poses' rows
 * interleaved (0x80 bytes: `sub rdx, -0x80`): the first set's rows at
 * [row][0], the second's at [row][1] */
struct PosePair016cf260 {
    Vec4 rows[4][2]; /* +0x0 */
};

/* derived names: the target FUN_01396630 writes to: its entries at +0x38 */
struct PoseTarget016cf260 {
    u8 unknown0[0x38];
    PosePair016cf260 *pairs; /* +0x38 */
};

/* FUN_01396a10 (slot 0): the seven vptrs stored (the four at +0x38 to
 * +0x50 in one 32-byte store), the array at +0xd0 released, then
 * Object016c7ae8's destructor in line (RefHolder013974c0's part) and
 * Object016cc6c0's 0x137be20 as a tail call; FUN_01396b60, slot 1, the
 * deleting one. The destructor is the class's key function, so this file
 * emits the vtable. */
Object016cf260::~Object016cf260() {}

/* derived names: the poses the group's current list names copied to the
 * target's entries, the first set's rows to each entry's first column, then,
 * when the array at +0xd0 holds anything, the second set's to the second
 * (the list looked up again after the first copy) */
// NONMATCHING: FUN_01396630 (and its thunk FUN_01395c90), 278 bytes for 278,
// 52/63: the rig's current index of the first copy is assigned edx (its
// triple rcx, the entries rcx, the indices rdx) where the base keeps it in
// ecx (the entries rdx, the indices rcx, the entry pointer loaded first);
// declaring the indices before the entries changes nothing. The entry walk
// (from the entry, not +0x60) and the second copy's rig and index read
// before the +0xd8 test are equal (round 1064D, 3 compiles); in a module
// with leaf_013974c0.cpp (c1029/p6a10.sh) the thunk was a 9-byte jump where
// the base's holds the body (round 1029C). Round 1070D: the indices read in
// the first loop (to be hoisted after the entries) is not hoisted: the rig is
// re-read each step, 295 bytes; the IR orders the indices load before the
// entries load in the loop preheader whichever is written first
void Object016cf260::copyPoses(PoseTarget016cf260 *target, int, int group)
{
    const Pose016cf260 *poses = static_cast<Poses016cf260 *>(held.get())->poses;
    if (!poses)
        return;
    unsigned count = static_cast<Rig016cf260 *>(unknown20.get())->list(group).size();
    if (count == 0)
        return;
    PosePair016cf260 *pair = target->pairs;
    const unsigned *indices = static_cast<Rig016cf260 *>(unknown20.get())->list(group).begin();
    for (unsigned i = 0; i < count; ++i, ++pair) {
        const Pose016cf260 &pose = poses[indices[i]];
        for (int row = 0; row < 4; ++row)
            pair->rows[row][0] = pose.rows[row];
    }
    const Rig016cf260 *rig = static_cast<Rig016cf260 *>(unknown20.get());
    indices = rig->list(group).begin();
    if (levels.size() == 0)
        return;
    const Pose016cf260 *second = poses + rig->count;
    PosePair016cf260 *pairs = target->pairs;
    for (unsigned i = 0; i < count; ++i) {
        const Pose016cf260 &pose = second[indices[i]];
        for (int row = 0; row < 4; ++row)
            pairs[i].rows[row][1] = pose.rows[row];
    }
}
