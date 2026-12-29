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

/* derived name: the list the association names in the character's ImpactRigidBodyParams
 * (func_0072d3d0.cpp). Its witness is its answer zeroed twice, `xor eax, eax` at 0x72d349 and `mov eax, 0` at 0x72d359 */
Object016b9108 *findImpactList(const CustomProxyExt *self,
                               const PhysicsAssociationData *association);

/* derived name: the list the association names in the group named as the clip,
 * else in the character's ImpactRigidBodyParams, whose array holds lists and
 * groups (Object016cba00, each holding a list); null when there is none. Its
 * caller is FUN_0072d3d0. */
Object016b9108 *FUN_0072d250(CustomProxyExt *self, const CustomAnimationClip *clip,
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
    return findImpactList(self, association);
}
