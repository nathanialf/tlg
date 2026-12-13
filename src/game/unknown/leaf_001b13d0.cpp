/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_name.h"
#include "tlg_game_object016c7020.h"
#include "tlg_hks.h"
#include "tlg_hks_string.h"
#include "tlg_lua_bindings.h"

/* derived names: set once the ledge bits are fixed (no store to it in this
 * function), and the table of flag names as leaf_013668d0.cpp's at 0x5945e00 */
extern int D_5945e90;             /* derived name */
extern Object016c7020 *D_5945e00; /* derived name */

/* Lua's lua_next without its assertions (leaf_00c91140.cpp, inlined at its
 * calls by the link) */
int nextEntryAt(lua_State *s, int index);

/* derived name: whether a value is a structure (12) or a table (5) */
static inline bool isTable(const HksObject *value)
{
    const int type = value->type & 0xf;
    return type == 12 || type == 5;
}

/* derived name: Lua's lua_getfield(state, -1, k): the table on the top read
 * before the key is pushed, the key replaced by its value */
static inline void getField(lua_State *state, const char *k)
{
    const HksObject table = state->top[-1];
    pushString(state, k);
    const HksObject field = FUN_00db8210(state, table, state->top[-1]);
    HksObject *top = state->top - 1;
    *top = field;
    state->top = top + 1;
}

/* derived name: the string on the stack's top (a string or a number,
 * lua_isstring) as a hashed string, popped; else the empty string with no
 * hash and the mark of no string, the value left on the stack */
static inline HashedString popString(lua_State *state)
{
    HksObject *value;
    if (!indexToHksObjectUnchecked(state, -1, &value)) {
        const int type = value->type & 0xf;
        if (type == 3 || type == 4) {
            HashedString string;
            FUN_00e81bd0(&string, state, -1);
            pop(state, 1);
            return string;
        }
    }
    const HashedString empty = {"", 0, 0, 1};
    return empty;
}

/* the script C function "InitLedgeBits" (FUN_001bd010 registers it): unless
 * D_5945e90 is set, each entry of the table on the stack's top that is a
 * table whose "type" is "name" names the slot of its "bit" (0 without a
 * number) in the flag names at D_5945e00 after its "name". No results. */
// NONMATCHING: in a mini with leaf_00c91140.cpp (nextEntryAt) 904 bytes against 957, the frame 0x28
// against 0x58: (1) each hashed string's default is stored into FUN_00e81bd0's own slot (one 16-byte
// constant) where the base keeps the default's fields in registers and reads the string's back from a
// slot of its own (the type's string and hash; the name's word split by `shr 0x20` and `shr 0x30`, the
// mark tested as 16 bits): the call writes the returned value directly here; (2) the loop's two exit
// tests (after the first lua_next and after the latch's) are one block here, two in the base, the
// latch placed at the loop's end; (3) the slots' pointer is read before the table's type test and
// kept in a slot. 2 compiles (round 1293E); the open-coded lua_next first gave the loop unrotated.
int FUN_001b13d0(lua_State *state) /* derived name */
{
    if (D_5945e90 != 0)
        return 0;
    HksObject *table;
    if (indexToHksObjectUnchecked(state, -1, &table) || !isTable(table))
        return 0;
    Object016c7020 *const slots = D_5945e00;
    pushNil(state);
    while (nextEntryAt(state, -2)) {
        HksObject *entry;
        if (!indexToHksObjectUnchecked(state, -1, &entry) && isTable(entry)) {
            getField(state, "type");
            const HashedString type = popString(state);
            if (type.hash == hashString("name", 4) || strcmp(type.string, "name") == 0) {
                getField(state, "name");
                const HashedString name = popString(state);
                getField(state, "bit");
                int bit = 0;
                HksObject *number;
                if (!indexToHksObjectUnchecked(state, -1, &number) && FUN_00db70c0(state, number)) {
                    bit = (int)numberAtUnchecked(state, -1);
                    pop(state, 1);
                }
                slots->set(Name(name), bit, 0, 0);
            }
        }
        pop(state, 1);
    }
    pop(state, 1);
    return 0;
}
