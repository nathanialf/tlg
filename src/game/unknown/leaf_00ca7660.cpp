/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_game_array.h"
#include "tlg_game_table01352a50.h"

/* derived names: a list of counted nodes linked at +0x28 and +0x30 of
 * each node, its head at +0x8, with an array of plain values at +0x18 and
 * a lock at +0x34; FUN_013ac000 and FUN_013ac4f0 empty the two kinds
 * (each node unlinked and released, the array cleared and reallocated
 * under the lock). Only the destructor's part is modelled: the array's
 * block given back. */
struct List013ac000 { /* derived name */
    u8 unknown0[0x18];
    Array05943280<void *> values18; /* +0x18 */
    int unknown30;                  /* +0x30 */
    int lock34;                     /* +0x34 */
};

struct List013ac4f0 { /* derived name */
    u8 unknown0[0x18];
    Array05943280<void *> values18; /* +0x18 */
    int unknown30;                  /* +0x30 */
    int lock34;                     /* +0x34 */
};

void FUN_013ac000(List013ac000 *self); /* derived name */
void FUN_013ac4f0(List013ac4f0 *self); /* derived name */

/* derived names: the object at +0xf8 of FUN_00c36a80's owner, deleted
 * there after reset() (held in line at 0xc38e9d): a table of 32 buckets
 * and the two lists after it. The destructor resets it, then the members
 * go in reverse order: the lists' blocks given back, then the table
 * (emptied again when it holds entries, its blocks freed). */
class Object00ca7660 /* derived name */
{
  public:
    ~Object00ca7660();

    void reset() /* derived name */
    {
        FUN_013ac000(&list120);
        FUN_013ac4f0(&list158);
        table.clear();
    }

  private:
    Table01352a50<32> table; /* +0x0 */
    List013ac000 list120;    /* +0x120 */
    List013ac4f0 list158;    /* +0x158 */
};

Object00ca7660::~Object00ca7660()
{
    reset();
}
