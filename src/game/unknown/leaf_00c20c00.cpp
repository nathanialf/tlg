/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object00c20c00.h"

/* derived name: FUN_00c238c0 appends a reference to the array (tlg_game_array.h's
 * push; the growth is the header's); the body is FUN_001b59d0's byte for byte.
 * Never inlined (D106): the base's two call sites are calls in FUN_00c20c00
 * (0xc20d0a, 0xc20d71), its only references */
NOINLINE void FUN_00c238c0(Array05943280<Ref00503fb0<Counted00c238c0>> *array,
                           const Ref00503fb0<Counted00c238c0> &value)
{
    array->push(value);
}

/* derived name: appends a reference to the object to the holder's array
 * under the array's lock: the lock taken (`xor eax, eax; lock cmpxchg
 * [r15+0x2c], r14d` at 0xc20c31, the creation lock's wait), the reference, held
 * for the call, appended by FUN_00c238c0, the lock given back. */
void FUN_00c20c00(Object00c20c00 *holder, Counted00c238c0 *object)
{
    holder->array18.lock.lock();
    FUN_00c238c0(&holder->array18, Ref00503fb0<Counted00c238c0>(object));
    holder->array18.lock.unlock();
}
