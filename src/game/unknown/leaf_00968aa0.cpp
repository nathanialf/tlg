/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_object016b1208.h"
#include "tlg_game_objects057c9390.h"

/* derived name: appends a reference to the particle instance set to the
 * registry's waiting sets (tlg_game_array.h's push; the growth is the
 * header's); the body is FUN_001b59d0's byte for byte. Never inlined
 * (D106): its only references are the two calls of FUN_00968aa0 (0x968c90,
 * 0x968d01), which sees its body: the release after the call reads the
 * counter through the raise's address (`cmp dword ptr [rbx], 0xdeadc0de` at
 * 0x968c9d, rbx = the set + 8 from 0x968c80), as only a callee known not
 * to keep the reference allows */
NOINLINE void FUN_00951f30(Array05943280<Ref00503fb0<Object016ccdf0>> *array,
                           const Ref00503fb0<Object016ccdf0> &value) /* derived name */
{
    array->push(value);
}

/* slot 7 (0x16b1250): the set puts itself on the registry's waiting sets
 * once, under the array's lock (0x968adf to 0x968d17): the array searched
 * for a reference to it first, then a reference appended if none was
 * found.
 * NONMATCHING: 161/172, 674 B: the search's result is a byte in the base,
 * true unless found (`mov r14b, 1` at 0x968bbb, `xor r14d, r14d` on the
 * found exit at 0x968bef); here the index (-1 or i) is kept and tested
 * after the release. `!contains()` gives the byte with the found polarity
 * (70/173, 658 B): InstCombine's br (not X) swap (before the inliner) */
void Object016b1208::FUN_001af750()
{
    Member057c9390_a8 *registry = D_57c9390->unknowna8;
    registry->pending70.lock.lock();
    if (registry->pending70.indexOf(Ref00503fb0<Object016ccdf0>(this)) < 0)
        FUN_00951f30(&registry->pending70, Ref00503fb0<Object016ccdf0>(this));
    registry->pending70.lock.unlock();
}
