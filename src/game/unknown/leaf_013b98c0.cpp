/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_object016b9108.h"
#include "tlg_types.h"

/* derived names: slot 13 of the vtable at 0x16d22f0 (its pointer at
 * 0x16d2368; leaf_013b92b0.cpp's class): the flag 4 at +0x188 of the third
 * argument set when an element of the array at +0x68 of its record at
 * +0x100 has, through its target (the reference at +0x38, else the one at
 * +0x28, the one chosen read again), a record at +0x48 whose bit 0 at +0x30
 * is set, else cleared (the flags read once, the result kept apart); then
 * FUN_00d4db60 for the object when its word at +0x18c is zero. The object
 * and the second argument are not read; the classes and the return type are
 * not traced. */
struct Object013b98c0; /* derived name */

struct State013b98c0 { /* derived name */
    u8 unknown0[0x30];
    u32 flags30; /* +0x30: bit 0 tested */
};

class Target013b98c0 : public Object016b9108 /* derived name; held by counted references */
{
  public:
    u8 unknown24[0x24];
    State013b98c0 *unknown48; /* +0x48 */
};

struct Element013b98c0 { /* derived name */
    u8 unknown0[0x28];
    Ref00503fb0<Target013b98c0> unknown28; /* +0x28: the target when +0x38 is empty */
    u8 unknown30[0x8];
    Ref00503fb0<Target013b98c0> unknown38; /* +0x38 */
};

/* the object one of the record's two references names: its flag 2 at
 * +0x44 set by slot 9 */
class Marked013b9620 : public Object016b9108 /* derived name; held by counted references */
{
  public:
    u8 unknown24[0x20];
    u32 flags44; /* +0x44 */
};

struct Record013b98c0 { /* derived name */
    u8 unknown0[0x38];
    u32 flags38; /* +0x38: flag 1 set by slot 9 */
    u8 unknown3c[0xc];
    u32 unknown48; /* +0x48: copied to the owner's +0x48 by slot 9 */
    u8 unknown4c[0x1c];
    Array05943280<Element013b98c0 *> elements; /* +0x68 */
    Ref00503fb0<Marked013b9620> unknown80;     /* +0x80: the one marked when +0x88 is empty */
    Ref00503fb0<Marked013b9620> unknown88;     /* +0x88 */
};

/* what the owner's +0x28 points at: a name at +0x10 */
struct Named013b9620 { /* derived name */
    u8 unknown0[0x10];
    Name name; /* +0x10 */
};

/* the component slot 9 looks for (D_5948f08's type): a counted reference
 * at +0xf8 */
struct Component013b9620 : Component00503fb0 { /* derived name */
    u8 unknown34[0xc4];
    AtomicRef0045c470<Object016b9108> referencef8; /* +0xf8 */
};

struct Owner013b98c0 { /* derived name */
    u8 unknown0[0x28];
    Named013b9620 *unknown28; /* +0x28 */
    u8 unknown30[0x8];
    u8 flags38; /* +0x38: flag 1 set when slot 9 finds no component */
    u8 unknown39[0xf];
    u32 unknown48; /* +0x48 */
    u8 unknown4c[0xac];
    AtomicRef0045c470<Object016b9108> referencef8; /* +0xf8: taken from the component once */
    Record013b98c0 *unknown100;                    /* +0x100 */
    u8 unknown108[0x80];
    u32 flags188; /* +0x188: flag 4 */
    int unknown18c;

    void updateFlag4(); /* derived name */
};

void FUN_00d4db60(Owner013b98c0 *owner); /* derived name */

/* the body of slot 13, which slot 9 runs too (inlined at 0x13b9824) */
inline void Owner013b98c0::updateFlag4()
{
    Record013b98c0 *record = unknown100;
    const u32 flags = flags188;
    u32 result = flags & ~4u;
    for (unsigned i = 0; i < record->elements.size(); ++i) {
        Element013b98c0 *element = record->elements.at(i);
        const Ref00503fb0<Target013b98c0> &target =
            element->unknown38.get() ? element->unknown38 : element->unknown28;
        const Target013b98c0 *object = target.get();
        if (object && object->unknown48 && (object->unknown48->flags30 & 1))
            result = flags | 4;
    }
    flags188 = result;
    if (!unknown18c)
        FUN_00d4db60(this);
}

void FUN_013b98c0(Object013b98c0 *, void *, Owner013b98c0 *owner) /* derived name */
{
    owner->updateFlag4();
}

/* derived names: the types asked for; not traced */
extern const Type00503fb0 *D_59453d0; /* the node's */
extern const Type00503fb0 *D_5948f08; /* the component's */

struct Object05938c40 { /* derived name: the object, seen from here */
    u8 unknown0[0xf38];
    int unknownf38; /* +0xf38: slot 13's body runs when it is 1 */
};

extern Object05938c40 *D_5938c40;

/* derived names: slot 9 of the vtable at 0x16d22f0 (its pointer at
 * 0x16d2340): when the owner holds no reference at +0xf8, the node its
 * +0x28 names (D_59453d0's type) and that node's component of D_5948f08's
 * type, whose reference at +0xf8 the owner takes; with none of them the
 * owner's flag 1 at +0x38 is set and nothing else is done. Then the
 * record's flag 1, its +0x48 copied, the flag 2 of the object its +0x88
 * (else +0x80) names, and slot 13's body when D_5938c40's +0xf38 is 1. */
void FUN_013b9620(Object013b98c0 *, Owner013b98c0 *owner) /* derived name */
{
    if (!owner->referencef8.get()) {
        Object016b85e0 *node = findNamed<Object016b85e0>(owner->unknown28->name, D_59453d0);
        unsigned next = 0;
        Component013b9620 *component =
            node ? static_cast<Component013b9620 *>(node->findComponent(D_5948f08, next)) : 0;
        if (!component) {
            owner->flags38 |= 1;
            return;
        }
        owner->referencef8 = component->referencef8;
    }
    owner->unknown100->flags38 |= 1;
    owner->unknown48 = owner->unknown100->unknown48;
    Record013b98c0 *record = owner->unknown100;
    const Ref00503fb0<Marked013b9620> &marked =
        record->unknown88.get() ? record->unknown88 : record->unknown80;
    marked.get()->flags44 |= 2;
    if (D_5938c40->unknownf38 == 1)
        owner->updateFlag4();
}
