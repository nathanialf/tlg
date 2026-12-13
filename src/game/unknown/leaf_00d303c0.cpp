/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_creation.h"
#include "tlg_game_object00d30550.h"

/* derived name: the record of the class's type, left for the root's
 * constructor (`mov rax, [0x5948890]; mov [0x59458a8], rax` before the
 * constructor's call) */
extern Type00503fb0 *D_5948890;

/* derived name: the creator of Object016ba268 (the creator shape: the first argument is
 * not used): its bytes allocated, the creation lock taken, the type's record
 * left, and the object constructed in place: the root's constructor
 * (0xcb6310) out of line, the rest inlined (RenderResource, regs FUN_00e10cd0
 * 0xe1eadf: 0x40 bytes) */
Object016b9108 *FUN_00d303c0(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object016ba268));
    D_59458a4.lock();
    D_59458a8 = D_5948890;
    return new (memory) Object016ba268(name);
}
