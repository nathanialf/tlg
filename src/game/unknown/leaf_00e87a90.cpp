/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object01388080.h"
#include "tlg_game_object016be130.h"

/* FUN_00e87a90 (tlg_game_object016be130.h): while bit 1 of the state is
 * set: immediately, the state becomes 1, FUN_00e87db0 runs over the
 * target, the component is emptied (FUN_00d24260), flagged and taken out of
 * the node that holds it under the world's write lock (FUN_00c5a160's body,
 * the lock held by a WorldWriteLock05938c40); otherwise bits 2 and 3 of the
 * state are replaced by bit 2 */
void Object016be130::stop(int immediately)
{
    u32 state = state32c;
    if (state & 2) {
        if (immediately) {
            state32c = 1;
            FUN_00e87db0(target318.get());
            Child00e87a90 *child = child320.get();
            FUN_00d24260(child);
            child->flags38 |= 1;
            Object016b85e0 *holder = static_cast<Object016b85e0 *>(child->unknown28);
            if (holder) {
                WorldWriteLock05938c40 lock;
                holder->removeChild(child);
            }
        } else {
            state32c = (state & ~0xc) | 4;
        }
    }
}

/* FUN_00e875b0, the complete destructor: the object stopped at once (the
 * call above inlined, the lock's body after it at the link); the members'
 * destructors and the base's follow */
// NONMATCHING: 291/298 in a module with func_00d8f040.cpp: the base ends in
// a sibling call of the base's destructor (`jmp 0xc55550`); here the lock
// local inlined from stop() has left the function (its constructor is out of
// line at the unit stage), so TailCallElim marks no call after it and the
// destructor is called, then returns. stop() itself (FUN_00e87a90) needs the
// local: its unlock is a call, then a jump to the end
Object016be130::~Object016be130()
{
    stop(1);
}
