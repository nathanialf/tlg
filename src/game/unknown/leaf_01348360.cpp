/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_command003e4440.h"
#include "tlg_game_name.h"
#include "tlg_hks.h"

void FUN_00c91140(ArgumentReader00c8c290 *reader, Name *name); /* derived name */
void FUN_013493e0(Array05943280<Name> *names, const Name &name, int operation,
                  int index); /* derived name */
/* derived names: the game's kind of a script value by its type and Lua's
 * lua_next without its assertions, both read out of line
 * (leaf_00c91140.cpp); the link inlines them here */
int scriptKind(int type);
int nextEntryAt(lua_State *s, int index);

/* derived names: reads the reader's argument (at `index` of the state) into
 * an array of Names. A table is read only with the operation 2: each value
 * under a number key appended, read through the reader at -1 (its index put
 * back after). Any other value is read as one Name, starting from the
 * element at `element` for the operation 0, and the array changed by the
 * operation with it (FUN_013493e0: -3 to 3) */
/* module-only (round 1249C): equal in a mini with leaf_00c91140.cpp, leaf_013bcf40.cpp,
 * leaf_01344a20.cpp and leaf_013493e0.cpp: with add() out of line and seen by
 * the link, the loop's release keeps the index it read before the `lock xadd`
 * (0x134867b); without add()'s body it is read again (277/284) */
void FUN_01348360(ArgumentReader00c8c290 *reader, lua_State *state, Array05943280<Name> *names,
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
                Name name;
                FUN_00c91140(reader, &name);
                reader->index = saved;
                names->add(name);
            }
            pop(reader->state, 1);
        }
        return;
    }
    Name name = operation == 0 && element >= 0 && element < (int)names->size() ? names->at(element)
                                                                               : Name();
    FUN_00c91140(reader, &name);
    FUN_013493e0(names, name, operation, element);
}

void FUN_00c8d380(ArgumentReader00c8c290 *reader, float *value); /* derived name */
void FUN_01349750(Array05943280<float> *values, const float &value, int operation,
                  int index); /* derived name */

/* derived names: FUN_01348360 over floats: a table read with the operation
 * 2 appends each value under a number key (read through the reader at -1);
 * any other value is read as one float, starting from the element at
 * `element` for the operation 0 (else 0), and the array changed by the
 * operation with it (FUN_01349750) */
// NONMATCHING: 1 compile (round 1244C), module-only near form: in a mini with leaf_00c91140.cpp
// 216 of the first instructions equal, 1120 bytes against 1136. Left: the inlined add()'s growth
// looks the block's owner up with the null default (`movzx ecx, byte [rsi-0x10]; mov edi, 0; cmp
// ecx, 0xa; jne` at 0x1348ad7), where reallocateBlock folds it (the open split of
// tlg_game_block.h's reallocateOwnedBlock).
void FUN_013487c0(ArgumentReader00c8c290 *reader, lua_State *state, Array05943280<float> *values,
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
                float value;
                FUN_00c8d380(reader, &value);
                reader->index = saved;
                values->add(value);
            }
            pop(reader->state, 1);
        }
        return;
    }
    float value = operation == 0 && element >= 0 && element < (int)values->size()
                      ? values->at(element)
                      : 0.0f;
    FUN_00c8d380(reader, &value);
    FUN_01349750(values, value, operation, element);
}
