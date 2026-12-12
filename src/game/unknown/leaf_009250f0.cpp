/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object01343880.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_object016c79e0.h"
#include "tlg_game_object01388080.h"
#include "tlg_game_object05945a38.h"

/* derived names: the component at +0x258 of the class below, as its slots
 * 20, 24 and 26 call it (leaf_00925210.cpp's Member00925210_258 the same
 * object: slots 15 and 16 take an int); handed to FUN_00c5a160. Slots 5 to 8
 * are Object01343880's. */
class Member009250f0 : public Object01343880 /* derived name */
{
  public:
    virtual void slot9();           /* derived name; not traced */
    virtual int slot10();           /* derived name; not traced */
    virtual void slot11();          /* derived name; not traced */
    virtual void slot12();          /* derived name; not traced */
    virtual void slot13();          /* derived name; not traced */
    virtual void slot14();          /* derived name; not traced */
    virtual void slot15(int value); /* derived name; not traced */
    virtual void slot16(int value); /* derived name; not traced */
    virtual void slot17(int value); /* derived name; not traced */
    virtual void slot18();          /* derived name; not traced */
    virtual void slot19();          /* derived name; not traced */
    virtual void slot20();          /* derived name; not traced */
    virtual void slot21();          /* derived name; not traced */
    virtual void slot22();          /* derived name; not traced */
    virtual int slot23();           /* derived name; not traced */
    virtual void slot24();          /* derived name; not traced */
    virtual void slot25(int value); /* derived name; not traced */
    virtual unsigned slot26();      /* derived name; bits, not traced */
    virtual void slot27();          /* derived name; not traced */
    virtual void slot28(int value); /* derived name; not traced */
    virtual void slot29();          /* derived name; not traced */
};

/* derived names: the object at +0x260 of the class below: slot 10 answers
 * whether a made object goes at +0x268, slot 11 gives the object for +0x258
 * from the node (FUN_00925490) */
class Source00925490 : public Object016b9108 /* derived name */
{
  public:
    virtual void slot5();                                       /* derived name; not traced */
    virtual void slot6();                                       /* derived name; not traced */
    virtual void slot7();                                       /* derived name; not traced */
    virtual void slot8();                                       /* derived name; not traced */
    virtual void slot9();                                       /* derived name; not traced */
    virtual bool slot10();                                      /* derived name; not traced */
    virtual Member009250f0 *slot11(class Object016b0d90 *node); /* derived name; not traced */

    u8 unknown24[0x44];
    int unknown68; /* +0x68: clears bit 4 of the node's +0x24 when set (FUN_0092ac70) */
};

/* derived names: the object made for +0x268 (FUN_00925490): flag 1 set at
 * +0x16 and 0x2403 or'ed into its flags at +0x34 */
struct Made00925490 : Object016b9108 { /* derived name */
    u8 unknown24[0x10];
    unsigned flags34; /* +0x34 */
};

/* derived names: the type of the components FUN_00925490 takes out (as
 * Object01343880's) and the type of the object made for +0x268 */
extern const Type00503fb0 *D_58218b8; /* derived name */
extern Type00503fb0 *D_598a008;       /* derived name */

/* derived names: not traced; members of the class below without a slot,
 * called by its slot 20 */
class Object016b0d90;
void FUN_0092ae10(Object016b0d90 *self); /* derived name */
void FUN_0092c480(Object016b0d90 *self); /* derived name */
void FUN_0092bdf0(Object016b0d90 *self); /* derived name */

/* derived names: the three names posted to the dispatcher of the record at
 * 0x5938c40 (leaf_00948040.cpp) */
void FUN_00948040(const Name &a, const Name &b, const Name &c); /* derived name */

/* derived names: the names a node of the class below posts with its own
 * from slot 20 (D_5821070) and slot 24 (D_5821074): namespace-scope Names
 * another unit defines */
extern Name D_5821070;
extern Name D_5821074;

/* derived names: the class whose vtable is at 0x16b0d90
 * (config/vtables.derived.base.txt, stored by FUN_0137c320, its destructor,
 * which ends in Object016c79e0's FUN_0092a190), a node over Object016c79e0
 * (tlg_game_object016c79e0.h, whose fields it uses): the node at +0x258 it
 * drives, the flags at +0x274 (bits 0 to 3 a state, bit
 * 27 and on flags kept: FUN_00925210, FUN_009251b0, FUN_009253a0), a flag
 * at +0x280 and two values at +0x284 and +0x288. Slots 20, 24 and 26 are
 * written here; the others are declared for their places. */
class Object016b0d90 : public Object016c79e0 /* derived name */
{
  public:
    virtual ~Object016b0d90();

    /* slots 5 to 7 are Object016b85e0's (0xc573b0, 0xc575d0, 0xc59010),
     * slots 8 and 9 Object016c79e0's (FUN_0092ac30, FUN_0092ac50) */
    virtual void slot10();          /* derived name; not traced */
    virtual void slot11();          /* derived name; not traced */
    virtual void slot12();          /* derived name; not traced */
    virtual void slot13();          /* derived name; not traced */
    virtual void slot14();          /* derived name; not traced */
    virtual void slot15();          /* derived name; not traced */
    virtual void slot16();          /* derived name; not traced */
    virtual void slot17();          /* derived name; not traced */
    virtual void slot18();          /* derived name; not traced */
    virtual void slot19();          /* derived name; FUN_00924a10, not traced */
    virtual void slot20();          /* FUN_009250f0 */
    virtual void slot21();          /* derived name; FUN_009251b0 */
    virtual void slot22();          /* derived name; FUN_00925210 */
    virtual void slot23();          /* derived name; FUN_00925260 */
    virtual void slot24(int value); /* FUN_009252b0 */
    virtual void slot25();          /* derived name; FUN_009253a0 */
    virtual void slot26();          /* FUN_009253e0 */
    virtual int slot27();           /* FUN_00925490 */

    int FUN_0092ac70(); /* derived name */

  private:
    u8 unknown4a4[0x1c];
    int unknown4c0; /* +0x4c0: 1 while FUN_0092ac70 sets neither flag of the registry */
};

/* derived names: slot 20 of the vtable at 0x16b0d90: after FUN_0092ae10 and
 * FUN_0092c480, when FUN_0092ac70 allows it, state bit 0 is set and the
 * value at +0x288 is there, the value is copied to +0x284, the state set to
 * 3, FUN_0092bdf0 run and the name posted; otherwise slot 24 with 1, and bit
 * 7 of +0x24 set when bit 0 of +0x280 is */
void Object016b0d90::slot20()
{
    FUN_0092ae10(this);
    FUN_0092c480(this);
    if (FUN_0092ac70() && (flags274 & 1) && unknown288) {
        unknown284 = unknown288;
        flags274 = (flags274 & 0xf0000000) | 3;
        FUN_0092bdf0(this);
        FUN_00948040(D_5821070, name, Name());
    } else {
        slot24(1);
        if (unknown280 & 1)
            unknown24 |= 0x80;
    }
}

/* derived names: slot 24 of the vtable at 0x16b0d90: when state bit 1 is
 * set, a nonzero value sets the state to 1 and hands the node at +0x258
 * (when there) its slot 12 and FUN_00c5a160; zero sets bits 2 and 3 to 1
 * and calls the node's slots 15 (1), 16, 25 and 17 (0); then the name is
 * posted */
void Object016b0d90::slot24(int value)
{
    if (flags274 & 2) {
        if (value) {
            flags274 = (flags274 & 0xf0000000) | 1;
            if (unknown258.get()) {
                unknown258.get()->slot12();
                FUN_00c5a160(unknown258.get());
            }
        } else {
            flags274 = (flags274 & ~0xcu) | 4;
            unknown258.get()->slot15(1);
            unknown258.get()->slot16(0);
            unknown258.get()->slot25(0);
            unknown258.get()->slot17(0);
        }
    }
    FUN_00948040(D_5821074, name, Name());
}

/* derived name: the base-object destructor (D2, FUN_0137c320; FUN_0137c310,
 * slot 0, the complete one, a jump to it; FUN_0137c3c0, slot 1, the
 * deleting one): slot 24 with 1 (state 1, the node at +0x258 told, the name
 * posted), then Object016c79e0's destructor (FUN_0092a190). The destructor
 * is the class's key function, so this file emits the vtable. */
Object016b0d90::~Object016b0d90()
{
    slot24(1);
}

/* derived names: slot 26 of the vtable at 0x16b0d90: flag bit 31 set; with
 * the node at +0x258 there, the node's slot 28 with 0x30, then its slot 26's
 * bits with the root's flags at +0x20 (read first): bit 5 calls the node's
 * slot 29 while state bit 1 is set, bit 4 calls this object's slots 24 (1)
 * and 19 */
void Object016b0d90::slot26()
{
    flags274 |= 0x80000000;
    if (unknown258.get()) {
        const int own = flags;
        unknown258.get()->slot28(0x30);
        const unsigned bits = unknown258.get()->slot26() | own;
        if ((flags274 & 2) && (bits & 0x20))
            unknown258.get()->slot29();
        if (bits & 0x10) {
            slot24(1);
            slot19();
        }
    }
}

/* derived names: slot 27 of the vtable at 0x16b0d90: unless +0x238 is
 * 10004, every component of the type at 0x58218b8 is taken out of the node
 * (FUN_00c5a160; the index stays where one goes, the count read once); then,
 * unless the state is 1 with bit 27 clear, bit 4 of +0x24 set and, with the
 * object at +0x260 there, an object made under the empty name for +0x268
 * when its slot 10 says so (flagged), its slot 11's object put at +0x258,
 * the state set to 1 and +0x494 to 1. Returns 0 only for a missing +0x260. */
int Object016b0d90::slot27()
{
    if (unknown238 != 10004) {
        const unsigned count = components.size();
        int index = 0;
        for (unsigned i = 0; i < count; ++i) {
            Object016b9108 *component = componentAt(index);
            if (component && component->isKindOf(D_58218b8))
                FUN_00c5a160(static_cast<Object01343880 *>(component));
            else
                ++index;
        }
    }
    if ((flags274 & 0x8000001) == 1)
        return 1;
    unknown24 |= 0x10;
    if (!source260.get())
        return 0;
    if (source260.get()->slot10()) {
        made268.set(D_5945a38->object(Name(), D_598a008));
        made268.get()->flags16 |= 1;
        made268.get()->flags34 |= 0x2403;
    }
    unknown258.set(source260.get()->slot11(this));
    flags274 = (flags274 & 0xf0000000) | 1;
    unknown494 = 1;
    return 1;
}

/* derived names: the registry at +0xa8 of the object at 0x57c9390, as far
 * as FUN_0092ac70 sets its two flags */
struct Member057c9390_a8 { /* derived name */
    u8 unknown0[0x21b0];
    int unknown21b0; /* +0x21b0 */
    int unknown21b4; /* +0x21b4 */
};

struct Object057c9390 { /* derived name: the object, seen from here */
    u8 unknown0[0xa8];
    Member057c9390_a8 *unknowna8; /* +0xa8 */
};

extern Object057c9390 *D_57c9390;

/* derived names: called by slot 20: the node at +0x258 attached to this one
 * (slot 5, under the world's write lock) when it is not this one's already;
 * then, with a parent, the value at +0x288 and the node's slot 10 saying so,
 * bit 4 of +0x24 follows the source's +0x68 (cleared when set), +0x4c0 is
 * set unless +0x334 or bit 0 of +0x278 sets the registry's first flag, and
 * the node's slot 23 may set its second (+0x4c0 cleared again); returns 1
 * past the slot 10 test, else 0 */
int Object016b0d90::FUN_0092ac70()
{
    Member009250f0 *node = unknown258.get();
    if (node->unknown28 != this) {
        D_5938c40->world->lockWrite();
        addChild(node);
        D_5938c40->world->unlockWrite();
    }
    if (!parent || !unknown288 || !unknown258.get()->slot10())
        return 0;
    if (source260.get()->unknown68)
        unknown24 &= ~0x10;
    else
        unknown24 |= 0x10;
    unknown4c0 = 1;
    if (unknown334 || (flags278 & 1)) {
        D_57c9390->unknowna8->unknown21b0 = 1;
        unknown4c0 = 0;
    }
    if (unknown258.get()->slot23()) {
        D_57c9390->unknowna8->unknown21b4 = 1;
        unknown4c0 = 0;
    }
    return 1;
}
