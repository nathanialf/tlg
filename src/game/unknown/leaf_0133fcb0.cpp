/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016a7650.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_object016c81c0.h"

/* slot 5 (FUN_0133fcb0): the components added since the last step moved
 * into the holder's list under the lock of the added ones (the layer's
 * push() for each, then its clear()); then, under the list's lock, those
 * whose +0x30 is clear taken out, the last first, and each of the others
 * whose node is set and whose +0x34 is set given the node's two vectors
 * after the node's slot 7, its +0x60 telling whether it was */
// NONMATCHING: 269/272, 1076 bytes as the base, single-unit and in a mini with leaf_00a073a0.cpp,
// leaf_00a07550.cpp, leaf_00a07710.cpp and func_00c14bc0.cpp (round 1990S, 1 compile): only the
// unlock's reload of the list lock's address (`mov rdx, [rbp-0x80]`) comes before `xor ecx, ecx; mov
// eax, 1` here, after them in the base (0x13400b7): the register allocator's split of that value at
// the exit block's top here, a reload at its use in the base.
void Object016c6a48::slot5()
{
    Object00a073a0 *holder = D_57c9390->componentHolder();
    holder->unknown28.lock.lock();
    for (const Ref00503fb0<Object016b9108> &component : holder->unknown28)
        holder->unknown10.push(component);
    holder->unknown28.clear();
    holder->unknown28.lock.unlock();
    holder->unknown10.lock.lock();
    for (int i = holder->unknown10.size() - 1; i >= 0; --i) {
        if (!holder->unknown10.at(i)->unknown30)
            holder->unknown10.removeUnordered(i);
    }
    for (unsigned i = 0; i < holder->unknown10.size(); ++i) {
        Value00a07710 *component = holder->unknown10.at(i);
        Object016b85e0 *node = component->node;
        if (node && component->unknown34) {
            node->FUN_00c59010();
            component->unknown40 = node->unknown140;
            component->unknown50 = node->unknown120;
            component->unknown60 = 1;
        } else {
            component->unknown60 = 0;
        }
    }
    holder->unknown10.lock.unlock();
}
