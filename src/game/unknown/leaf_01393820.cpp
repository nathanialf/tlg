/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016cefb0.h"
#include "tlg_libc.h"
#include "tlg_math.h"

/* derived names: the types the object at +0x58's target is tested against
 * (0x1393896, 0x13938cb) */
extern Type00503fb0 *D_5832ea8; /* derived name */
extern Type00503fb0 *D_5832eb0; /* derived name */

struct Object01393820_40 { /* derived name */
    u8 unknown0[0x28];
    int unknown28; /* +0x28 */
    u8 unknown2c[0xf8 - 0x2c];
    int unknownf8; /* +0xf8 */
};

/* derived names: slot 17 called last (`call [rax+0x88]`); the others not
 * traced */
class Object01393820_48 /* derived name */
{
  public:
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual void slot9();
    virtual void slot10();
    virtual void slot11();
    virtual void slot12();
    virtual void slot13();
    virtual void slot14();
    virtual void slot15();
    virtual void slot16();
    virtual void slot17();

    u8 unknown8[0x330 - 0x8];
    int unknown330; /* +0x330 */
    u8 unknown334[0x348 - 0x334];
    int unknown348; /* +0x348: flags */
    u8 unknown34c[0x390 - 0x34c];
    Float4A unknown390; /* +0x390 */
    u8 unknown3a0[0x468 - 0x3a0];
    int unknown468; /* +0x468 */
};

struct Object01393820_58d { /* derived name */
    u8 unknown0[0x90];
    float unknown90; /* +0x90 */
    float unknown94; /* +0x94 */
};

/* derived names: the target when it is of the type at 0x5832ea8 */
class Object05832ea8 : public Object016b9108 /* derived name */
{
  public:
    float unknown24; /* +0x24 */
    int unknown28;   /* +0x28 */
    u8 unknown2c[4];
    int unknown30; /* +0x30 */
};

/* derived names: the target when it is of the type at 0x5832eb0 */
class Object05832eb0 : public Object016b9108 /* derived name */
{
  public:
    u8 unknown24[4];
    float unknown28; /* +0x28 */
};

struct Object01393820_58 { /* derived name */
    u8 unknown0[0x40];
    Object01393820_58d *unknown40; /* +0x40 */
    u8 unknown48[8];
    int state; /* +0x50: derived name */
    u8 unknown54[0x78 - 0x54];
    Object016b9108 *target; /* +0x78: derived name */
};

/* derived names: slot 4 of the vtable at 0x16cefb0 and, through the thunk
 * 0x1393790 (this - 0x30), the base at +0x30's one slot: the flags at +0x60
 * added to the object at +0x48's and handed to the one at +0x40; then, as
 * the object at +0x58's state and target say, the target's values kept and
 * slot 17 of the object at +0x48 called; returns 1 */
// NONMATCHING: 84 of 89 with func_00503fb0.cpp (isKindOf inlined as the base has it; a call single-unit): the base loads the
// target's +0x24 once as an int (`mov eax; vmovd xmm1, eax; mov [rdi+0x74], eax`) and keeps 1/x as its own divide before
// `* 4 * inverse` (here a float load, and InstCombine folds (1/x)*4 to 4/x: InstCombineMulDivRem.cpp:497, one use), the
// +0x48 pointer in rcx from it; the type of +0x24 (a copy as an integer, forwarded by GVN as a bitcast) is the next lead
// Round 1711E (1 compile, mini): `unknown74 = source->unknown24; inverse = 1.0f / source->unknown24;` gives the copy as
// ints (`mov edx, [rax+0x24]; mov [rdi+0x74], edx`) but a second float load in the divide (365 bytes): the store to +0x74
// may alias the source, so GVN does not forward. The base's `vmovd xmm1, eax` is the stored member read back (forwarded with
// a bitcast), which needs the copy already an int pair when the unit's EarlyCSE runs: a copy made in an inline callee
// optimised alone (FINDING 1705E-1), not written here (no such member is known).
int Object016cefb0::FUN_01393820()
{
    int flags = unknown48->unknown348;
    unknown48->unknown348 = flags | unknown60;
    unknown40->unknown28 = flags | unknown60;
    if (int state = unknown58->state) {
        if (state == 3 && unknown48->unknown468 <= 0) {
            if (unknown48->unknown330) {
                unknown40->unknownf8 = 1;
                return 1;
            }
            unknown40->unknownf8 = 0;
            return 1;
        }
        unknown40->unknownf8 = 1;
    }
    if (Object01393820_58d *d = unknown58->unknown40) {
        Object016b9108 *target = unknown58->target;
        if (unknown58->state == 1) {
            if (!target || !target->isKindOf(D_5832ea8))
                return 1;
            Object05832ea8 *source = static_cast<Object05832ea8 *>(target);
            unknown70 = source->unknown28;
            unknown78 = source->unknown30;
            float scale = source->unknown24;
            unknown74 = scale;
            float inverse = 1.0f / scale;
            unknown68 = fabsf(d->unknown94 * 4.0f * inverse + d->unknown90);
        } else {
            if (!target || !target->isKindOf(D_5832eb0))
                return 1;
            unknown78 = 0;
            unknown68 = static_cast<Object05832eb0 *>(target)->unknown28;
        }
    }
    unknown84 = 0;
    Object01393820_48 *object = unknown48;
    object->unknown390 = Float4A(0.0f, -1.0f, 0.0f, 1.0f);
    object->slot17();
    return 1;
}
