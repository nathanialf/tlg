/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b1aa0.h"

/* derived name: the complete destructor: the object the reference at
 * 0x5823c28 holds flagged (bit 7 of +0x24) and the reference emptied by
 * compare-and-swap, the records at +0x10 destroyed and their block given
 * back, the entries at 0x5823c30 emptied (FUN_009f9430); then the members
 * go, last first. FUN_009f9410, slot 1, is the deleting one. The destructor
 * is the class's key function, so this file emits the vtable. */
// NONMATCHING: the records' clear(): the base's reallocation looks the owner up from the
// block's tag with a null default (`movzx ecx, byte [rsi-0x10]; xor edi, edi; cmp ecx, 0xa;
// jne` at 0x9f8f15), the parked null-arm class (NOTES, rounds 315E to 334C); the rest of the
// single-file build is the base's instruction for instruction
Object016b1aa0::~Object016b1aa0()
{
    if (Source00d47a90 *object = D_5823c28.get()) {
        object->flags24 |= 0x80;
        D_5823c28.clear();
    }
    records10.clear();
    FUN_009f9430();
}
