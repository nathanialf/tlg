/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016a86d8.h"

/* derived name: the part's constructor (Object016a86d8's constructor calls
 * it nine times): the box empty, the array empty with its owner's index,
 * then the body: the other fields zero and the array made one entry long */
// NONMATCHING: single-unit the array's owner index is a call (currentHeapIndex, leaf_0139e0d0.cpp's, which only the module's link stage inlines), so the unit cannot show the base's form; around the call the stores are the base's in order and width. One residual besides: the entry's constructor loop stores the vector at +0x30 before the one at +0x10 and the byte at +0x20 in the base (`vmovaps [rdx+rcx+0x30]` at 0x33a548), +0x10, +0x20, +0x30 here (MemCpyOpt sorts the ranges of one scan). Lead: the vector at +0x30 zeroed by a member of its own class, compiled to a memset before it is inlined (as Triple0033a440::clear is), which then stays ahead of the range made of +0x10 and +0x20. Untested in the module.
Member0033a440::Member0033a440() : min10(1e9f, 1e9f, 1e9f, 1.0f), max20(-1e9f, -1e9f, -1e9f, 1.0f)
{
    unknown0 = 0;
    unknown8 = 0;
    unknown68 = 0;
    unknown60 = 0;
    unknown30.clear();
    entries48.resize(1);
}
