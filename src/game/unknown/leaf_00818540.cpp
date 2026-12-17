/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_node.h"

/* derived names: an object counted by the references an array holds (the
 * count at +0x8, tlg_game_node.h's Ref00503fb0); FUN_00818130 appends a
 * reference to the array (tlg_game_array.h's push; the growth is the
 * header's); the body is FUN_001b59d0's byte for byte. Never inlined
 * (D106): its only references are five calls, from FUN_008178a0 (three)
 * and FUN_00818540 (0x818661, 0x8186d1), which sees its body: the release
 * after the call reads the counter through the raise's address (`cmp
 * dword ptr [rbx], 0xdeadc0de` at 0x81866e, rbx = r14 + 8 from 0x818651),
 * as only a callee known not to keep the reference allows */
struct Counted00818130 : Counted00c14bc0 { /* derived name */
};

NOINLINE void FUN_00818130(Array05943280<Ref00503fb0<Counted00818130>> *array,
                           const Ref00503fb0<Counted00818130> &value) /* derived name */
{
    array->push(value);
}

/* derived names: the member at +0x50 of the object at 0x57c9390: the
 * objects handed to FUN_00818540 at +0x2f8, under the array's lock at
 * +0x30c (`lock cmpxchg [r15+0x30c]` at 0x818579, the array at `add r15,
 * 0x2f8` 0x818635) */
struct Member057c9390_50 { /* derived name */
    u8 unknown0[0x2f8];
    Array01343a80<Ref00503fb0<Counted00818130>> objects; /* +0x2f8 */
};

struct Object057c9390 { /* derived name */
    u8 unknown0[0x50];
    Member057c9390_50 *unknown50; /* +0x50 */
};

extern Object057c9390 *D_57c9390;

/* derived name: adds a reference to the object to the array of the member
 * at +0x50 of the object at 0x57c9390, under the array's lock (the member
 * read once, before the lock: `mov r15, [rax+0x50]` at 0x818573) */
void FUN_00818540(Counted00818130 *object)
{
    Member057c9390_50 *member = D_57c9390->unknown50;
    member->objects.lock.lock();
    FUN_00818130(&member->objects, Ref00503fb0<Counted00818130>(object));
    member->objects.lock.unlock();
}
