/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object013752a0.h"
#include "tlg_game_object016b85e0.h"

void FUN_00c57220(Object016b85e0 *node); /* derived name */

/* derived name: the type of a place (as leaf_013803d0.cpp has it) */
extern Type00503fb0 *D_58207c0;

/* derived names: a source's place (+0x40 of the object FUN_01376230
 * holds) when it is of its type */
class Place01376230 : public Object016b9108 /* derived name */
{
  public:
    u8 unknown24[0x40 - 0x24];
    Settings01376230 settings40; /* +0x40 */
    int unknown60;               /* +0x60 */
};

/* derived name: the settings of a place of its type taken over, none for
 * any other. It has no address of its own: the link takes it in line at its
 * two sites, each after FUN_01374830 and each reading +0x42c again past the
 * mode's walk, with the value from both arms in a register: FUN_01376230
 * (0x1376282 to 0x13762e9, tested at 0x1376321) and the constructor in line
 * in FUN_009232e0 (0x923a88 to 0x923ae9, tested at 0x923b21) */
void Object013752a0::setPlace(Object016b9108 *place)
{
    if (place && place->isKindOf(D_58207c0)) {
        Place01376230 *p = static_cast<Place01376230 *>(place);
        unknown428 = p->unknown60;
        settings408 = p->settings40;
        unknown42c = settings408.unknown0 != 0;
    } else {
        unknown42c = 0;
    }
}

/* The complete destructor (0x13752a0): each scene node of the array at
 * +0x390 handed to FUN_00c57220 and its reference taken out by exchange
 * (an unsigned counter, `jb`, handed to the
 * array's signed at(), `movsxd` at each pass, cookbook 1166; the block read
 * again after the call), then the members' and the bases' destructors. */
// NONMATCHING: 154/175 in a probe module (c1042/p2a0.sh), 712 bytes as the base: registers only, the
// counter in r14 and the index, element and count pointers in r13 where the base has them the other way
// (r13d the counter, `movsxd r14, r13d`); single-unit FUN_00ebf3f0 stays a call (module-only)
Object013752a0::~Object013752a0()
{
    for (unsigned i = 0; i < array390.size(); ++i) {
        if (Object0092cba0 *node = array390.at(i)) {
            FUN_00c57220(node);
            array390.Object0134f620::at(i).clear();
        }
    }
}
