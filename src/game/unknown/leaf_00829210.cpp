/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_node.h"

/* derived names: an object counted by the references an array holds (the
 * count at +0x8, tlg_game_node.h's Ref00503fb0); FUN_00829810 appends a
 * reference to the array (tlg_game_array.h's push; the growth is the
 * header's); the body is FUN_001b59d0's byte for byte. Never inlined
 * (D106): the base's two call sites are calls in FUN_00829210 (0x829331,
 * 0x8293a1), its only references */
struct Counted00829810 : Counted00c14bc0 { /* derived name */
};

NOINLINE void FUN_00829810(Array05943280<Ref00503fb0<Counted00829810>> *array,
                           const Ref00503fb0<Counted00829810> &value) /* derived name */
{
    array->push(value);
}

/* derived names: the objects FUN_00822af0 hands over (slot 8 of eight
 * vtables, leaf_00822af0.cpp), counted by the array's references */
struct Object00822af0 : Counted00829810 { /* derived name */
};

/* derived names: the member at +0x68 of the object at 0x57c9390: the
 * objects handed to FUN_00829210 at +0xa0, under the array's lock at +0xb4
 * (`lock cmpxchg [r15+0xb4]` at 0x829241, the array at `add r15, 0xa0`) */
struct Member057c9390_68 { /* derived name */
    u8 unknown0[0xa0];
    Array01343a80<Ref00503fb0<Counted00829810>> objects; /* +0xa0 */
};

/* derived name: adds a reference to the object to the member's array under
 * the array's lock */
void FUN_00829210(Member057c9390_68 *member, Object00822af0 *object)
{
    member->objects.lock.lock();
    FUN_00829810(&member->objects, Ref00503fb0<Counted00829810>(object));
    member->objects.lock.unlock();
}
