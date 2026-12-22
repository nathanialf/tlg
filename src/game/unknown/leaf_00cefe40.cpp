/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_creation.h"
#include "tlg_game_object01388080.h"
#include "tlg_game_object016b99b0.h"
#include "tlg_game_object016b9a08.h"

/* derived name: in line in the creator: the object added to the game's
 * snoopers last (0xceffc4) */
inline Object016b99b0::Object016b99b0(const Name &name)
    : LinkedExt013b2e90(name), enable(1), flags(0)
{
    D_5938c40->snoopers->add(this);
}

/* the record of the type "RBSnoopExt" (regs.txt: 0x5946918), left for the
 * root's constructor (`mov rax, [0x5946918]; mov [0x59458a8], rax` before
 * the constructor's call) */
extern Type059458a8 *D_5946918;

/* derived name: the creator of RBSnoopExt (the creator shape: the first
 * argument is not used): its bytes allocated, the creation lock taken, the
 * type's record left, and the object constructed in place, the root's
 * constructor (0xcb6310) out of line, the rest inlined */
Object016b9108 *FUN_00cefe40(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object016b99b0));
    D_59458a4.lock();
    D_59458a8 = D_5946918;
    return new (memory) Object016b99b0(name);
}
