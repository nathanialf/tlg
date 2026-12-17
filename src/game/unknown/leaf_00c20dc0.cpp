/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_node.h"

/* derived names: an object counted by the references an array holds (the
 * count at +0x8, tlg_game_node.h's Ref00503fb0; its last reference destroys
 * it through slot 2, `call [rax+0x10]` at 0xc20f25) */
struct Counted00c23980 : Counted00c14bc0 { /* derived name */
};

/* derived name: FUN_00c23980 appends a reference to the array (tlg_game_array.h's
 * push; the growth is the header's); the body is FUN_001b59d0's byte for byte.
 * Never inlined (D106): the base's two call sites are calls in FUN_00c20dc0
 * (0xc20eca, 0xc20f31), its only references */
NOINLINE void FUN_00c23980(Array05943280<Ref00503fb0<Counted00c23980>> *array,
                           const Ref00503fb0<Counted00c23980> &value)
{
    array->push(value);
}

struct Object00c20dc0 { /* derived name */
    u8 unknown0[0x30];
    Array01343a80<Ref00503fb0<Counted00c23980>> array30; /* +0x30 */
};

/* derived name: appends a reference to the object to the holder's array
 * under the array's lock: the lock taken (`xor eax, eax; lock cmpxchg
 * [r15+0x44], r14d` at 0xc20df1, the creation lock's wait), the reference, held
 * for the call, appended by FUN_00c23980, the lock given back. */
void FUN_00c20dc0(Object00c20dc0 *holder, Counted00c23980 *object)
{
    holder->array30.lock.lock();
    FUN_00c23980(&holder->array30, Ref00503fb0<Counted00c23980>(object));
    holder->array30.lock.unlock();
}
