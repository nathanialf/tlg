/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_member057c9390_78.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b64f8.h"

/* derived names: FUN_00a51b00 appends a reference to an array of references
 * to Object016b64f8 (tlg_game_array.h's push; the growth is the header's);
 * the body is FUN_001b59d0's byte for byte. Called from 5 sites in 3
 * functions, each on one of the arrays of tlg_game_member057c9390_78.h:
 * FUN_00a48710 (0xa48d21, the elements of +0x258 put in +0x240),
 * FUN_00a50ca0 (0xa50dc1, 0xa50e31: the object it is given, in +0x270) and
 * FUN_00b4b730 (Object016b64f8's slot 7, itself in +0x258). Never inlined
 * (D106): every reference is a call. FUN_00a50ca0 and FUN_00b4b730 see its
 * body: the release after the call reads the counter through the raise's
 * address (`cmp dword ptr [rbx], 0xdeadc0de`, rbx = the object + 8;
 * `lea r15, [r13+8]` at 0xb4b882, read again at 0xb4b89d), as only a callee
 * known not to keep the reference allows */
NOINLINE void FUN_00a51b00(Array05943280<Ref00503fb0<Object016b64f8>> *array,
                           const Ref00503fb0<Object016b64f8> &value) /* derived name */
{
    array->push(value);
}

/* derived name: adds a reference to the object to the member's array at
 * +0x270 under the array's lock at +0x284 (`lock cmpxchg [r15+0x284]` at
 * 0xa50cd1, the array at `add r15, 0x270` 0xa50d95); FUN_00b4b950 (slot 8
 * of Object016b64f8) hands it the object at +0x78 of the one at 0x57c9390 */
void FUN_00a50ca0(Member057c9390_78 *member, Object016b64f8 *object)
{
    member->objects270.lock.lock();
    FUN_00a51b00(&member->objects270, Ref00503fb0<Object016b64f8>(object));
    member->objects270.lock.unlock();
}

struct Object057c9390 { /* derived name */
    u8 unknown0[0x78];
    Member057c9390_78 *unknown78; /* +0x78 */
};

extern Object057c9390 *D_57c9390;

/* derived names: slot 7 of Object016b64f8 (vtable 0x16b64f8, its address at
 * 0x16b6540): +0x180 set; an object with a line (+0x7c) and +0x184 clear,
 * while the object at +0x78 of the one at 0x57c9390 exists, is appended to
 * that one's array at +0x258 under the array's lock (FUN_00a51b00, the
 * reference raised after the lock is held, 0xb4b87a), then has_line cleared
 * and +0x80 set in one 8-byte store after the unlock (0xb4b926). The
 * array's address is taken before the lock, as the base does (`lea rdi,
 * [rcx+0x258]` at 0xb4b79b, ahead of the try's branch) */
// NONMATCHING: 73/130 single (525 bytes for 536; round 1964S, FUN_00a51b00's body in sight). The base threads the
// release's null test over the call (the null object's own call at 0xb4b901, the counter's address formed once,
// `lea r15, [r13+8]` 0xb4b882); here the value GVN forwards to the release is a phi of two bitcasts of this (the
// store duplicated into both lock exits by the first jump threading, the load typed Counted00c14bc0*), which LVI
// cannot see as null on the null edge, so the test stays after the call. Lead: what makes the forwarded value one
// SSA value (the store before the split, or the slot typed as the load).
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
