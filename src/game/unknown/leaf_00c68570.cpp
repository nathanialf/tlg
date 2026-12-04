/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_game_array.h"
#include "tlg_game_node.h"
#include "tlg_game_object01388080.h"
#include "tlg_game_record013a9af0.h"

/* derived name: the class of the object the game's +0x38 holds at +0x30,
 * one over the reference's (`cmp rcx, rbx` at 0xc68664, the new pointer
 * first); not traced */
struct Object00c68570 : Object016b9108 {};

struct Object05938c40_38 { /* derived name */
    u8 unknown0[0x30];
    Object00c68570 *unknown30; /* +0x30 */
};

/* derived name: the object at +0x30: a reference at +0x40 */
struct Target00c68570 { /* derived name */
    u8 unknown0[0x40];
    AtomicRef0045c470<Object016b9108> held40; /* +0x40 */
};

/* derived names: FUN_00d3b1c0's object: a target at +0x30, a pointer
 * handed on at +0x38 and the records at +0x40; the rest is not traced */
struct Owner00c68570 { /* derived name */
    u8 unknown0[0x30];
    Target00c68570 *target;                /* +0x30 */
    void *unknown38;                       /* +0x38 */
    Array05943280<Record013a9af0> records; /* +0x40 */
};

/* derived name: each record handed to FUN_00d2fa60 (its two objects as a
 * pair of pointers, the count read once), the records destroyed and their
 * count cleared, then the target's reference set to the object the game's
 * +0x38 holds */
void FUN_00c68570(Owner00c68570 *self, Owner00d2fa60 *owner) /* derived name */
{
    const unsigned count = self->records.size();
    for (unsigned i = 0; i < count; ++i) {
        const Record013a9af0 &record = self->records.at(i);
        const Held00d2fa60 held = {record.held0.get(), record.held8.get()};
        FUN_00d2fa60(owner, record.name30, record.unknown38, record.unknown3a, self->unknown38,
                     held, record.vectors, record.unknown34);
    }
    self->records.removeAll();
    self->target->held40.set(D_5938c40->unknown38->unknown30);
}
