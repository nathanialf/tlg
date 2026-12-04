/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_part0134af20.h"

/* derived names: an object built in place by its 79 callers (on their
 * frames: 0x216380, 0x308c4b): a pointer at +0x0 and the member at +0x10
 * (tlg_game_part0134af20.h). Not traced further. */
class Object01345900 /* derived name */
{
  public:
    Object01345900(); /* FUN_01345900 */

  private:
    void *unknown0; /* +0x0 */
    u8 unknown8[0x8];
    Member013455b0 member10; /* +0x10 */
};

/* FUN_01345900: the member constructed first (FUN_013455b0, a call), then
 * the pointer cleared and the member reset again: the float at +0x40 to -1,
 * the reference at +0xa8 emptied by compare-and-swap, the pointers at +0x90
 * and +0xb0 cleared and the int at +0x44 set to -1 */
Object01345900::Object01345900()
{
    unknown0 = 0;
    member10.reset();
}
