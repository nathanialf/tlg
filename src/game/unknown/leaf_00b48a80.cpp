/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_node.h"
#include "tlg_game_object00774560.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_relocater00a089f0.h"
#include "tlg_game_rotation.h"
#include "tlg_math.h"

/* derived names: RBRelocater_Do's work (FUN_00a08af0, and RBRelocater_AllDo
 * for each relocater, leaf_00a08c80.cpp): when the relocater's node was
 * taken by RBRelocater_Prepare (+0x80), the node is brought up to date (its
 * slot 7) and its motion since then found: the turn, the product of the
 * conjugate of the rotation then (+0x60, x, y and z negated: `vxorps` at
 * 0xb48afa) and the rotation now (+0x140), and the move, the point now
 * (+0x120) less the point then (+0x70). Under the bodies' lock (+0x5c) each
 * registered body's node is turned by it (FUN_00c57f00 with the product of
 * its rotation and the turn) and moved by it (FUN_00c57c10, w its own) */
// NONMATCHING: 660 bytes against 676 (round 2038S, single unit, 1 compile): every statement the base's; the
// frame is 0x98 for 0xa8: the loop's rotation and position here are named locals, coloured with the lock's
// timer locals (the position at -0x40 with the timespec), where the base keeps them in slots of their own
// (-0xa0, -0xb0; the timespec -0x40), as temporaries with no lifetime markers are (cookbook 6450). Lead:
// FUN_00c57f00 / FUN_00c57c10 take the value by const reference (the same ABI), so the products are passed as
// temporaries: a signature change at every declaration (tlg_game_object016b85e0.h, 1038 rowed includers)
void FUN_00b48a80(Relocater00a089f0 *relocater)
{
    Object016b85e0 *node = relocater->node;
    if (!node || !relocater->unknown80)
        return;
    node->FUN_00c59010();
    const Float4A &before = relocater->unknown60;
    const Float4A turn =
        product(Float4A(-before.x, -before.y, -before.z, before.w), node->unknown140.xyzw);
    const Vector0077bac0 move =
        Vector0077bac0(node->unknown120) - Vector0077bac0(relocater->unknown70);
    relocater->bodies.lock.lock();
    for (const AtomicRef0045c470<RigidBodyExt> *body = relocater->bodies.begin(),
                                               *last = relocater->bodies.end();
         body != last; ++body) {
        if (Object016b85e0 *moved = body->get()->node) {
            const Float4A rotation = product(moved->unknown140.xyzw, turn);
            FUN_00c57f00(moved, &rotation);
            const Float4A position = move + moved->unknown120;
            FUN_00c57c10(moved, &position);
        }
    }
    relocater->bodies.lock.unlock();
}
