/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_part0134af20.h"

/* derived names: a pool of members (tlg_game_part0134af20.h's
 * Member013455b0), the object FUN_002b7410 takes them from (0x2b8147,
 * 0x2ba1c7): the members given back are kept in the array at +0x2f8, the
 * array before the one FUN_002d8800's pool keeps its parts in (+0x310,
 * func_002daca0.cpp); whether the two are one object is not traced. This
 * function's (0, 0, 0, 1) pair is a constant of its own (0x14e3420, after
 * FUN_002d8800's at 0x14e3400). */
class Pool002d9eb0 /* derived name */
{
  public:
    Member013455b0 *take(); /* FUN_002d9eb0 */

  private:
    u8 unknown0[0x2f8];
    Array05943280<Member013455b0 *> members2f8; /* +0x2f8 */
};

/* FUN_002d9eb0: the first member kept taken out (the rest moved down), else
 * a new one made; then reset and its two rotations made (0, 0, 0, 1) */
Member013455b0 *Pool002d9eb0::take()
{
    Member013455b0 *member;
    if (members2f8.size()) {
        member = members2f8[0];
        members2f8.removeAt(0);
    } else {
        member = new Member013455b0;
    }
    member->reset();
    member->rotation0 = Float4A(0.0f, 0.0f, 0.0f, 1.0f);
    member->rotation10 = Float4A(0.0f, 0.0f, 0.0f, 1.0f);
    return member;
}
