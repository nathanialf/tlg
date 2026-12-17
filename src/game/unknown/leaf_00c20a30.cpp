/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_node.h"

/* derived names: an object counted by the references an array holds (the
 * count at +0x8, tlg_game_node.h's Ref00503fb0); FUN_00c23800 appends a
 * reference to the array (tlg_game_array.h's push; the growth is the
 * header's); the body is FUN_001b59d0's byte for byte. Never inlined
 * (D106): its only references are the two calls of FUN_00c20a30 (0xc20b49,
 * 0xc20bb5), which sees its body: the release after the call reads the
 * counter through the raise's address (`cmp dword ptr [rbx], 0xdeadc0de`
 * at 0xc20b56, rbx = the object + 8 from 0xc20b35), as only a callee known
 * not to keep the reference allows */
struct Counted00c23800 : Counted00c14bc0 { /* derived name */
};

NOINLINE void FUN_00c23800(Array05943280<Ref00503fb0<Counted00c23800>> *array,
                           const Ref00503fb0<Counted00c23800> &value) /* derived name */
{
    array->push(value);
}

/* derived name: appends a reference to the object to the array under the
 * array's lock (`lock cmpxchg [rdi+0x14], r13d` at 0xc20a65; the array
 * itself handed to FUN_00c23800, `mov rdi, [rbp-0xa0]` at 0xc20b3e);
 * FUN_00719c40 calls it at three sites (0x71d32b, 0x71da3c, 0x71e072) */
void FUN_00c20a30(Array01343a80<Ref00503fb0<Counted00c23800>> *array, Counted00c23800 *object)
{
    array->lock.lock();
    FUN_00c23800(array, Ref00503fb0<Counted00c23800>(object));
    array->lock.unlock();
}
