/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
/* NONMATCHING FUN_00215f30: the array assignment's copy loop (pre-screen 68/116: the base keeps the index in ecx and raises the reference in line); 4/116 in the module, not worked there. */
#include "tlg_types.h"
#include "tlg_game_array.h"
#include "tlg_game_node.h"

/* derived names: the record at +0x120 of the owner: an array of counted
 * references at +0x18 */
struct Holder00215f30 { /* derived name */
    u8 unknown0[0x18];
    Array05943280<Ref00503fb0<Object016b9108>> objects; /* +0x18 */
};

/* derived names: the owner: its kind at +0x8, the record at +0x120 */
struct Owner00215f30 { /* derived name */
    u8 unknown0[0x8];
    int kind; /* +0x8 */
    u8 unknownc[0x114];
    Holder00215f30 *holder; /* +0x120 */
};

/* derived name: an owner of kind 2 takes a copy of the array: its record's
 * array assigned from it (the assignment inlined: the elements released,
 * the capacity made the count, each reference copied) */
void FUN_00215f30(Owner00215f30 *owner,
                  const Array05943280<Ref00503fb0<Object016b9108>> &objects) /* derived name */
{
    if (owner->kind == 2)
        owner->holder->objects = objects;
}
