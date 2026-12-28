/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_characteranimationext.h"
#include "tlg_game_joints0148a5e0.h"
#include "tlg_game_object013b3a80.h"
#include "tlg_game_object016ac7c8.h"
#include "tlg_game_object016ac990.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_rigidbodyext.h"

extern Type00503fb0 *D_58b65c0; /* the registered type of AnimationExt */
extern Type00503fb0 *D_5814e08; /* derived name: the character's type */
extern Type00503fb0 *D_59453d8; /* derived name: Model's type (regs) */

Model0148a5e0 *FUN_00ca2f80(Object016b9108 *object);
void FUN_00c58450(Object016b85e0 *node, const Float4A &rotation, const Float4A &position);

/* derived name: the end of slot 6 (0x7640a0): what was held is let go, the association's two names, int
 * and flag are taken over (0x763409 to 0x763593), and a node is taken: with 1 the joint the second name
 * gives in the body's model at +0x62a0, with 0 the second of the body's pair at +0x5ab8. The start's node
 * is hung under it (0x76381c to 0x763848), or it is held at +0x118 while bit 0 of +0x154 is set. A
 * character above the node held is followed: held at +0x120, its order and one more given to the body's
 * animation, or to the body (0x763bc4 to 0x763c04, 0x763c84 to 0x763d60), what was there kept at
 * +0x150. */
void Object016ac990::FUN_007633f0(const Start00774760 *start)
{
    FUN_00763d70(start);
    namefc = start->unknown58 ? start->unknown58->name150 : Name();
    unknown104 = start->unknown58 ? start->unknown58->unknown158 : 0;
    name100 = start->unknown58 ? start->unknown58->name154 : Name();
    unknown108 = start->unknown58 ? start->unknown58->unknown15c & 2 : 0;
    if (unknown104 == 0) {
        if (unknown68->unknown5a98 && unknown68->unknown5ac0.get()) {
            held110 = unknown68->unknown5ab8;
            if (!(unknown154 & 1)) {
                FUN_00c55dd0(start->node10, unknown68->unknown5ac0.get(), 0);
                FUN_00c58450(start->node10, start->rotationd0.xyzw, start->pointe0);
            } else {
                held118 = unknown68->unknown5ac0;
            }
        }
    } else if (unknown104 == 1) {
        if (unknown68->unknown6280 && unknown68->held62a0.get() &&
            unknown68->held62a0->isKindOf(D_59453d8)) {
            Object016b85e0 *joint = 0;
            const Skeleton0148a5e0 skeleton = {FUN_00ca2f80(unknown68->held62a0.get())};
            if (skeleton.model) {
                const s16 index = skeleton.jointIndex(name100);
                if (index != -1)
                    joint = skeleton.model->jointAt(index);
            }
            if (joint) {
                held110 = unknown68->held62a0;
                if (!(unknown154 & 1)) {
                    FUN_00c55dd0(start->node10, joint, 0);
                    FUN_00c58450(start->node10, start->rotationd0.xyzw, start->pointe0);
                } else {
                    held118.set(joint);
                }
            }
        }
    }
    Object016b85e0 *node = modelNode(held118.get());
    if (!node)
        return;
    Object016ac7c8 *character = static_cast<Object016ac7c8 *>(node->component(D_5814e08));
    if (!character)
        return;
    held120.set(character);
    if ((held120.get()->unknownad4 & 1) && (unknown68->unknownad4 & 1)) {
        AnimationExt *followed =
            static_cast<AnimationExt *>(held120.get()->node->componentInLine(D_58b65c0));
        AnimationExt *own =
            static_cast<AnimationExt *>(unknown68->node->componentInLine(D_58b65c0));
        if (followed && own) {
            unknown150 = own->unknown54;
            own->unknown54 = followed->unknown54 + 1;
        }
    } else {
        unknown150 = unknown68->unknownd4;
        unknown68->unknownd4 = held120.get()->unknownd4 + 1;
    }
    if (unknown104 == 1) {
        const int value = unknown68->unknownb08; /* derived name */
        unknown68->unknownc00->setUnknown60(value);
        unknown68->unknownc00->setUnknown64(unknown68->unknownc00->unknown64 | 0x2000000);
        RigidBodyExt *other = held120.get()->bodyc00.get(); /* derived name */
        const unsigned group = other->nonContactGroup | 0x2000000u;
        if (other->nonContactGroup != group) {
            other->nonContactGroup = group;
            other->flags |= 4;
        }
    }
}
