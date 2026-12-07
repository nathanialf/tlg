/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"

int FUN_008e1410(Name name, const char *string); /* derived name */

/* derived names: one condition of a group: a counted object whose kind at
 * +0x24 is 1 for a condition that does not count, its name at +0xc (asked
 * of the script, FUN_008e1410) and its flags at +0x28 (bit 0: the answer
 * wanted is no) */
class Condition008e1680 : public Counted00c14bc0 /* derived name */
{
  public:
    Name name; /* +0xc: in the counted base's tail */
    u8 unknown10[0x14];
    int kind24;  /* +0x24 */
    u32 flags28; /* +0x28 */
};

/* derived names: a group of conditions: its mode at +0x28 (1: any one is
 * enough, else all that count) and its conditions at +0x30 */
struct Group008e1680 { /* derived name */
    u8 unknown0[0x28];
    int mode28;                                               /* +0x28 */
    Array05943280<Ref00503fb0<Condition008e1680>> conditions; /* +0x30 */
};

/* derived names: whether the name meets the group: each condition asked
 * in turn with the name, those of kind 1 lowering the number that must
 * answer (all of them, or one in the mode 1); 1 as soon as that many have
 * answered as they want, 0 when none are left or the list ends */
// NONMATCHING: 2 compiles (round 1249C), 9/162 single-unit, 544 bytes against 597; the blocks are the
// base's in order. Left: the answer's test, which the base forms as ands and ors of setcc (`sete al;
// setne cl; mov dl, cl; and cl, al; or dl, al; xor dl, 1; or cl, dl` at 0x8e17ab, the met count
// raised by it); the ternary gives `cmove; cmp 1; sbb`, the bool xor `and bl, 1; xor bl, al`; and
// the base keeps the group's reference in r13 and spills the needed count (register allocation).
int FUN_008e1680(const Name &name, Group008e1680 *const &group) /* derived name */
{
    unsigned left = group->conditions.size();
    if (left == 0)
        return 0;
    unsigned needed = group->mode28 == 1 ? 1 : left;
    unsigned met = 0;
    for (u32 i = 0; i < group->conditions.size(); ++i) {
        Ref00503fb0<Condition008e1680> condition = group->conditions.at(i);
        if (condition.get()->kind24 == 1) {
            if (--left == 0)
                return 0;
            if (needed > left)
                needed = left;
        } else {
            const int answer = FUN_008e1410(name, condition.get()->name.string());
            if (condition.get()->flags28 & 1 ? !answer : answer)
                ++met;
        }
        if (needed == met)
            return 1;
    }
    return 0;
}
