/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_node.h"

/* derived name: the node FUN_005c1550 walks (its children at +0x58, their
 * count at +0x60); not traced here */
struct Node005c1550;

/* derived names: a pointer at +0x28 and an array of counted references at
 * +0x38; the rest and the referenced class are not traced */
struct Object005c13f0 /* derived name */
{
    u8 unknown0[0x28];
    Node005c1550 *unknown28; /* +0x28 */
    u8 unknown30[0x8];
    Array05943280<Ref00503fb0<Object016b9108>> array38; /* +0x38 */
};

/* derived name: fills the array from the node and, by its own call at
 * 0x5c170e, from the nodes under it; not traced */
void FUN_005c1550(Array05943280<Ref00503fb0<Object016b9108>> *array, Node005c1550 *node);

/* derived name: the array emptied and its block given back (the array's
 * clear() in line), then filled again from the node at +0x28 by
 * FUN_005c1550, a tail call with the array's address kept across the
 * emptying */
void FUN_005c13f0(Object005c13f0 *self)
{
    self->array38.clear();
    FUN_005c1550(&self->array38, self->unknown28);
}
