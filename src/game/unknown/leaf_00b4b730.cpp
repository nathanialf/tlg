/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_member057c9390_78.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b64f8.h"

struct Object057c9390 { /* derived name */
    u8 unknown0[0x78];
    Member057c9390_78 *unknown78;
};

extern Object057c9390 *D_57c9390;

/* derived name: appends a reference to the array (leaf_00a51b00.cpp) */
void FUN_00a51b00(Array05943280<Ref00503fb0<Object016b64f8>> *array,
                  const Ref00503fb0<Object016b64f8> &value);

/* derived names: slot 7 of Object016b64f8 (vtable 0x16b64f8, its address at
 * 0x16b6540): +0x180 set; an object with a line (+0x7c) and +0x184 clear,
 * while the object at +0x78 of the one at 0x57c9390 exists, is appended to
 * that one's array at +0x258 under the array's lock (FUN_00a51b00, the
 * reference raised after the lock is held, 0xb4b87a), then has_line cleared
 * and made_line set in one 8-byte store after the unlock (0xb4b926) */
// NONMATCHING: 73/130 in a mini with leaf_00a51b00.cpp and func_00c14bc0.cpp (525 bytes for 536; round 1854S): the
// order is the base's but (1) the registers: the base keeps the stack guard's address in rbx and the object in r13 and
// makes the exchange's 1 again at each try (`mov edx, 1` 0xb4b78a, `mov ecx, 1` 0xb4b852); here the 1 is held in r13d
// and the guard's address loaded again after the wait; (2) class R as FUN_008ee0f0's (leaf_008ee0f0.cpp): the base
// takes the counter's address once (`lea r15, [r13+8]` 0xb4b882) for the raise and the release and threads the
// release's null test over the call (the null object's own call at 0xb4b901); here the object is tested again.
void Object016b64f8::FUN_001af750()
{
    unknown180 = 1;
    if (!has_line || unknown184)
        return;
    Member057c9390_78 *member = D_57c9390->unknown78;
    if (!member)
        return;
    Array05943280<Ref00503fb0<Object016b64f8>> *objects = &member->objects258;
    member->objects258.lock.lock();
    FUN_00a51b00(objects, Ref00503fb0<Object016b64f8>(this));
    member->objects258.lock.unlock();
    has_line = 0;
    unknown80 = 1;
}
