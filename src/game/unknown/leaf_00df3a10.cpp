/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_counted00bd7e30.h"
#include "tlg_game_list0138c3b0.h"
#include "tlg_game_shared.h"

/* derived names: the one instance of a class held at D_598c4c0 with a
 * count of its users at D_598c5fc: a shared object at +0x80, a counted one
 * at +0x90 and a list at +0x98 (FUN_00df3830 adds the objects it makes to
 * it through 0x13c89e0). Its destructor drops the counted object, empties
 * the list, then the members go last first (the list's block, the shared
 * object). Not polymorphic as far as this file reads it; the other members
 * are not traced. */
class Manager00df3a10 /* derived name */
{
  public:
    ~Manager00df3a10()
    {
        releaseAndClear(counted90);
        FUN_0138c3b0(&list98);
    }

  private:
    u8 unknown0[0x80];
    SharedRef00901550<Shared00901550> shared80; /* +0x80 */
    u8 unknown88[0x8];
    Counted00bd7e30 *counted90; /* +0x90 */
    List0138c3b0 list98;        /* +0x98 */
};

extern Manager00df3a10 *D_598c4c0; /* derived name: the instance */
extern int D_598c5fc;              /* derived name: its users */

/* derived name: a user of the instance gone (called at 0xdfca43): the count
 * taken down, and the instance deleted and forgotten once the last user of
 * it has gone */
void FUN_00df3a10(Manager00df3a10 *manager)
{
    if (!manager)
        return;
    --D_598c5fc;
    if (D_598c4c0 == manager && D_598c5fc == 0) {
        delete manager;
        D_598c4c0 = 0;
    }
}
