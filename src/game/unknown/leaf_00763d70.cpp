/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_characteranimationext.h"
#include "tlg_game_object013b3a80.h"
#include "tlg_game_object016ac7c8.h"
#include "tlg_game_object016ac990.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_rigidbodyext.h"

extern Type00503fb0 *D_58b65c0; /* the registered type of AnimationExt */

void FUN_00c58450(Object016b85e0 *node, const Float4A &rotation, const Float4A &position);

/* derived name: lets go of what Object016ac990 holds (slot 9 ends in it, 0x764fd4, and FUN_007633f0
 * starts with it, 0x763404). The start's node goes back under the world, turned and placed as the start
 * has it (0x763d8c to 0x763db5). While another character is held, the int at +0x150 is put back where
 * the body's order is kept (the animation's at +0x54 where both follow, else the body's own at +0xd4),
 * the body's collision state is cleared and the contact group's bit 25 goes from both bodies (0x763e71
 * to 0x763ec6). Then the three references are emptied. */
/* NONMATCHING: 811 of 811 bytes, all 209 instructions in the base's order with registers masked: the
 * search's index and result stand in each other's registers (0x763e16 to 0x763e6a). */
void Object016ac990::FUN_00763d70(const Start00774760 *start)
{
    if (start->node10->parent != D_5938c40->world.get()) {
        FUN_00c55dd0(start->node10, D_5938c40->world.get(), 0);
        FUN_00c58450(start->node10, start->rotationd0.xyzw, start->pointe0);
    }
    if (held120.get()) {
        if (!(held120.get()->unknownad4 & 1) || !(unknown68->unknownad4 & 1)) {
            unknown68->unknownd4 = unknown150;
        } else if (AnimationExt *animation =
                       static_cast<AnimationExt *>(unknown68->node->componentInLine(D_58b65c0))) {
            animation->unknown54 = unknown150;
        }
        unknown68->unknownc00->setUnknown60(0);
        unknown68->unknownc00->setUnknown64(unknown68->unknownc00->unknown64 & ~0x2000000);
        RigidBodyExt *other = held120.get()->bodyc00.get(); /* derived name */
        const unsigned group = other->nonContactGroup & ~0x2000000u;
        if (other->nonContactGroup != group) {
            other->nonContactGroup = group;
            other->flags |= 4;
        }
    }
    held110.clear();
    held118.clear();
    held120.clear();
}
