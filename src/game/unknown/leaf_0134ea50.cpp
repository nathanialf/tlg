/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_command003e4440.h"
#include "tlg_hks.h"

/* derived names: FUN_013493e0's operation over an array of 4-byte values
 * compared whole (`cmp dword [rax+rdi*4], edx`; a jump table of seven at
 * 0x1558188): -3 empties it, -2 removes the first element equal to the
 * value, -1 the element at the index, 0 assigns the value to the element
 * at the index, 1 inserts the value at the index, 2 appends it, 3 appends
 * it unless an element equals it. An index outside the array changes
 * nothing. FUN_0134e5d0 calls it. */
// NONMATCHING: 168/250 single-unit, 4 to 6 bytes short (one compile; FUN_013b4990's template as it stands). Left, as in
// FUN_013b4990: case -1 forms the block in rcx and the index in eax (base rax, ecx); the tails after the growth are
// laid out apart (the base duplicates the append's two-instruction copy into each growth path and loads insert's value
// before the block after the memmove, `mov eax, [r14]; mov rcx, [r12]`). 0x13b3d80's code is the same, byte for byte, over
// another element type: one source serves both.
void FUN_0134ea50(Array05943280<int> *values, const int &value, int operation,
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

/* derived names: the game's kind of a script value by its type and Lua's
 * lua_next without its assertions, both read out of line
 * (leaf_00c91140.cpp); the link inlines them here */
int scriptKind(int type);
int nextEntryAt(lua_State *s, int index);

/* derived names: FUN_01348360 over ints (FUN_00c8cb60 reads one with no
 * value names, FUN_0134ea50 is the operation): a table read with the
 * operation 2 appends each value under a number key (read through the
 * reader at -1); any other value is read as one, starting from the element
 * at `element` for the operation 0 (else 0), and the array changed by the
 * operation with it; the table's entries popped from the state itself
 * (`add [state+0x48], -0x10` through r14, the state parameter, where
 * FUN_013487c0 pops through the reader's state) */
/* module-only (round 1395S): equal in a mini with leaf_00c91140.cpp, leaf_013bcf40.cpp,
 * leaf_01344a20.cpp and leaf_013493e0.cpp */
void FUN_0134e5d0(ArgumentReader00c8c290 *reader, lua_State *state, Array05943280<int> *values,
                  int index, int operation, int element)
{
    if (scriptKind(typeAtUnchecked(state, index)) == 4) {
        if (operation != 2)
            return;
        pushNil(state);
        while (nextEntryAt(state, index - 1)) {
            HksObject *key;
            if (!indexToHksObjectUnchecked(state, -2, &key) && FUN_00db70c0(state, key)) {
                const int saved = reader->index;
                reader->index = -1;
                int value;
                FUN_00c8cb60(reader, &value, 0);
                reader->index = saved;
                values->pushOwned(value);
            }
            pop(state, 1);
        }
        return;
    }
    int value =
        operation == 0 && element >= 0 && element < (int)values->size() ? values->at(element) : 0;
    FUN_00c8cb60(reader, &value, 0);
    FUN_0134ea50(values, value, operation, element);
}
