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

/* the source's three values, copied as they are (integer moves, 0x13938f2
 * to 0x139390d; the last read back for the division) */
inline void Object016cefb0::keepSource(const Object05832ea8 *source)
{
    motion.unknownc = source->unknown28;
    motion.unknown14 = source->unknown30;
    motion.unknown10 = source->unknown24;
}

/* derived names: slot 4 of the vtable at 0x16cefb0 and, through the thunk
 * 0x1393790 (this - 0x30), the base at +0x30's one slot: the flags at +0x60
 * added to the object at +0x48's and handed to the one at +0x40; then, as
 * the object at +0x58's state and target say, the target's values kept and
 * slot 17 of the object at +0x48 called; returns 1 */
// NONMATCHING: 85 of 89, 383 bytes for 383, with func_00503fb0.cpp and leaf_0139e0d0.cpp: only the
// state 3 arm is left: the base reads the object at +0x40 (0x139397a) before the +0x330 test, so the
// one at +0x48 is still held, in rcx (0x1393853); here the read comes after the test, both in rax.
// The +0x40 object in a local before the test gives 371 bytes. Read, not compiled: the local's scope
// then ends in a block of two ways in, where InstCombine merges the two arms' stores into one.
int Object016cefb0::FUN_01393820()
{
    int flags = unknown48->unknown348;
    unknown48->unknown348 = flags | unknown60;
    unknown40->unknown28 = flags | unknown60;
    if (int state = unknown58->collisionY) {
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
    if (Class137ba70 *linked = unknown58->linked) {
        const Object016b5860 *generator = static_cast<Object016b5860 *>(linked);
        Object016b9108 *target = unknown58->held78.get();
        if (unknown58->collisionY == 1) {
            if (!target || !target->isKindOf(D_5832ea8))
                return 1;
            Object05832ea8 *source = static_cast<Object05832ea8 *>(target);
            keepSource(source);
            motion.unknown4 = fabsf(generator->unknown34 * 4.0f * (1.0f / motion.unknown10) +
                                    generator->unknown30);
        } else {
            if (!target || !target->isKindOf(D_5832eb0))
                return 1;
            motion.unknown14 = 0;
            motion.unknown4 = static_cast<Object05832eb0 *>(target)->unknown28;
        }
    }
    unknown84 = 0.0f;
    Object01393820_48 *object = unknown48;
    object->unknown390 = Float4A(0.0f, -1.0f, 0.0f, 1.0f);
    object->slot17();
    return 1;
}
