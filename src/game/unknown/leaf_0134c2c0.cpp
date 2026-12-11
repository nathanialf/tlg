/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_math.h"

/* derived name: two points are equal when their x, y and z are (the
 * searches at 0x134c370 and 0x134c4b0 compare three lanes: `vucomiss xmm0,
 * [rdi]; jne; vucomiss xmm1, [rdi+4]; jne; vucomiss xmm2, [rdi+8]; je`). It
 * belongs with Float4A (tlg_math.h); kept here until a module build can
 * check that header's includers. */
inline bool operator==(const Float4A &a, const Float4A &b)
{
    return a.x == b.x && a.y == b.y && a.z == b.z;
}

/* derived names: FUN_013493e0's operation over an array of points (a jump
 * table of seven, as FUN_01349750 over floats): -3 empties it, -2 removes
 * the first element equal to the value, -1 the element at the index, 0
 * assigns the value to the element at the index, 1 inserts the value at the
 * index (FUN_0134bc60 when it is not the end), 2 appends it, 3 appends it
 * unless an element equals it. An index outside the array changes nothing.
 * FUN_0134be00 calls it. */
// NONMATCHING: 12/239 for the base's 224, 889 bytes against 819, in the reader family's mini (round
// 1751E, one compile): the cases, the jump table and the calls are the base's; the differences are
// FUN_01349750's (leaf_01349750.cpp: the count held in one callee-saved register in the base, `mov
// ebx, [r15+8]`, and in a second one here; add()'s element copy) and the point's copy, which the
// base makes as one vector move (`vmovaps xmm0, [r14]; vmovaps [rcx+rax], xmm0` at 0x134c3ed) where
// Float4A's copy constructor moves four dwords. The body is here so that a module holding it and
// FUN_0134be00's knows the lists given to the vector reader are not captured (FUN_00334c40).
void FUN_0134c2c0(Array05943280<Float4A> *values, const Float4A &value, int operation,
                  int index) /* derived name */
{
    const int count = values->size();
    switch (operation) {
    case -3:
        values->clear(0);
        break;
    case -2: {
        const int found = values->indexOf(value);
        if (found >= 0)
            values->removeAt(found);
        break;
    }
    case -1:
        if (index >= 0 && index < count)
            values->removeAt(index);
        break;
    case 0:
        if (index >= 0 && index < count)
            values->at(index) = value;
        break;
    case 1:
        values->insert(index, value);
        break;
    case 2:
        values->add(value);
        break;
    case 3:
        values->addUnique(value);
        break;
    }
}
