/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_command003e4440.h"
#include "tlg_game_triple00d0da20.h"
#include "tlg_hks.h"

/* derived names: a point read from the reader's argument (0x13cb7b2, 0x13cb8fd; not written), and
 * the operation over an array of points (leaf_013b4990.cpp) */
void FUN_00c8e050(ArgumentReader00c8c290 *reader, Triple00d0da20 *value);
void FUN_013b4990(Array05943280<Triple00d0da20> *values, const Triple00d0da20 &value, int operation,
                  int index);
/* derived names: the game's kind of a script value by its type and Lua's
 * lua_next without its assertions, both read out of line
 * (leaf_00c91140.cpp); the link inlines them here */
int scriptKind(int type);
int nextEntryAt(lua_State *s, int index);

/* derived names: FUN_01348360 (leaf_01348360.cpp) over points of three floats: a table read with
 * the operation 2 appends each value under a number key (read through the reader at -1, from zeros,
 * 0x13cb8eb); any other value is read as one point, starting from the element at `element` for the
 * operation 0 (else zeros, 0x13cb799), and the array changed by the operation with it
 * (FUN_013b4990). Called from 0xe7c9a9 and 0x13ca2ce. */
// NONMATCHING: 1039 bytes for 1039, 260 of 262 instructions, 6 bytes differ (round 2940F, a mini). Left: the
// zeros of the second arm, a 4-byte store and an 8-byte one in the base (0x13cb799, 0x13cb7a0), an 8-byte and
// a 4-byte one in the build. The point made by one conditional expression is 99 of 262
void FUN_013cb600(ArgumentReader00c8c290 *reader, lua_State *state,
                  Array05943280<Triple00d0da20> *points, int index, int operation, int element)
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
                Triple00d0da20 point(0.0f, 0.0f, 0.0f);
                FUN_00c8e050(reader, &point);
                reader->index = saved;
                points->add(point);
            }
            pop(reader->state, 1);
        }
        return;
    }
    Triple00d0da20 point;
    if (operation == 0 && element >= 0 && element < (int)points->size())
        point = points->at(element);
    else
        point = Triple00d0da20(0.0f, 0.0f, 0.0f);
    FUN_00c8e050(reader, &point);
    FUN_013b4990(points, point, operation, element);
}
