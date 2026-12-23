/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object00481ec0.h"

extern const Name D_57d6b70; /* derived name */

void FUN_004ae460(Manager004ae010 *manager); /* derived name */

/* FUN_00481a70: an object added to the holder: the low five bits of the
 * numbers of the objects held make a mask, the first clear bit of it is the
 * new object's slot (-1 with all 32 taken); a reference to the object is
 * appended to the array at +0x18 (FUN_004a2d20, called with a temporary
 * reference), the count at +0x30 raised, the object's number set to the
 * slot plus the base at +0x34, which goes up by 32; then FUN_00481c10 with
 * the name at 0x57d6b70, the count at +0xc0 of the holder's +0x88 raised
 * and FUN_004ae460 on it. */
/* derived name: FUN_004a2d20 appends a reference to the array (tlg_game_array.h's
 * push; the growth is the header's); the body is FUN_001b59d0's byte for byte.
 * Never inlined (D106): the base's two call sites are calls in FUN_00481a70
 * (0x481b28, 0x481ba2), its only references (xref.py) */
NOINLINE void FUN_004a2d20(Array05943280<Ref00503fb0<SimpleSoldierAi2Ext>> *array,
                           const Ref00503fb0<SimpleSoldierAi2Ext> &value)
{
    array->push(value);
}

void FUN_00481a70(Object00481ec0 *holder, SimpleSoldierAi2Ext *object) /* derived name */
{
    u64 taken = 0;
    for (int i = 0; i < (int)holder->soldiers.size(); ++i) {
        SimpleSoldierAi2Ext *held = holder->soldiers[i].get();
        if (held)
            taken |= 1ull << (held->number3a0 & 31);
    }
    int slot = -1;
    bool found = false;
    for (int i = 0; i < 32 && !found; ++i) {
        found = (taken & (1ull << i)) == 0;
        if (found)
            slot = i;
    }
    FUN_004a2d20(&holder->soldiers, Ref00503fb0<SimpleSoldierAi2Ext>(object));
    ++holder->count30;
    const int number = slot + holder->next34;
    holder->next34 += 32;
    object->number3a0 = number;
    FUN_00481c10(holder, object, D_57d6b70);
    Manager004ae010 *manager = holder->unknown88;
    ++manager->unknownC0;
    FUN_004ae460(manager);
}
