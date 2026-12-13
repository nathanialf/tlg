/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b02e0.h"
#include "tlg_hks.h"

/* derived names: the script C function FUN_001db8b0 registers (lea at
 * 0x1dde35) under the script name "SearchObjectCpp_Clear": under the spin
 * lock of the object the pointer at 0x581f4b8 holds (the lock's address
 * kept for the unlock, `lea r14, [rcx+0x1e8]` at 0x8d5689, the pointer read
 * again after the wait at 0x8d573c), the search list at +0x1f0 is emptied
 * (FUN_0138c8d0 with 0) through a counted reference to it that is dropped
 * before the unlock; returns 0. The C function's own name is unknown. */
int FUN_008d5650(lua_State *state) /* derived name */
{
    Lock059458a4 &lock = D_581f4b8->lock1e8;
    lock.lock();
    Ref00503fb0<Object0135f9e0>(D_581f4b8->reference1f0.get()).get()->objects.clear(0);
    lock.unlock();
    return 0;
}
