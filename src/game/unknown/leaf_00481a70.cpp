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
// NONMATCHING: the search for the first clear bit. The base carries the
// mask's bit across a block as a byte (`setne dl` beside the select, `test
// dl, dl; jne` after `cmp ecx, 0x1f; jg`); the build tests the masked value
// again (`test rdx, rdx; jne`): 399 bytes for 415. The first loop, the
// append and the tail are the base's.
void FUN_00481a70(Object00481ec0 *holder, Object00431030 *object) /* derived name */
{
    u64 taken = 0;
    for (int i = 0; i < (int)holder->soldiers.size(); ++i) {
        Object00431030 *held = holder->soldiers[i].get();
        if (held)
            taken |= 1ull << (held->number3a0 & 31);
    }
    int slot = -1;
    int i = 0;
    bool used;
    do {
        used = (taken & (1ull << i)) != 0;
        if (!used)
            slot = i;
        ++i;
    } while (i < 32 && used);
    holder->soldiers.push(Ref00503fb0<Object00431030>(object));
    ++holder->count30;
    const int number = slot + holder->next34;
    holder->next34 += 32;
    object->number3a0 = number;
    FUN_00481c10(holder, object, D_57d6b70);
    Manager004ae010 *manager = holder->unknown88;
    ++manager->unknownC0;
    FUN_004ae460(manager);
}
