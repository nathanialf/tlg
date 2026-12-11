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
// NONMATCHING: 125/346, 1546 bytes against 1611, in a mini with argumentreader00c8c290.cpp,
// func_00503fb0.cpp, leaf_00c91140.cpp, leaf_00d66e30.cpp, leaf_00cbc5a0.cpp, func_00c14bc0.cpp,
// leaf_0139e0d0.cpp, leaf_00ebf3f0.cpp and hksi_lua_gettop.cpp (round 1749E, four compiles). The
// first 116 instructions, the search, the entry's making and the link's constructor are the
// base's, registers apart. Left: (1) the copy of the nine names (0x295b9a to 0x295c4d): the base
// reads the list's count once, as 64 bits (`mov r13d, [rbp-0xf8]; test r13, r13; je`), and its
// block once (rsi, kept at [rbp-0x118] across the release's call), counts with two 64-bit counters
// (`inc r15; add rbx, 0x100000000; cmp r13, r15; jne`) and reads the name at the signed index
// (`sar rax, 0x1e; mov eax, [rsi+rax]`); this build reads the block and the count again at every
// name (`inc ebx; cmp ebx, eax; jb`); (2) the release of the local names after it uses the same
// count (r13d: 9 from the found path, `mov r13d, 9` at 0x2959c4) and reads the block once; this
// build reads both at every name; (3) from those, the guard's address kept in r12 where the base
// reads it again at the end (rcx), and the registers after instruction 116. With
// leaf_01348360.cpp, leaf_01344a20.cpp, leaf_01344d90.cpp, leaf_013493e0.cpp and leaf_013bcf40.cpp
// in the mini nothing changes (the reader's array parameter is not found nocapture there). The
// class of FUN_003cb570's and FUN_00a9a4b0's last loop: what the local list's reads look like is
// decided with the whole module (the row FUN_011e3df0 is the measured case).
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
        for (unsigned i = 0; i < names.size(); ++i)
            (*place)->names[i] = names.at(i);
    }
    return 0;
}
