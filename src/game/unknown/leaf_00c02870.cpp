/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_libc.h"
#include "tlg_device_thunk.h"
#include "tlg_game_node585ec0.h"

#include <new>

/* derived names: one of the sixteen 0xe8-byte records of State00c02870:
 * cleared whole by its constructor, then seven floats at +0xc made the
 * largest float */
struct Record00c02870 { /* derived name */

    Record00c02870()
    {
        memset(this, 0, sizeof(*this));
        for (int i = 0; i < 7; ++i)
            limits[i] = 3.40282347e+38f;
    }

    u8 unknown0[0xc];
    float limits[7];     /* +0xc */
    u64 unknown28[0x18]; /* +0x28: 8-byte aligned (the records start at +0x350) */
};

/* derived names: the 0x11e0-byte value a node of this kind keeps in the
 * device's list (FUN_00c04590 copies one whole): the time FUN_00bde500
 * reads at +0x0, the two children it picks at +0x4 and +0x8, two more
 * indices, four floats, a vector of three -1.0, five floats, 0x300 bytes
 * cleared, a count, sixteen records and an index and a pointer after them */
struct State00c02870 { /* derived name */

    State00c02870() : time(0.0f), first(-1), second(-1), unknownc(-1), unknown10(-1)
    {
        for (int i = 0; i < 4; ++i)
            unknown18[i] = 0.0f;
        unknown28.x = -1.0f;
        unknown28.y = -1.0f;
        unknown28.z = -1.0f;
        unknown348 = 0;
        for (int i = 0; i < 5; ++i)
            unknown34[i] = 0.0f;
        unknown11d0 = -1;
        memset(unknown48, 0, sizeof(unknown48));
        unknown11d8 = 0;
    }

    float time;                 /* +0x0 */
    int first;                  /* +0x4 */
    int second;                 /* +0x8 */
    int unknownc;               /* +0xc */
    int unknown10;              /* +0x10 */
    int unknown14;              /* +0x14: not set by the constructor */
    float unknown18[4];         /* +0x18 */
    Vector583950 unknown28;     /* +0x28 */
    float unknown34[5];         /* +0x34 */
    u8 unknown48[0x300];        /* +0x48 */
    int unknown348;             /* +0x348 */
    Record00c02870 records[16]; /* +0x350 */
    int unknown11d0;            /* +0x11d0 */
    void *unknown11d8;          /* +0x11d8 */
};

/* derived names: a handler whose address FUN_00525530 (lea at 0x5258dd),
 * FUN_0058c760, FUN_00be6da0 and FUN_00c04990 take: asks the device at +0xf0
 * for a 0x11e0-byte value for its node, builds it there and has
 * FUN_00bde500 pick the node's two children for the time 0, then dispatches
 * every child of the node; returns 0. Handler unknown. */
// NONMATCHING: 4/254 single-file by position, 1800 bytes against 1806; the
// layout, the stores and the loop are the base's (round 1764D, 3 compiles
// and 1 IR read). What remains, in the function's order: (1) the base keeps
// both index addresses in callee-saved registers before the constructor's
// stores (`lea r12, [rbx+4]; lea r13, [rbx+8]`, `push r13; push rax`) and
// makes the cleared block's address as `mov rdi, rbx` ... `add rdi, 0x48`;
// the build makes `lea rdi, [rbx+0x48]` and the second index address after
// the memset call (`mov rcx, rbx; add rcx, 8`): the base's three addresses
// are computed in a block before the block of the two calls (an add whose
// copy to the argument register is in another block is not made a lea);
// (2) the seven largest-float stores of a record: the base merges +0x20
// and +0x24 and leaves +0x1c (`V@c d@1c Q@20`), the build merges +0x1c and
// +0x20; and the vectoriser's 16-store windows fall one store later in the
// build (base: no scalar store to the value before the records in their
// block; build: the time's store). Lead for both: the time's store and the
// index addresses sit in a block of their own before the records in the
// base's IR: how the source splits them is not found. The children are
// read through a cast between two node models (Child585ec0, Node583950): no
// row from this unit as it stands.
int FUN_00c02870(DeviceOwner583950 *self, Node585ec0 *node) /* derived name */
{
    void *slot = self->device->vtable->method0(self->device, node, 0x11e0);
    if (slot) {
        State00c02870 *state = new (slot) State00c02870;
        FUN_00bde500(node, state, &state->first, &state->second);
    }
    const Ref00503fb0<Child585ec0> *end = node->children + static_cast<unsigned>(node->count);
    for (const Ref00503fb0<Child585ec0> *child = node->children; child != end; ++child)
        self->dispatch(reinterpret_cast<Node583950 *>(child->get()));
    return 0;
}
