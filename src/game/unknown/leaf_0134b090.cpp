/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_part0134af20.h"

/* derived names: a state built by its five callers (0x41b241, 0x5028a3 and
 * on): an int at +0x0, a pointer at +0x8 and the part at +0x10
 * (tlg_game_part0134af20.h). Not traced further. */
class State0134b090 /* derived name */
{
  public:
    State0134b090(); /* FUN_0134b090 */

  private:
    int unknown0;        /* +0x0 */
    void *unknown8;      /* +0x8 */
    Part0134af20 part10; /* +0x10 */
};

/* FUN_0134b090: the part constructed first (FUN_0134af20, a call), then the
 * fields cleared and the part reset again: the float to -1, the reference
 * emptied by compare-and-swap */
State0134b090::State0134b090()
{
    unknown0 = 0;
    unknown8 = 0;
    part10.reset();
}
