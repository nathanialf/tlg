/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016aed28.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016b1f40.h"
#include "tlg_game_object016b1fd0.h"

/* derived names: the class whose vtable is at 0x16b20d0
 * (config/vtables.derived.base.txt, stored by its constructor FUN_00a531f0
 * and its complete destructor FUN_00a53380), derived from Object016aed28.
 * Slots 8 to 10 (FUN_00a537e0, FUN_00a53ac0, FUN_00a535c0) are its own;
 * the destructor calls slot 9 through the vtable. Its fields are traced where the
 * destructor tears them down: a reference another thread may replace at
 * +0x588, a counted reference at +0x598 and a name at +0x5a0. */
class Object016b20d0 : public Object016aed28 /* derived name */
{
  public:
    virtual ~Object016b20d0();
    virtual void slot8();            /* derived name; FUN_00a537e0, not traced */
    virtual void slot9();            /* derived name; FUN_00a53ac0, not traced */
    virtual void slot10(float time); /* derived name; FUN_00a535c0 */

  private:
    u8 unknown580[0x8];
    AtomicRef0045c470<Object016b9108> shared588; /* +0x588 */
    u8 unknown590[0x8];
    Ref00503fb0<Object016b9108> held598; /* +0x598 */
    Name name5a0;                        /* +0x5a0 */
};

/* derived name: the complete destructor FUN_00a53380: the shared reference
 * emptied by compare-and-swap, then slot 9 run; the members are released,
 * last first, and the base's destructor 0x83df00 runs as a tail call.
 * FUN_00a535a0, slot 1, is the deleting one. The destructor is the class's
 * key function, so this file emits the vtable. */
Object016b20d0::~Object016b20d0()
{
    shared588.clear();
    slot9();
}

/* the types of the two components slot 10 fades (the records their
 * creators FUN_00a51eb0 and FUN_00a524e0 leave for the constructor) */
extern Type059458a8 *D_5827ce8;
extern Type059458a8 *D_5827cf8;

/* derived name: a level moved toward 1 while its seconds are positive and
 * toward 0 while they are negative, by the share of the seconds left that
 * the frame's time is; the seconds run out toward 0 */
static inline void fade(float &level, float &seconds, float time) /* derived name */
{
    if (level < 1.0f && seconds > 0.0f) {
        float up = level + time / seconds * (1.0f - level);
        level = up > 1.0f ? 1.0f : up;
        float left = seconds - time;
        seconds = left < 0.0f ? 0.0f : left;
    } else if (level > 0.0f && seconds < 0.0f) {
        float down = level + time / seconds * level;
        level = down < 0.0f ? 0.0f : down;
        float left = seconds + time;
        seconds = left > 0.0f ? 0.0f : left;
    }
}

/* derived name: slot 10, FUN_00a535c0: when bit 0 of +0x24 is set, the
 * base's slot 10, then the levels of the two components faded by the
 * frame's time, the first one's +0x38 held at or under its +0x5c */
// NONMATCHING: 143/145 in a module with func_00503fb0.cpp (isKindOf inlined
// there; single-unit it stays a call), 533 bytes as the base's: both
// components' fade down add `level + product` (`vaddss xmm0, xmm0, xmm2`)
// where this build gives `vaddss xmm0, xmm2, xmm0`. Writing the sum the other
// way round in the source changes nothing (rounds 1207C and 1212C): the
// operand order comes from a later stage than the IR's operand order.
void Object016b20d0::slot10(float time)
{
    if (!(unknown24 & 1))
        return;
    Object016aed28::slot10(time);
    if (Component00503fb0 *found = component(D_5827ce8)) {
        Object016b1f40 *first = static_cast<Object016b1f40 *>(static_cast<Object016b9108 *>(found));
        if (first->limit38 > first->range58.unknown4)
            first->limit38 = first->range58.unknown4;
        fade(first->level54, first->fade50, time);
    }
    if (Component00503fb0 *found = component(D_5827cf8)) {
        Object016b1fd0 *second =
            static_cast<Object016b1fd0 *>(static_cast<Object016b9108 *>(found));
        fade(second->level58, second->fade54, time);
    }
}
