/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_creation.h"
#include "tlg_game_object016b9108_inline.h"

/* derived name: the record of the class's type, left for the root's
 * constructor (`mov rax, [0x5a8d5a8]; mov [0x59458a8], rax` before the
 * constructor's call) */
extern Type059458a8 *D_5a8d5a8;

// NONMATCHING: 83/86 single and in its mini (1 compile): the base merges the
// flags' 0 with the restitution's 0.5 (`mov qword [r15+0x24], rdx`, 0xe8de88)
// and stores the percentage alone (0xe8de8c); here the two floats merge and
// the int stays alone. The base's grouping is what a run of three stores of
// one type gives (the walk from the run's end, the lowest pair merged), as
// EmitterTexAnim's two ints do (FUN_00e8ec20, equal). Lead: the flags' store
// type or the order the three are stored in, not found.
/* derived name: the creator of Object016d2fb8 (the creator shape: the first argument is
 * not used): its bytes allocated, the creation lock taken, the type's record
 * left, and the object constructed in place: the root's constructor
 * (0xcb6310) out of line, the rest inlined */
Object016b9108 *FUN_00e8dd60(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object016d2fb8));
    D_59458a4.lock();
    D_59458a8 = D_5a8d5a8;
    return new (memory) Object016d2fb8(name);
}
