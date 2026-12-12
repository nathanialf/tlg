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
// NONMATCHING: 136/1028, 4499 bytes for 4504 in a mini (this unit, func_00503fb0.cpp, joints.cpp,
// leaf_00ebf3f0.cpp, leaf_0139e0d0.cpp, leaf_00c149a0.cpp, leaf_00c14850.cpp, leaf_00d4cc90.cpp,
// leaf_013b9490.cpp, leaf_01344d90.cpp, leaf_00d66e30.cpp; round 1793E, 1 compile; 124/1028, 4435
// bytes in 1791E, 6 compiles): every call, loop, lock word and store of the base is here in its
// order (the mini's heap reads are __tls_get_addr calls, the module's are fs:[0]); the two unused
// arrays' lock words at 0xac and 0xa8 as the base's. Left: (1) the node's name is held as an
// address in the base (`mov eax, 0x23c; add rbx, rax` at 0xd4ad7e, then [rbx] at its four loads):
// the constant reaches the add as a register, not an immediate; here the same four loads are
// [node+0x23c]: no source form found; (2) the walk up to a node's parent: the base unswitches the
// outer loop on the bones' count (0xd4aea0 and 0xd4af20), here the inner walk is unswitched per
// node; then the registers.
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
        for (int bone = nodeBones.at(i); bone >= 0;) {
            bone = boneParents.at(bone);
            if (bone < 0)
                break;
            const int node = nodeBones.indexOf(bone);
            if (node != -1) {
                parent = node;
                break;
            }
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
