/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_bhvnode.h"
#include "tlg_game_object016ac7c8.h"
#include "tlg_game_object016cb9c8.h"
#include "tlg_game_object016cba00.h"

/* derived names: the types of Object016cba00 (leaf_007a2640.cpp) and of
 * Object016cb9c8 (leaf_007a24b0.cpp) */
extern Type00503fb0 *D_58187d8;
extern Type00503fb0 *D_58187d0;

/* derived name: the list of `list` that has the name the association gives, or null */
static inline Object016b9108 *findList(const Object016cb9c8 *list,
                                       const PhysicsAssociationData *association)
{
    for (unsigned i = 0; i < list->record28.size(); ++i) {
        Object016b9108 *object = list->record28.at(i).get();
        if (object && object->isKindOf(D_58187d0)) {
            if (association->ImpactParamName == static_cast<Object016cb9c8 *>(object)->name24)
                return object;
        }
    }
    return 0;
}

/* derived name: the list the association names in the group named as the clip,
 * else in the character's ImpactRigidBodyParams, whose array holds lists and
 * groups (Object016cba00, each holding a list); null when there is none. Its
 * caller is FUN_0072d3d0. */
// NONMATCHING: single-unit the walks are calls (isKindOf is func_00503fb0.cpp's, inlined by the
// link). In a probe with that unit, round 912B: 98 of 105, 378 bytes for 378: the last loop only.
// The base reads the list once after `test rdx, rdx` and its block before the type (`mov rdi,
// [rdi+0x1c78]; ...; mov rdi, [rdi+0x28]; mov rbx, [rip+D_58187d0]`, 0x72d353); the build reads
// the type first, because the unit stage leaves the list a phi over the loop (read again after
// each call). With the list a local read once under `if (association)` the order is the base's, but
// the first part's exits skip the second null test and share the list (379 bytes). Wanted: the
// null test where it cannot be threaded and the list read once after it.
// Round 2158E: the walk in line (isKindOfInLine) gives the same 98; with it and `if (association)
// return findList(the list, association);` the last loop's reads are in the base's order and the exits still
// skip the test (379 bytes); the classes' cast() tests its answer again after each walk (383).
Object016b9108 *FUN_0072d250(Object016ac7c8 *self, const CustomAnimationClip *clip,
                             const PhysicsAssociationData *association) /* derived name */
{
    if (clip && association) {
        const Object016cb9c8 *list = self->ImpactRigidBodyParams.get();
        for (unsigned i = 0; i < list->record28.size(); ++i) {
            Object016b9108 *object = list->record28.at(i).get();
            if (object && object->isKindOf(D_58187d8)) {
                Object016cba00 *found = static_cast<Object016cba00 *>(object);
                if (found->name24 == clip->animName) {
                    if (Object016b9108 *result = findList(
                            static_cast<Object016cb9c8 *>(found->held28.get()), association))
                        return result;
                }
            }
        }
    }
    for (unsigned i = 0; association && i < self->ImpactRigidBodyParams.get()->record28.size();
         ++i) {
        Object016b9108 *object = self->ImpactRigidBodyParams.get()->record28.at(i).get();
        if (object && object->isKindOf(D_58187d0)) {
            if (association->ImpactParamName == static_cast<Object016cb9c8 *>(object)->name24)
                return object;
        }
    }
    return 0;
}
