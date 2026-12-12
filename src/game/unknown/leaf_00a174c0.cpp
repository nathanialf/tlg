/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016ce208.h"

/* derived names (tlg_game_object016ce208.h): every record whose Name is
 * `name` takes `value` among its states (the count read again after each add,
 * the walk not stopped at the first); with none, a record is made, held by
 * a reference while it is given the name and the value and appended to the
 * array (FUN_00a18d00), then the reference dropped. The record's type is
 * the registered "GameProgress_Breakable_Val" (0x5826ea0, read at 0xa1753e).
 * The reference is made from the factory's call itself: it is live across
 * the call, so the empty name's temporary has its own slot below it
 * (`lea rdx, [rbp-0x40]` at 0xa17545, the reference at -0x38), and the
 * release reads it again after the append (`mov r14, [rbp-0x38]; test r14,
 * r14` at 0xa175e6). The walk's index is declared before the flag
 * (`xor ebx, ebx; xor ecx, ecx` at 0xa174f6) and is unsigned under at()'s
 * signed index (`movsxd rdx, ebx` ... `inc ebx; cmp ebx, eax; jb`). */
void Object016ce208::FUN_00a174c0(const Name &name, const Name &value)
{
    unsigned i;
    int found = 0;
    for (i = 0; i < array28.size(); ++i) {
        Record016ce208 *record = array28.at(i);
        if (record->name == name) {
            record->states.addUnique(value);
            found = 1;
        }
    }
    if (found)
        return;
    Ref00503fb0<Record016ce208> reference(
        static_cast<Record016ce208 *>(FUN_00cbc5a0(D_5945a38, D_5826ea0, Name(), 0)));
    Record016ce208 *record = reference.get();
    record->name = name;
    record->states.addUnique(value);
    array28.push(reference);
}
