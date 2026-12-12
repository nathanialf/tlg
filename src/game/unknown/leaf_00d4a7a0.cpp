/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_joints0148a5e0.h"
#include "tlg_game_lists013b9490.h"
#include "tlg_game_name.h"
#include "tlg_game_object016d2178.h"

/* derived name: the type a joint's parent must be of to count as a joint
 * (leaf_00c139d0.cpp) */
extern const Type00503fb0 *D_5948eb8;

/* derived names: the entries of one side (`names`) searched by name among
 * the other's: each pair goes into both sides' lists, each side's entries
 * with no pair into the other side's list, then each list is given its
 * side's parents and the other's, and marked made. A function of its own,
 * inlined: the base's frame holds its locals above the caller's (the two
 * pairs at 0x190 and 0x140, the indices' lock words at 0x13c and 0x138 and
 * the two appended indices at 0x134 and 0x130, then the caller's arrays from
 * 0x110 down), the order an inlined callee's locals take at the top of the
 * caller's entry block; written in the caller's body the arrays come first */
static void pairByName(const Array05943280<Name> &names, const Array05943280<Name> &others,
                       const Array05943280<int> &parents, const Array05943280<int> &otherParents,
                       Lists013b9490 *lists, Lists013b9490 *otherLists) /* derived name */
{
    Array01343a80<int> pairOf;
    Array01343a80<int> otherPairOf;
    FUN_013b9490(lists);
    FUN_013b9490(otherLists);
    pairOf.resize(names.size());
    otherPairOf.resize(others.size());
    for (unsigned i = 0; i < pairOf.size(); ++i)
        pairOf[i] = -1;
    for (unsigned i = 0; i < otherPairOf.size(); ++i)
        otherPairOf[i] = -1;
    for (unsigned i = 0; i < names.size(); ++i) {
        const int other = others.indexOf(names.at(i));
        if (other != -1) {
            lists->pairs.push(Record00d4cc90(i, other));
            otherLists->pairs.push(Record00d4cc90(other, i));
            pairOf.at(i) = other;
            otherPairOf.at(other) = i;
        }
    }
    for (unsigned i = 0; i < names.size(); ++i)
        if (pairOf.at(i) == -1)
            otherLists->unpaired.addUnique(i);
    for (unsigned i = 0; i < others.size(); ++i)
        if (otherPairOf.at(i) == -1)
            lists->unpaired.addUnique(i);
    lists->parents.assignOwned(parents);
    lists->otherParents.assignOwned(otherParents);
    otherLists->parents.assignOwned(otherParents);
    otherLists->otherParents.assignOwned(parents);
    lists->count = 1;
    otherLists->count = 1;
}

/* derived names: pairs the skeleton's bones with the ragdoll's nodes by
 * name (the ragdoll's FUN_00d0e4a0 calls it with its skeleton at +0x258 and
 * its two lists at +0x2e0 and +0x378, 0xd0f94e). Each side's names and
 * parents are gathered: a bone's parent by the parent's name, a node's the
 * nearest node whose bone is an ancestor of its own. The side with fewer
 * names is searched among the other's. */
// NONMATCHING: 153/1028 by position, 1023 instructions and 4547 bytes for 1028 and 4504 in a mini
// (this unit, func_00503fb0.cpp, joints.cpp, leaf_00ebf3f0.cpp, leaf_0139e0d0.cpp, leaf_00c149a0.cpp,
// leaf_00c14850.cpp, leaf_00d4cc90.cpp, leaf_013b9490.cpp, leaf_01344d90.cpp, leaf_00d66e30.cpp;
// round 1797E: 637 instructions in order against 602 in 1795E's 212/1032): every call, loop, lock
// word and store of the base is here in its order (the mini's heap reads are __tls_get_addr calls,
// the module's are fs:[0]); the two unused arrays' lock words at 0xac and 0xa8 as the base's. The
// parent walk is the base's from 0xd4ae9e to 0xd4af62 (round 1797E: the bone tested once, then a
// loop on a parent not found: the search's not-found exit goes straight back to the step at
// 0xd4aed0, a found index is tested against -1 before its store). Left: (1) the registers from
// 0xd4a971 (the base spills r14 at 0x88, the build at 0x90; the base then holds +0xf0 in r14);
// (2) the node's name is held as an address in the base (`mov eax, 0x23c; add rbx, rax` at
// 0xd4ad7e, then [rbx] at its four loads): no source form found; (3) the block from 0xd4b3d0 to
// 0xd4b548 is laid out after the next one here; (4) the two loops at 0xd4b730 and 0xd4b850 (each
// element's word read, FUN_00d66e30 called, the word cleared) count up an index (`inc rbx; cmp
// ebx, r15d; jb`) where the build steps a pointer and counts down (`add rbx, 4; dec r13d`).
// Round 1799E, read, no compile: these are ~Array05943280's loop (unsigned index, tlg_game_array.h)
// over the locals given to the declared clear() at 0xd4a902 and 0xd4acac. The rowed Name loops
// count an index up as the header writes it, the count read again at every name (0x3187b8,
// 0x4069cc, 0x1389ceb, 0x1389d8b: `inc ebx; cmp ebx, eax; jb`); FUN_011e3df0 (rowed) keeps the
// widened index on a count read once (0x11e3fb6: `inc rcx; cmp ecx, r14d`); no row has the
// pointer-down loop, so no header edit and no other form at the site is shown. The unit stage
// here reads the count again at every name (clear() captures the array) and keeps a 32-bit index;
// the mini's link stage then reads it once, knows the trip count and counts down. The base's
// `inc rbx; cmp ebx, r15d` is a widened index whose exit test was never rewritten: the class of
// FUN_003cb570's note (17 functions, none rowed).
void FUN_00d4a7a0(Model0148a5e0 *model, const Object016d2178 *ragdoll, Lists013b9490 *boneLists,
                  Lists013b9490 *nodeLists) /* derived name */
{
    const Skeleton0148a5e0 skeleton = {model};

    Array01343a80<int> boneParents;
    Array01343a80<Name> boneNames;
    boneParents.resize(model->joints.size());
    boneNames.setSize(model->joints.size());
    for (unsigned i = 0; i < model->joints.size(); ++i) {
        const Joint0148a5e0 *joint = model->joints.at(i);
        const Object016b85e0 *parent = joint->parent;
        int index = -1;
        if (parent && parent->isKindOf(D_5948eb8))
            index = skeleton.jointIndex(parent->name210);
        boneParents.at(i) = index;
        boneNames.at(i) = joint->name210;
    }

    const Array01343a80<Ref00503fb0<Object016b9108>> &nodes = ragdoll->rdNodes();
    Array01343a80<int> nodeBones;
    Array01343a80<int> nodeParents;
    Array01343a80<Name> nodeNames;
    nodeBones.resize(nodes.size());
    nodeParents.resize(nodes.size());
    nodeParents[0] = -1;
    nodeNames.setSize(nodes.size());
    for (unsigned i = 0; i < nodes.size(); ++i) {
        const RdNode059473c0 *node = static_cast<const RdNode059473c0 *>(nodes.at(i).get());
        nodeBones.at(i) = skeleton.jointIndex(node->boneName);
        nodeNames.at(i) = node->boneName;
    }
    for (unsigned i = 0; i < nodes.size(); ++i) {
        int parent = -1;
        int bone = nodeBones.at(i);
        if (bone >= 0) {
            do {
                bone = boneParents.at(bone);
                if (bone < 0)
                    break;
                parent = nodeBones.indexOf(bone);
            } while (parent == -1);
        }
        nodeParents.at(i) = parent;
    }
    /* two arrays made here and never used (the base stores their free lock
     * words at 0xd4af64 and 0xd4af6f, nothing else) */
    Array01343a80<int> pairs;      /* derived name */
    Array01343a80<int> otherPairs; /* derived name */
    const bool swapped = boneNames.size() > nodeNames.size();
    pairByName(swapped ? nodeNames : boneNames, swapped ? boneNames : nodeNames,
               swapped ? nodeParents : boneParents, swapped ? boneParents : nodeParents,
               swapped ? nodeLists : boneLists, swapped ? boneLists : nodeLists);
}
