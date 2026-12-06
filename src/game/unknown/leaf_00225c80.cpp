/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_name.h"
#include "tlg_game_object016a78c8.h"

/* derived names: hands "ai" to FUN_00c51ca0 with +0xf30 of the object the
 * pointer at 0x5938c40 holds (as FUN_0060d9d0 hands "camera"), empties the
 * three arrays of pointers at +0x858, +0x870 and +0x888 to no block, passes
 * the member at +0x10 to FUN_013475a0, then the name at 0x58296c4
 * (func_00a93480.cpp) to FUN_00c63e20 with the list the pointer at
 * 0x59396d0 holds (a tail call). Its caller is FUN_001f4f10. The object
 * is Object016a78c8 (tlg_game_object016a78c8.h); the others are not
 * traced. */
struct Member05938c40_f30; /* derived name */

struct Object05938c40 { /* derived name */
    u8 unknown0[0xf30];
    Member05938c40_f30 *unknownf30; /* +0xf30 */
};

extern Object05938c40 *D_5938c40;

struct List059396d0; /* derived name */

extern List059396d0 *D_59396d0;
extern Name D_58296c4; /* derived name */

void FUN_00c51ca0(Member05938c40_f30 *member, const char *name);      /* derived name */
void FUN_00c63e20(List059396d0 *list, const Name *name, int unknown); /* derived name */

void FUN_00225c80(Object016a78c8 *self) /* derived name */
{
    FUN_00c51ca0(D_5938c40->unknownf30, "ai");
    self->pointers858.clear(0);
    self->pointers870.clear(0);
    self->pointers888.clear(0);
    FUN_013475a0(&self->member10);
    FUN_00c63e20(D_59396d0, &D_58296c4, 0);
}
