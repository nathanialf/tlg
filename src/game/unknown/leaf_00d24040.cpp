/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_node.h"

/* the references' emptying is compiled once, in its own unit (leaf_0134f620.cpp) */
extern template void Array05943280<Ref00503fb0<Object016b9108>>::clear(unsigned);

/* derived names: the object as FUN_00d24040 sets it: four ints from
 * +0x50, the references from +0x68 (an array, as leaf_00d24340.cpp reads
 * the same object's +0x68) and one more reference at +0x80; called by
 * FUN_00958ef0 with nothing and by FUN_00cc8100 with one reference */
struct Object00d24040 { /* derived name */
    u8 unknown0[0x50];
    int unknown50;                                           /* +0x50 */
    int unknown54;                                           /* +0x54 */
    int unknown58;                                           /* +0x58 */
    int unknown5c;                                           /* +0x5c */
    u8 unknown60[0x8];                                       /* +0x60 */
    Array05943280<Ref00503fb0<Object016b9108>> references68; /* +0x68 */
    Ref00503fb0<Object016b9108> reference80;                 /* +0x80 */
};

/* derived names: the four ints set (the fifth and seventh arguments at
 * +0x50 and +0x54, the sixth and eighth at +0x58 and +0x5c), the reference
 * at +0x80 set to the object given, and the array made as many empty
 * references as the count, each then set to the list's object of its
 * index */
void FUN_00d24040(Object00d24040 *self, Object016b9108 *object, Object016b9108 *const *list,
                  unsigned count, int first, int second, int third, int fourth) /* derived name */
{
    self->unknown50 = first;
    self->unknown58 = second;
    self->unknown54 = third;
    self->unknown5c = fourth;
    self->reference80.set(object);
    self->references68.setSize(count);
    for (unsigned i = 0; i != count; ++i)
        self->references68.at(i).set(list[i]);
}
