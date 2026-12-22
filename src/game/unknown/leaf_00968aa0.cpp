/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_object016b1208.h"
#include "tlg_game_objects057c9390.h"

/* derived name: FUN_00951f30 appends a reference to a particle instance set
 * to an array of them: tlg_game_array.h's push, instantiated here (the
 * growth is the header's); the body is FUN_001b59d0's byte for byte. Its
 * only references are the two calls of FUN_00968aa0 (0x968c90, 0x968d01),
 * which sees its body: the release after the call reads the counter through
 * the raise's address (`cmp dword ptr [rbx], 0xdeadc0de` at 0x968c9d, rbx =
 * the set + 8 from 0x968c80), as only a callee known not to keep the
 * reference allows */
template void Array05943280<Ref00503fb0<Object016ccdf0>>::push(const Ref00503fb0<Object016ccdf0> &);

/* slot 7 (0x16b1250): the set puts itself on the registry's waiting sets
 * once, under the array's lock (addPending) */
void Object016b1208::FUN_001af750()
{
    D_57c9390->unknowna8->addPending(this);
}
