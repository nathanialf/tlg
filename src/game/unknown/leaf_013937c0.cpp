/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b9108.h"

/* derived names: the object an owner holds at +0x18 when it is of the type
 * D_5832ec8 points to; its fields are not traced past the two read here */
struct Inner013937c0 { /* derived name */
    u8 unknown0[0x88];
    int unknown88; /* +0x88 */
};

extern Type00503fb0 *D_5832ec8; /* derived name: the object's type */

class Object013937c0 : public Object016b9108 /* derived name */
{
  public:
    /* the object when it is of this class (its type D_5832ec8 or one derived
     * from it), else null */
    static Object013937c0 *cast(Object016b9108 *object) /* derived name */
    {
        return object->isKindOf(D_5832ec8) ? static_cast<Object013937c0 *>(object) : 0;
    }

    u8 unknown24[0x40 - 0x24];
    Inner013937c0 *unknown40; /* +0x40 */
    u8 unknown48[0x50 - 0x48];
    int unknown50; /* +0x50 */
};

struct Owner013937c0 { /* derived name */
    u8 unknown0[0x18];
    Object016b9108 *object; /* +0x18 */
    u8 unknown20[0x60 - 0x20];
    int unknown60; /* +0x60: whether the object's +0x50 is set */
    u8 unknown64[0x7c - 0x64];
    int unknown7c; /* +0x7c: the object's +0x40's +0x88 */
};

// NONMATCHING: equal under selnull-01 (round 614E)
// the type test's flag: under the installed compiler the walk flags the match (`mov cl, 1`
// before the loop, `cmovne` to the object); the base flags the walk's end (`mov sil, 1` in
// the loop, `xor` on each match, `cmovne` to null): cookbook 6526. Round 616E's held-out
// test of tools/patches/proposed/llvm-3.7.1-selnull-01: equal under it (scratch e616).
/* derived name: copies two values of the held object, taken as of the type
 * D_5832ec8 points to (null otherwise; the base reads through it either way) */
void FUN_013937c0(Owner013937c0 *self) /* derived name */
{
    Object013937c0 *object = Object013937c0::cast(self->object);
    self->unknown60 = object->unknown50 != 0;
    self->unknown7c = object->unknown40->unknown88;
}
