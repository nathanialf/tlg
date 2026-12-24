/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_command003e4440.h"
#include "tlg_game_links002e1b30.h"
#include "tlg_game_name.h"
#include "tlg_hks.h"

/* derived names: reads the argument of a reader as a list of Names into the
 * array (leaf_01348360.cpp) */
void FUN_01348360(ArgumentReader00c8c290 *reader, lua_State *state, Array05943280<Name> *names,
                  int index, int unknown14, int unknown18);

/* the script C function "Ai2RegisterCondorTransition" (FUN_002212a0
 * registers it, 0x2238be): with the world's object at +0x8b8 and its word
 * at +0x2a38 set: a name, two numbers, with five arguments an integer, and
 * a list of names. A list of nine names registers a new link under the
 * name, unless the name has one: the second number its length, the first
 * the float at +0xc, the integer its kind, the nine names its names. No
 * results. */
int FUN_00295700(lua_State *state) /* derived name */
{
    Object016a79b0 *owner = D_57c9390->world38->object8b8;
    if (!owner || !owner->unknown2a38)
        return 0;
    const int count = ((char *)state->top - (char *)state->base) / sizeof(HksObject);
    Name name;
    ArgumentReader00c8c290 reader(state);
    FUN_00c91140(&reader, &name);
    float unknownc = 0.0f;
    float length = 0.0f;
    ArgumentReader00c8c290 second(state, 1);
    FUN_00c8d380(&second, &unknownc);
    ArgumentReader00c8c290 third(state, 2);
    FUN_00c8d380(&third, &length);
    Array01343a80<Name> names;
    s64 kind = 0;
    if (count == 4) {
        ArgumentReader00c8c290 fourth(state, 3, 2, 0);
        FUN_01348360(&fourth, state, &names, fourth.index, fourth.unknown14, 0);
    } else {
        ArgumentReader00c8c290 fourth(state, 3);
        FUN_00c8c990(&fourth, &kind);
        ArgumentReader00c8c290 fifth(state, 4, 2, 0);
        FUN_01348360(&fifth, state, &names, fifth.index, fifth.unknown14, 0);
    }
    if (names.size() == 9 && !owner->links.find(name.index)) {
        Object016c72b8 **place = owner->links.insert(name, name.index);
        *place = new Object016c72b8;
        (*place)->length = length;
        (*place)->unknownc = unknownc;
        (*place)->kind = kind;
        /* the counter is 64 bits wide (0x295c40 and 0x295c46: inc r15, cmp r13, r15);
         * the list is read at it as an int (0x295bc7: sar rax, 0x1e) */
        for (size_t i = 0; i < names.size(); ++i)
            (*place)->names[i] = names.at(i);
    }
    return 0;
}
