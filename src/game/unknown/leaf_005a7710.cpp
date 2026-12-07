/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016ab930.h"

/* FUN_005a7710: both appends grow through the block's own owner (the
 * header byte tested against 0xa: pushOwned) */
// NONMATCHING: 694 bytes for 683 in a mini with leaf_0135c310.cpp (703 single: the record's
// names are forwarded past the growth only where the destructor FUN_0135c310 is seen not to
// capture the record). The element's copy and the frame (0x68) are the base's. Left: the
// registers: the build keeps the name table's address (0x17ac870) in rbx across the record and
// `this` in r15 (the old count spilled), where the base keeps `this` in rbx and the count in r15
// and loads the table's address again (`lea rdi`) at each raise.
void Object016ab930::add(Name first, Name second, Name third)
{
    Names0135c310 names = {first, second, third};
    names28.pushOwned(names);
    entries40.pushOwned(Entry016ab930());
}
