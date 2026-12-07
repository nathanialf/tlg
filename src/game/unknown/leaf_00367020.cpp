/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016a8b00.h"
#include "tlg_game_object05945a38.h"

extern Type00503fb0 *D_57cf110; /* derived name: the type of the object at +0x38 */
extern Type00503fb0 *D_57cfa78; /* derived name: the type of the object at +0x40 */

/* FUN_00366b30: the references emptied and the fields set in the base's
 * store order, the pairs set again, then an object of each type made under
 * the empty name for +0x38 and +0x40 */
Object016a8b00::Object016a8b00(const Name &name) : Object01343880(name)
{
    held38.clear();
    held40.clear();
    unknown50 = 0.5f;
    unknown48 = 0;
    held78.clear();
    held80.clear();
    unknown88 = 0;
    pairs54[0] = Pair00343430(-1, 1.665f);
    pairs54[1] = Pair00343430(-1, 1.885f);
    pairs54[2] = Pair00343430(int(0xffaa5f78), 400.0f);
    pairs54[3] = Pair00343430(int(0xffaa5f78), 5000.0f);
    held38.set(D_5945a38->object(Name(), D_57cf110));
    held40.set(D_5945a38->object(Name(), D_57cfa78));
}

/* derived name: the complete destructor: the body is empty; the members are released, last first, then the base's
 * destructor is inlined (its vptr store, then the two names). FUN_003672c0, slot 1, is
 * the deleting one. The destructor is the class's key function, so this file
 * emits the vtable. */
Object016a8b00::~Object016a8b00() {}
