/* src/include/tlg_game_object011e3df0.h: the class of FUN_011e3df0, its owner
 * and the owner's record (game region; docs/TARGETS.md). Every name here is
 * derived. */
#ifndef TLG_GAME_OBJECT011E3DF0_H
#define TLG_GAME_OBJECT011E3DF0_H

#include "tlg_types.h"
#include "tlg_game_array.h"
#include "tlg_game_holder006dda90.h"
#include "tlg_math.h"

/* derived names: the state read at +0x258 of the owner; only its word at
 * +0x1e8 is traced */
struct State011e3df0 { /* derived name */
    u8 unknown0[0x1e8];
    int unknown1e8; /* +0x1e8 */
};

/* derived names: the record read at +0x260 of the owner, its words compared
 * one by one; the rest is not traced */
struct Record011e3df0 { /* derived name */
    u8 unknown0[0x4];
    int kind; /* +0x4 */
    u8 unknown8[0x4];
    int unknownC; /* +0xc */
    u8 unknown10[0x4];
    int unknown14; /* +0x14 */
    u8 unknown18[0x14];
    int unknown2c; /* +0x2c */
    u8 unknown30[0x18];
    int unknown48; /* +0x48 */
    u8 unknown4c[0x724];
    int unknown770; /* +0x770 */
    u8 unknown774[0x36c4];
    int unknown3e38; /* +0x3e38 */
    u8 unknown3e3c[0x6ff4];
    Float4 position; /* +0xae30 (FUN_011e4080) */
    u8 unknownae40[0x10];
    Float4 velocity; /* +0xae50: added to the position by the seconds ahead */
};

/* derived names: the object at +0x60 of the owner, whose holders at +0x198
 * are indexed signed (`movsxd rbx, ebx` at 0x11e3f77) */
struct Group011e3df0 { /* derived name */
    u8 unknown0[0x198];
    Array05943280<Holder006dda90 *> holders; /* +0x198 */
};

/* derived names: the step read at +0x10 of the class below */
struct Step011e3df0 { /* derived name */
    u8 unknown0[0x4];
    int unknown4; /* +0x4 */
    u8 unknown8[0xc];
    float time; /* +0x14: the time a landing is counted from (FUN_011e4080) */
};

/* derived names: the owner at +0x8 of the class below */
struct Owner011e3df0 { /* derived name */
    u8 unknown0[0x60];
    Group011e3df0 *group; /* +0x60 */
    u8 unknown68[0x1f0];
    State011e3df0 *state;   /* +0x258 */
    Record011e3df0 *record; /* +0x260 */
};

/* derived names: the member at +0x270 of Object016c1ac8 (0x11d3958), its
 * tail's member at +0x4a0 pointing at it */
class Object011e3df0 /* derived name */
{
  public:
    int FUN_011e3df0();

  private:
    u8 unknown0[0x8];

  public:
    Owner011e3df0 *owner; /* +0x8 */
    Step011e3df0 *step;   /* +0x10 */

  private:
    u8 unknown18[0xa8];
    int unknownC0; /* +0xc0 */
    u8 unknownC4[0x14];
    int unknownD8; /* +0xd8 */
};

#endif
