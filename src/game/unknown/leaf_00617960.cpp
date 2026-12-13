/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_creation.h"
#include "tlg_game_object016a7650.h"

extern Type059458a8 *D_580ec28; /* derived name: the camera's type */

/* the creator of the camera (Object016abe10): its constructor inlined, the
 * root's at 0xcb6310 a call */
Object016b9108 *FUN_00617960(void *, const Name &name) /* derived name */
{
    void *memory = operator new(sizeof(Object016abe10));
    D_59458a4.lock();
    D_59458a8 = D_580ec28;
    return new (memory) Object016abe10(name);
}
