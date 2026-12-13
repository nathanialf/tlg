/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object016ae7e0.h"

/* derived names: the record at +0x8 of the object the pointer at 0x57c9390
 * holds: three arrays with a lock each (the locks at +0x44, +0x5c and +0x74,
 * taken with the creation lock's wait at 0x846219, 0x8463b4 and 0x84649a):
 * the nodes of the objects of the class at 0x16aef38 (their appends by
 * FUN_0138e360), then their Type and SubType names (FUN_01344a20). */
struct Record057c9390_8 { /* derived name */
    u8 unknown0[0x30];
    Array01343a80<Ref00503fb0<Object016b9108>> nodes; /* +0x30 */
    Array01343a80<Name> types;                        /* +0x48 */
    Array01343a80<Name> subTypes;                     /* +0x60 */
};

struct Object057c9390 { /* derived name */
    u8 unknown0[0x8];
    Record057c9390_8 *unknown8; /* +0x8 */
};

extern Object057c9390 *D_57c9390;

void FUN_00818e60(Object016ae7e0 *self); /* derived name */

/* derived name: slot 7 of the vtable at 0x16aef38 (the class whose
 * destructors are leaf_00846b00.cpp's; its pointer at 0x16aef80): the slot 7
 * of 0x16ae7e0 first (FUN_00818e60, in line: the call to FUN_0081a930 at
 * 0x8461f8), then, when the object at 0x57c9390 has its record at +0x8,
 * the object's node, its Type and its SubType appended to the record's
 * three arrays, each under its array's lock. */
// NONMATCHING: in a mini with leaf_00818e60.cpp (and leaf_0139e0d0.cpp) 966 bytes for 1017, every
// block and call the base's (round 1840C): registers only. The base spills the record (rcx, then
// [rbp-0xa0] from 0x846221 to the third lock) and keeps the timeout's address in a register
// across the first two waits (`lea r13, [rbp-0x44]` at 0x84623d, `mov r8, r13`); this build keeps
// the record in r12 and makes the address again in each pass (`lea r8, [rbp-0x44]`), as the base
// itself does in slot 8 (0x846750, the record in r15). Lead: what raises the record's live range
// or lowers its weight before the first wait.
void FUN_008461b0(Object016ae7e0 *self)
{
    FUN_00818e60(self);
    if (Record057c9390_8 *record = D_57c9390->unknown8) {
        record->nodes.lock.lock();
        record->nodes.add(
            Ref00503fb0<Object016b9108>(static_cast<Object016b9108 *>(self->unknown28)));
        record->nodes.lock.unlock();
        record->types.lock.lock();
        record->types.add(self->Type);
        record->types.lock.unlock();
        record->subTypes.lock.lock();
        record->subTypes.add(self->name58);
        record->subTypes.lock.unlock();
    }
}

/* derived name: slot 8 of the vtable at 0x16aef38 (its pointer at
 * 0x16aef88): when the object at 0x57c9390 has its record at +0x8, the
 * object's node is looked for in the record's nodes (a reference held for
 * the search, 0x8465fa to 0x84668f) and, found, it and the names at its
 * index are taken out of the three arrays, each under its array's lock; then
 * the slot 8 of 0x16ae7e0 (FUN_00818e90: Flags_Temp zeroed, in line at
 * 0x846ace). */
// NONMATCHING: 328/336, 1348 bytes for 1348 (round 1840C, single-unit and in the mini with
// leaf_00818e60.cpp and leaf_0139e0d0.cpp): only the index's and the object's spills (`mov
// [rbp-0x84], esi; mov [rbp-0x98], rdi`, 0x8466a6) stored after the lock's `mov r13d, 1; xor eax,
// eax` where the base stores them first: FUN_00b739c0's and FUN_00c14bc0's residual
// (func_00b74520.cpp, func_00c15880.cpp). Class (S), a compiler residual (round 1842C): the
// register allocator leaves the base's order and the post-RA scheduler moves the stores, its
// store-to-barrier edge (the cmpxchg) having latency 0 where 3.9's addPredBarrier gives 1.
void FUN_008465b0(Object016ae7e0 *self)
{
    if (Record057c9390_8 *record = D_57c9390->unknown8) {
        int index = record->nodes.indexOf(
            Ref00503fb0<Object016b9108>(static_cast<Object016b9108 *>(self->unknown28)));
        if (index != -1) {
            record->nodes.lock.lock();
            record->nodes.removeAt(index);
            record->nodes.lock.unlock();
            record->types.lock.lock();
            record->types.removeAt(index);
            record->types.lock.unlock();
            record->subTypes.lock.lock();
            record->subTypes.removeAt(index);
            record->subTypes.lock.unlock();
        }
        self->Flags_Temp = 0;
    }
}
