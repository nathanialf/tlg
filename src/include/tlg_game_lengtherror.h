/* src/include/tlg_game_lengtherror.h: the string length error the game's
 * string functions raise (leaf_004cdc70.cpp), declared once for its callers. */
#ifndef TLG_GAME_LENGTHERROR_H
#define TLG_GAME_LENGTHERROR_H

/* derived name: raises the C++ library's length error with "string too long"
 * (std::_Xlength_error). It does not return: the base follows every call of
 * 0x4cdc70 with ud2 (0x4cdb54 in FUN_004cda20, and in FUN_00a282d0), and
 * [[noreturn]] is the language's statement of that fact; a call followed by
 * unreachable stays a call (InlineCost.cpp:1127 gives it a threshold of 0). */
[[noreturn]] void FUN_004cdc70();

#endif
