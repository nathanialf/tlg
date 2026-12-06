/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_name.h"

/* derived names: the object FUN_01356e90 resets (members of 0x5269a0's and
 * 0xaec5d0's objects), with three arrays of names at +0x410, +0x428 and
 * +0x440. Not traced further. */
class Object01357c80 /* derived name */
{
  public:
    void FUN_01356e90();
    void FUN_01357c80();

  private:
    u8 unknown0[0x410];
    Array05943280<Name> names410; /* +0x410 */
    Array05943280<Name> names428; /* +0x428 */
    Array05943280<Name> names440; /* +0x440 */
};

/* FUN_01357c80: the object reset, then its three arrays of names emptied,
 * their blocks kept */
void Object01357c80::FUN_01357c80()
{
    FUN_01356e90();
    names410.removeAll();
    names428.removeAll();
    names440.removeAll();
}
