/* src/include/tlg_game_slots00370c20.h: a set of numbered names (game
 * region; docs/TARGETS.md): FUN_00370c20 takes the first free number of the
 * mask at +0x18, makes "<base>_<number>" from the name at +0x20 and appends
 * it to the slots at +0x0 (FUN_00370820 and FUN_00370e40 call it). Every
 * name here is derived. */
#ifndef TLG_GAME_SLOTS00370C20_H
#define TLG_GAME_SLOTS00370C20_H

#include "tlg_game_array01343a80.h"
#include "tlg_game_name.h"

/* a numbered name: the name, its number and a word cleared when it is made
 * (24 bytes, 0x370dce to 0x370dde) */
struct Slot00370c20 /* derived name */
{
    Slot00370c20() : number(0), unknown10(0) {}

    Name name;     /* +0x0 */
    u64 number;    /* +0x8 */
    u64 unknown10; /* +0x10: not traced */
};

struct Slots00370c20 /* derived name */
{
    Array01343a80<Slot00370c20>
        slots; /* +0x0: its lock word made free by the controller's constructor */
    u64 used;  /* +0x18: bit n set while number n is taken */
    Name base; /* +0x20 */
};

Name *FUN_00370c20(Slots00370c20 *slots); /* derived name */

#endif
