/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_name.h"

/* derived names: an element of an array FUN_004477a0 takes elements out of
 * from the last one down: a name and the index of an entry of another
 * array (`movsxd rax, dword [r15+rbx*8+4]` at 0x448731) */
struct Entry004aaaf0 { /* derived name */
    Name name;         /* +0x0 */
    int index;         /* +0x4 */
};

/* derived names: FUN_004aaaf0 takes the element at an index out of the
 * array, the last one put in its place (tlg_game_array.h's removeSwap, the
 * name's assignment and release in line), out of line: the array's own
 * member, instantiated here. Its answer is not used (FUN_004477a0). */
// NONMATCHING: equal but for the answer (`mov eax, 1` kept, 221 bytes against 207): the base drops
// it, as for leaf_002db3e0.cpp, whose mini with its caller's unit (leaf_00b16bd0.cpp) is equal and
// without it is not: the instantiation goes local only once a written caller names it (tools/
// game_module.py 3a). Waits on its one caller, FUN_004477a0 (28020 bytes).
template int Array05943280<Entry004aaaf0>::removeSwap(unsigned);
