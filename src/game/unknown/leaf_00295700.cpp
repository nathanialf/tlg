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

/* derived names: the same over 8-byte values (leaf_01348360.cpp) */
void FUN_01348c30(ArgumentReader00c8c290 *reader, lua_State *state, Array05943280<long> *values,
                  int index, int operation, int element);

/* derived names: the same over floats (leaf_01348360.cpp) */
void FUN_013487c0(ArgumentReader00c8c290 *reader, lua_State *state, Array05943280<float> *values,
                  int index, int operation, int element);

/* the script C function "Ai2RegisterInterestParam" (FUN_002212a0 registers
 * it, 0x223892): with the world's object at +0x8b8, a kind of character
 * (first argument), the name of an interest (second), a list of names (third)
 * and one of as many numbers (fourth): each number put under its name in the
 * interest's table, made when the kind has none for it. 1, or 0 without the
 * object or a name, for lists of two lengths and for another kind. */
// NONMATCHING: 2,578 bytes for 2,592 in a mini (round 2406S): the base's to 0x29480c but for the
// stack guard's address (r14 for r15, 0x293f44). Left: the release loop of `names`, 0x294830 to
// 0x294865 (the base counts an index up, `inc rbx; cmp ebx, r14d; jb`; this build walks a pointer,
// `add 4; dec; jne`), with the registers it sets from 0x29480d to 0x2948a4 and the guard's address
// read again in one place for the base's two (0x2948c6, 0x2948ed): FUN_00294950's class.
int FUN_00293f30(lua_State *state) /* derived name */
{
    Object016a79b0 *owner = D_57c9390->world38->object8b8;
    if (!owner)
        return 0;
    Name kind;
    ArgumentReader00c8c290 reader(state);
    FUN_00c91140(&reader, &kind);
    Name name;
    ArgumentReader00c8c290 second(state, 1);
    FUN_00c91140(&second, &name);
    if (!name.index)
        return 0;
    Array01343a80<Name> names;
    ArgumentReader00c8c290 third(state, 2, 2, 0);
    FUN_01348360(&third, state, &names, third.index, third.unknown14, 0);
    Array01343a80<float> values;
    ArgumentReader00c8c290 fourth(state, 3, 2, 0);
    FUN_013487c0(&fourth, state, &values, fourth.index, fourth.unknown14, 0);
    if (names.size() != values.size())
        return 0;
    NameTable<Entry013481a0, 256> *tables;
    if (kind == STATIC_NAME(D_57cabb8, "Condor"))
        tables = &owner->tables28;
    else if (kind == STATIC_NAME(D_57cabc8, "Soldier"))
        tables = &owner->tables848;
    else if (kind == STATIC_NAME(D_57cabd8, "Player"))
        tables = &owner->tables1068;
    else if (kind == STATIC_NAME(D_57cabe8, "Arico"))
        tables = &owner->tables1888;
    else if (kind == STATIC_NAME(D_57cabf8, "EnemyCondor"))
        tables = &owner->tables20a8;
    else
        return 0;
    NameTable<InnerEntry013481a0, 24> **place = tables->findValue(name.index);
    if (!place) {
        place = tables->insert(name, name.index);
        *place = new NameTable<InnerEntry013481a0, 24>();
    }
    /* the numbers' count is read at every turn (0x2947ba), and the interest's
     * table through its place (0x2945ba) */
    for (unsigned i = 0; i < values.size(); ++i) {
        const Name &parameter = names.at(i);
        float *value = (*place)->findValue(parameter.index);
        if (!value)
            value = (*place)->insert(parameter, parameter.index);
        *value = values.at(i);
    }
    return 1;
}

/* the script C function "Ai2RegisterAnimGrp" (FUN_002212a0 registers it,
 * 0x2238a8): with the world's object at +0x8b8, a kind (first argument), a
 * name (second) and a list of names (third): the list registered under the
 * name in the table of the kind, the player's or the condors', unless the
 * name has one. 1, or 0 without the object or for another kind. */
// NONMATCHING: 1,714 bytes for 1,721 in a mini (round 2404S): the base's to 0x294ecb. Left: the
// release loop of `names`, 0x294ef0 to 0x294f25 (the base counts an index up, `inc rbx; cmp ebx,
// r14d; jb`; this build walks a pointer, `add 4; dec; jne`), with the registers it sets from
// 0x294ecc to 0x294f69: the class of FUN_00a9a4b0's and FUN_003cb570's, a question of the compiler.
int FUN_00294950(lua_State *state) /* derived name */
{
    Object016a79b0 *owner = D_57c9390->world38->object8b8;
    if (!owner)
        return 0;
    Name kind;
    ArgumentReader00c8c290 reader(state);
    FUN_00c91140(&reader, &kind);
    Name name;
    ArgumentReader00c8c290 second(state, 1);
    FUN_00c91140(&second, &name);
    Array01343a80<Name> names;
    ArgumentReader00c8c290 third(state, 2, 2, 0);
    FUN_01348360(&third, state, &names, third.index, third.unknown14, 0);
    NameTable<Entry013480b0, 12> *objects;
    if (kind == STATIC_NAME(D_57cac08, "Player"))
        objects = &owner->objects28c8;
    else if (kind == STATIC_NAME(D_57cac18, "Condor") || kind == STATIC_NAME(D_57cac28, "Arico") ||
             kind == STATIC_NAME(D_57cac38, "EnemyCondor"))
        objects = &owner->objects2948;
    else
        return 0;
    if (objects->find(name.index))
        return 1;
    Object016c7290 **place = objects->insert(name, name.index);
    *place = new Object016c7290();
    /* the count is read once, ahead of the loop (0x294e6a), whose test is on
     * the number of names itself (0x294e92: cmp r12d, 1; je) */
    const unsigned count = names.size();
    for (unsigned i = 0; i < count; ++i)
        (*place)->names10.add(names.at(i));
    return 1;
}

/* the script C function "Ai2RegisterCondorTransitionMarker" (FUN_002212a0
 * registers it, 0x2238d4): with the world's object at +0x8b8 and its word at
 * +0x2a38 set: the name of a link (first argument), two numbers, a list of
 * numbers and a list of names: a range from the first number up to the
 * second appended to the link's, each name of the list at the place the
 * number beside it gives. No results. */
// NONMATCHING: 1,758 bytes for 1,765 in a mini (round 2404S): the base's to 0x2955ba but for one
// register (the names' table in r14 for r15 from 0x2954c4). Left: the release loop of `names`,
// 0x2955d0 to 0x295605, with the registers it sets from 0x2955bb to 0x29564b: FUN_00294950's class.
int FUN_00295010(lua_State *state) /* derived name */
{
    Object016a79b0 *owner = D_57c9390->world38->object8b8;
    if (!owner || !owner->unknown2a38)
        return 0;
    Name name;
    ArgumentReader00c8c290 reader(state);
    FUN_00c91140(&reader, &name);
    LinkEntry002e1b30 *entry = owner->links.find(name.index);
    if (!entry || !entry->value)
        return 0;
    Object016c72b8 *link = entry->value;
    Names013490a0 range;
    s64 low = 0;
    s64 high = 0;
    ArgumentReader00c8c290 second(state, 1);
    FUN_00c8c990(&second, &low);
    ArgumentReader00c8c290 third(state, 2);
    FUN_00c8c990(&third, &high);
    range.low = low;
    range.high = high;
    Array01343a80<long> places;
    ArgumentReader00c8c290 fourth(state, 3, 2, 0);
    FUN_01348c30(&fourth, state, &places, fourth.index, fourth.unknown14, 0);
    Array01343a80<Name> names;
    ArgumentReader00c8c290 fifth(state, 4, 2, 0);
    FUN_01348360(&fifth, state, &names, fifth.index, fifth.unknown14, 0);
    const unsigned count = places.size();
    for (unsigned i = 0; i < count; ++i) {
        const long place = places.at(i);
        /* the bit is 64 bits wide (0x295334: shl rax, cl) */
        range.flags |= 1L << place;
        range.names[place] = names.at(i);
    }
    /* the first range makes room for eight (0x2953a6 to 0x29541c) */
    if (!link->ranges.size())
        link->ranges.clear(8);
    /* made in the slot itself: the append stands in line in this unit (the
     * capacity's address kept in r12 from both arms, 0x2953ab and 0x2953bb,
     * and read through it, 0x295427), where pushOwned() with the nine names'
     * copy is a call */
    new (link->ranges.appendOwned()) Names013490a0(range);
    return 0;
}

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
