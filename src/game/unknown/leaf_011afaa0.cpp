/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object0143e060.h"
#include "tlg_game_placeframe.h"

/* derived name: the keys' frames made from the first frame of each key's set,
 * given in its parent's space: the first key placed by `frame`, each other by
 * the key before it */
// NONMATCHING: 626 of 626 bytes, 146/148 (round 2180C, 2 compiles): only the two instructions in front of the
// loop change places: the base has the placed rotation's address first (0x11afbc4), then the index's 1 (0x11afbc9).
// The rotation's address is the last instruction of the loop's front block, so the 1 the index takes ties with it in
// the selection's source order (SelectionDAGBuilder.cpp, ++SDNodeOrder); one instruction after it breaks the tie. A
// debug value does that: item 6 of the compiler study's question of debug information in the game line. Seven
// functions of the base have this order and none of them is a row.
void Object016d6408::placeKeys(const Frame016c1128 &frame) /* derived name */
{
    place(frames40.at(0), frame, sets28.at(0).frames.at(0));
    /* the index is unsigned, as the count: i and i - 1 are sign-extended again
     * at every turn (0x11afbd4, 0x11afbef) */
    for (unsigned i = 1; i < count; ++i)
        place(frames40.at(i), frames40.at(i - 1), sets28.at(i).frames.at(0));
}
