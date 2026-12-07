/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_counted00969010.h"

/* derived names: the holder's object at +0x90 when it is of the type at
 * 0x58331f0: an int at +0x60 */
struct Target00963d70 : Object016b9108 { /* derived name */
    u8 unknown24[0x3c];
    int unknown60; /* +0x60 */
};

/* derived names: the holder's object at +0xa0 as FUN_00963d70 tests it: an
 * int at +0x50 */
struct Source00963d70 : Object016b9108 { /* derived name */
    u8 unknown24[0x2c];
    int unknown50; /* +0x50 */
};

/* derived names: what slot 9 of the holder's object at +0x88 is handed: the
 * target only while the caller holds a reference to it */
struct Arguments00963d70 { /* derived name */

    Arguments00963d70(Owner00963120 *owner_, void *unknown8_, Maker00969010 *maker40_,
                      Target00963d70 *target_, const Name *name_, int flag_)
        : owner(owner_), unknown8(unknown8_), maker40(maker40_), target(target_), name(name_),
          flag(flag_)
    {
    }

    Owner00963120 *owner;   /* +0x0: the record's owner */
    void *unknown8;         /* +0x8: the owner's +0x38 */
    Maker00969010 *maker40; /* +0x10: the holder's +0x40 */
    Target00963d70 *target; /* +0x18: the holder's +0x90 when its +0x60 is set, else null */
    const Name *name;       /* +0x20: the holder's name */
    int flag;               /* +0x28: the holder's +0xa0 is of both types and its +0x50 set */
};

/* derived names: the holder's object at +0x88 */
struct Maker00963d70 : Maker00969010 {                                 /* derived name */
    virtual Counted00969010 *make(const Arguments00963d70 &arguments); /* derived name; slot 9 */
};

extern const Type00503fb0 *D_5821200; /* derived name: the maker's type */
extern const Type00503fb0
    *D_5832eb8; /* derived name: a type of the holder's +0xa0 (leaf_00964020.cpp) */
extern const Type00503fb0 *D_5832ec8; /* derived name: the second type of the holder's +0xa0 */
extern const Type00503fb0 *D_58331f0; /* derived name: the target's type */

/* FUN_00963d70: when the holder's object at +0x88 is of the type at
 * 0x5821200 (or one derived from it), the object its slot 9 makes from
 * the record's owner, the holder's +0x40, its +0x90 (a reference held
 * across the call) and its name, kept at +0x10 of the record */
// NONMATCHING: 14/195 in the module: the base's frame is 0x48 (the build's 0x38)
// and its two cleanup flags (r12b, r13b) differ in the build; 497 bytes against 681 in a
// mini with func_00503fb0.cpp. Not traced. A cast helper (cookbook 16862) gave the same score
// and size (round 1587B, one compile, reverted).
void FUN_00963d70(Holder00963120 *holder, Record00963120 *record) /* derived name */
{
    Maker00969010 *maker = holder->unknown88;
    if (maker && maker->isKindOf(D_5821200)) {
        Owner00963120 *owner = record->owner;
        Object016b9108 *source = holder->makera0;
        const int flag = source && source->isKindOf(D_5832eb8) && source->isKindOf(D_5832ec8) &&
                         static_cast<Source00963d70 *>(source)->unknown50 != 0;
        Object016b9108 *object = holder->object90;
        Target00963d70 *target =
            object && object->isKindOf(D_58331f0) ? static_cast<Target00963d70 *>(object) : 0;
        record->made10 = static_cast<Maker00963d70 *>(maker)->make(Arguments00963d70(
            owner, owner->unknown38, holder->maker40,
            target && target->unknown60 ? Ref00503fb0<Target00963d70>(target).get()
                                        : Ref00503fb0<Target00963d70>().get(),
            &holder->name, flag));
    }
}
