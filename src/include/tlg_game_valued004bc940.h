/* src/include/tlg_game_valued004bc940.h: the entry of the table of soldier
 * states at 0x57d8730 (game region; docs/TARGETS.md). Every name here is
 * derived. */
#ifndef TLG_GAME_VALUED004BC940_H
#define TLG_GAME_VALUED004BC940_H

#include "tlg_game_name.h"

/* derived name: a value and its name, 8 bytes; built from the value and a
 * string the table copies (literal false): the value is stored, then the name
 * made (FUN_004bc940: `mov dword [entry], value` between the names' calls) */
struct Valued004bc940 { /* derived name */

    template <size_t N>
    Valued004bc940(int value_, const char (&string)[N]) : value(value_), name(string, false)
    {
    }

    int value; /* +0x0 */
    Name name; /* +0x4 */
};

#endif
