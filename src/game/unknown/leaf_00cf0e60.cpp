/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object00cf14d0.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_scopedlock059458a4.h"

extern const Type00503fb0 *D_5946a58; /* derived name: the type of RigidBodyExt */

/* derived names: the node's rigid body entered in the snooper's array under
 * its lock unless it is there (FUN_00cf0e60: RBSnooper_Regist's), or taken
 * out of it (FUN_00cf1190: RBSnooper_Unregist's), its simulation put back
 * on first where the snooper is suspended (bit 1 of the snooper's flags);
 * then the same for each of the node's children where `children` is set. */
// NONMATCHING: 816 bytes as the base, 212 of 213 instructions: the entry's address is read back
// before `mov r15, rbx` where the base reads it after (0xcf112b), the scheduler's class of
// FUN_00b739c0 (round 2164B)
void FUN_00cf0e60(Object00cf14d0 *snooper, Object016b85e0 *node, int children) /* derived name */
{
    if (RigidBodyExt *body = static_cast<RigidBodyExt *>(node->component(D_5946a58))) {
        ScopedLock059458a4 lock(snooper->elements.lock);
        const AtomicRef0045c470<RigidBodyExt> held(body);
        if (!snooper->elements.contains(held))
            snooper->elements.push(held);
    }
    if (children) {
        for (unsigned i = 0; i < node->children.size(); ++i)
            FUN_00cf0e60(snooper, node->children.at(i), 1);
    }
}

// NONMATCHING: 830 bytes as the base, 176 of 218 by an aligned diff (round 2164B, 1 compile): the
// snooper is kept in a register and the found index spilled where the base spills the snooper
// (rbp-0x98) and keeps the index in r15
void FUN_00cf1190(Object00cf14d0 *snooper, Object016b85e0 *node, int children) /* derived name */
{
    if (RigidBodyExt *body = static_cast<RigidBodyExt *>(node->component(D_5946a58))) {
        if ((snooper->requests4c & 2) && body->simulation != 1) {
            body->simulation = 1;
            body->flags |= 0x40;
        }
        ScopedLock059458a4 lock(snooper->elements.lock);
        const int index = snooper->elements.indexOf(AtomicRef0045c470<RigidBodyExt>(body));
        if (index != -1)
            snooper->elements.removeAt(index);
    }
    if (children) {
        for (unsigned i = 0; i < node->children.size(); ++i)
            FUN_00cf1190(snooper, node->children.at(i), 1);
    }
}
