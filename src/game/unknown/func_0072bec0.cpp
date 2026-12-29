/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_name.h"
#include "tlg_game_nametable.h"
#include "tlg_game_object00cf14d0.h"
#include "tlg_game_object016ac7c8.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_vector.h"

/* derived names: FUN_0072bec0 is this file's static initializer. It builds
 * the vector constants of tlg_game_vector.h into the file's own copies
 * (config/header_statics.base.txt), then one name from strings, in this order,
 * each registered with Name's destructor (0x1331800). */

extern const char D_15943b0[31];

Name D_5816f38(D_15943b0, false);

extern const Type00503fb0 *D_5946918; /* derived name: the snooper's type */

/* derived name: the node's rigid-body snooper suspended (FUN_00cf14d0) while
 * the character's animation has a marker named D_5816f38 (markersByName,
 * +0x1ed8, as FUN_00719c40 gathers it) or the other's first element has
 * bit 0 of +0x24 set, resumed (FUN_00cf1630) when neither holds; bit 0x1000
 * of leftOut (+0xae4) keeps which was done last. The snooper is a component
 * of the character's node (+0x28). The character is FUN_00719c40's `this`
 * (0x71bdbd); the other is what the step's record has at +0x50
 * (tlg_game_object00774560.h has it and this function's declaration). */
void FUN_0072bd40(CustomProxyExt *self, CustomAnimationClip *clip) /* derived name */
{
    const PhysicsAssociationData *first = clip && clip->physicsAssociationDatas.size()
                                              ? clip->physicsAssociationDatas.at(0).get()
                                              : 0;
    const int named = self->markersByName.contains(D_5816f38.index);
    const bool flagged = first ? first->Flag & 1 : false;
    const bool suspended = self->leftOut & 0x1000;
    if (!named && !flagged) {
        if (suspended) {
            self->leftOut &= ~0x1000;
            if (Object01343880 *snooper = self->node->component(D_5946918))
                FUN_00cf1630(static_cast<Object00cf14d0 *>(snooper));
        }
    } else if (!suspended) {
        self->leftOut |= 0x1000;
        if (Object01343880 *snooper = self->node->component(D_5946918))
            FUN_00cf14d0(static_cast<Object00cf14d0 *>(snooper));
    }
}
