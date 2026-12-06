/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_part0134af20.h"

/* derived names: the list FUN_013cf780 builds (its stores: a pointer and two
 * counts at +0x0, +0x8 and +0xc, two ints of -1 at +0x10 and +0x14, a
 * counted object at +0x18 and an int at +0x20) */
class Object013cf780 /* derived name */
{
  public:
    Object013cf780(); /* FUN_013cf780 */

  protected:
    Member013455b0 *items; /* +0x0 */ /* derived name */
    int count; /* +0x8 */             /* derived name */
    int capacity; /* +0xc */          /* derived name */

  private:
    int unknown10;   /* +0x10 */
    int unknown14;   /* +0x14 */
    void *unknown18; /* +0x18 */
    int unknown20;   /* +0x20 */
};

/* derived names: the list with its own 24 records at +0x30 (built on the
 * frames of 0x10c67c0, 0x11ce120 and 0x12d2630) */
class Object0140c070 : public Object013cf780 /* derived name */
{
  public:
    Object0140c070(); /* FUN_0140c070 */

  private:
    Member013455b0 members30[24]; /* +0x30 */
};

/* FUN_0140c070: the list's constructor, the 24 records built in turn, then
 * the list set to the records, full */
Object0140c070::Object0140c070()
{
    count = 24;
    capacity = 24;
    items = members30;
}
