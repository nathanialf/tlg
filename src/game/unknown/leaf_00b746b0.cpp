/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_node.h"
#include "tlg_game_object00b72dd0.h"

/* derived names: FUN_00b746b0 appends a counted reference to the array at
 * 0x58354c0 (tlg_game_array.h's push), which the function reaches directly:
 * the file's own object (D17). The array is destroyed at exit, so the
 * counted class is one the references can release; it is this unit's own
 * (the count at +0x8; not traced further): the array's append over it has
 * this one caller, and the link inlines it here, where the append over a
 * class other units append too stays a call (FUN_0138e360). */
struct Counted00b746b0 : Counted00c14bc0 { /* derived name */
};

static Array05943280<Ref00503fb0<Counted00b746b0>> D_58354c0;

void FUN_00b746b0(const Ref00503fb0<Counted00b746b0> &value) /* derived name */
{
    D_58354c0.push(value);
}

/* derived names: room made for 20 references in the object's array at +0x88
 * and for 10 in this file's array at 0x58354c0, the object emptied
 * (FUN_00b72dd0), then a new Object016d0108 set in the reference at +0xa0.
 * Its one caller, FUN_001db8b0, is not traced. */
void FUN_00b72c10(Object00b72dd0 *self) /* derived name */
{
    self->unknown88.reserve(20);
    D_58354c0.reserve(10);
    FUN_00b72dd0(self);
    self->unknowna0.set(new Object016d0108);
}
