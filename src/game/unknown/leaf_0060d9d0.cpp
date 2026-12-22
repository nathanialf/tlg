/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_node.h"
#include "tlg_game_object016c8208.h"

/* derived names: passes the object to FUN_00609480, empties the counted
 * reference at +0x2d8 of the record at +0x108 of the object the pointer at
 * 0x5938c40 holds when it holds the object's own at +0xff8, hands "camera"
 * to FUN_00c51ca0 with that object's +0xf30, then passes the object to
 * the task manager's removeTask() (0xd6caf0, a tail call).
 * Called through a table not traced; the classes are not traced. */
struct Record05938c40_108 { /* derived name */
    u8 unknown0[0x2d8];
    AtomicRef0045c470<Object016b9108> unknown2d8; /* +0x2d8 */
};

struct Member05938c40_f30; /* derived name */

struct Object05938c40 { /* derived name */
    u8 unknown0[0x108];
    Record05938c40_108 *unknown108; /* +0x108 */
    u8 unknown110[0xe20];
    Member05938c40_f30 *unknownf30; /* +0xf30 */
};

extern Object05938c40 *D_5938c40;

/* a task: the manager's removeTask() takes it (0x60dad3), as it takes
 * Object016af2d8 */
class Object0060d9d0 : public Object016c81c0 /* derived name */
{
  public:
    u8 unknown98[0xf60];
    Object016b9108 *unknownff8; /* +0xff8 */
};

void FUN_00609480(Object0060d9d0 *self);                         /* derived name */
void FUN_00c51ca0(Member05938c40_f30 *member, const char *name); /* derived name */

void FUN_0060d9d0(Object0060d9d0 *self) /* derived name */
{
    FUN_00609480(self);
    if (D_5938c40->unknown108->unknown2d8.get() == self->unknownff8)
        D_5938c40->unknown108->unknown2d8.clear();
    FUN_00c51ca0(D_5938c40->unknownf30, "camera");
    D_5989c08->removeTask(self);
}
