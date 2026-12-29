/* src/include/tlg_game_predictclip00f37480.h: what slot 3 of two rigs' classes shares
 * (FUN_00f37480 and FUN_01201960, one text but for the object, the joints and one callee; game
 * region, docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_PREDICTCLIP00F37480_H
#define TLG_GAME_PREDICTCLIP00F37480_H

#include "tlg_game_block.h"
#include "tlg_game_frame.h"
#include "tlg_game_joint013eb0a0.h"
#include "tlg_game_joints0148a5e0.h"
#include "tlg_game_machine005888f0.h"
#include "tlg_game_markerhit00f53bc0.h"
#include "tlg_game_object00c14000.h"
#include "tlg_game_object016c7fb0.h"
#include "tlg_game_transform00c14000.h"
#include "tlg_game_unit_x.h"

/* derived names: what the slot is handed, as far as the two read it: the joint at +0x8 */
struct Context00f37480 { /* derived name */
    u8 unknown0[0x8];
    const Joint013eb0a0 *joint; /* +0x8 */
};

/* the animation of a clip under a key, or without a clip the one of the key alone (0xf37a47) */
Object016c7fb0 *FUN_013cfde0(const Joint013eb0a0 *joint, const AnimationClip *clip,
                             const unsigned &key);
void FUN_00be2bd0(Object016c7fb0 *self, Model0148a5e0 *model); /* derived name */

/* derived name: the animation of the first marker of the name in the joint's lists of clips: the
 * three lists are asked in turn (0xf375b2, 0xf375d3, 0xf375f4; again at 0xf37625, 0xf37642,
 * 0xf3765f) and the hit is dropped before the next name is tried (0xf37601) */
static inline bool findAnimation(const Joint013eb0a0 *joint, const Name &name,
                                 Object016c7fb0 *&animation) /* derived name */
{
    MarkerHit00f53bc0 hit = {};
    if (!FUN_00f53bc0(hit, joint->machine->slotsC0[0], name) &&
        !FUN_00f53bc0(hit, joint->machine->slotsC0[1], name) &&
        !FUN_00f53bc0(hit, joint->machine->slotsC0[2], name))
        return false;
    animation = FUN_013cfde0(joint, hit.clip.get(), hit.marker->eventArg.index);
    return true;
}

/* derived name: an entry's position and rotation as a frame (0xf37816 to 0xf37835) */
static inline Frame016c1128 frameOf(const Transforms00beee10 *transforms,
                                    int index) /* derived name */
{
    const Transform00c14000 &transform = transforms->at(index);
    return Frame016c1128(transform.position, transform.rotation.xyzw);
}

#endif
