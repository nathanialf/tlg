/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_triple00d0da20.h"

/* the append, compiled in its own unit (leaf_00d0da20.cpp) and called here
 * (`jmp 0xd0da20` for the append and for an insert at the count) */
extern template unsigned Array05943280<Triple00d0da20>::add(const Triple00d0da20 &);

/* derived names: FUN_013493e0's operation over an array of Triples (a jump
 * table of seven at 0x1559bb0): -3 empties it, -2 removes the first element
 * equal to the value, -1 the element at the index, 0 assigns the value to
 * the element at the index, 1 inserts the value at the index, 2 appends it,
 * 3 appends it unless an element equals it. An index outside the array
 * changes nothing. */
// NONMATCHING: 925 bytes against 943 (5 compiles; probe with leaf_00d0da20.cpp the same), every case's form as the
// base's: insert equal since tlg_game_array.h works its byte count out before the count is raised. Left: case 3's
// append reads value.y and value.z through two registers the base sets before the search and on the empty path (`lea
// r13, [r14+4]; lea r12, [r14+8]`, a phi of the two addresses: GVN's scalar PRE of a GEP that sat in the append's first
// block, GVN.cpp:2469), where this build folds them into the copy's loads (+18 bytes, the block order after); case -1
// loads the block into rcx where the base has rax (`mov rax, [r15]; mov ecx, r12d`); case -2 schedules its `add eax,
// -0xc` after `inc rcx`, not after `add rdi, 0xc`. Next: where the base's append block got the GEPs before the growth
// (the copy's addresses formed before `++count`), read from an IR dump of case 3.
void FUN_013b4990(Array05943280<Triple00d0da20> *values, const Triple00d0da20 &value, int operation,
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
        if (!values->contains(value))
            values->push(value);
        break;
    }
}
