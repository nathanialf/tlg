/* src/include/tlg_game_namedslot016c2a90.h: a table of names and the slot
 * each goes to (game region; docs/TARGETS.md), read by FUN_00fe9ad0 and its
 * copy FUN_012561a0. Every name here is derived. */
#ifndef TLG_GAME_NAMEDSLOT016C2A90_H
#define TLG_GAME_NAMEDSLOT016C2A90_H

/* derived names: one row: the string of a name and the slot of the array it
 * is stored at (16 bytes) */
struct NamedSlot016c2a90 { /* derived name */
    const char *string;
    int slot; /* +0x8 */
};

#endif
