/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_creation.h"
#include "tlg_game_object016cdeb0.h"

/* derived name: the record of the class's type, left for the root's
 * constructor (`mov rax, [0x5822330]; mov [0x59458a8], rax` before the
 * constructor's call) */
extern Type059458a8 *D_5822330;

/* derived name: the creator of Object016cdeb0 (the creator shape: the first argument is
 * not used): its bytes allocated, the creation lock taken, the type's record
 * left, and the object constructed in place by its constructor, out of line */
Object016b9108 *FUN_00995da0(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object016cdeb0));
    D_59458a4.lock();
    D_59458a8 = D_5822330;
    return new (memory) Object016cdeb0(name);
}
