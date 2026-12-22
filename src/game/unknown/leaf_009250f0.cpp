/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_creation.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object01343880.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_object016c79e0.h"
#include "tlg_game_object01388080.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_objects057c9390.h"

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

/* derived names: a job queued on the node below, in the locked array at
 * +0x240 (tlg_game_job0137c420.h's, queued by FUN_0137c420): a counted
 * object whose slot 3 is run with the node (FUN_00925770) */
class Held016c79e0_240 : public Counted00c14bc0 /* derived name */
{
  public:
    virtual void slot3(class Object016b0d90 *node); /* derived name */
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

/* derived names: the constructor of the class at 0x16c79e0 ("TricoParticleEntity",
 * the parent of "TricoEmitter": FUN_00925b30 at 0x929fde), inlined into the
 * creator below: Object016b85e0's constructor (0xc55320), the members set, then
 * the body: the references at +0x2f0 and +0x2d0 emptied in two loops and the
 * one at +0x310, the matrix at +0x3b0 made the identity, and the node appended
 * to the registry's array under the array's lock (0x924838 to 0x9249b5).
 * The four locked arrays are default-initialized: the base zeroes only their
 * first 16 bytes (`vmovups xmmword [rbx+0x240]`, no store to +0x250 before
 * the index's). The append is the array's push() implicitly instantiated
 * here (FUN_00951e70, its only caller this function: the one call is two in
 * the base, 0x924933 and 0x9249a0, over the temporary's null test, so the
 * body was visible in this unit and not inlined there) */
inline Object016c79e0::Object016c79e0(const Name &name)
    : Object016b85e0(name), unknown238(10004), unknown258(), source260(), made268(), name270(),
      flags274(0), flags278(0), StartFlags(8), unknown280(0), unknown284(0), unknown288(0),
      reference290(), unknown2c8(100.0f), CheckLightRange(100.0f), references2d0(), references2f0(),
      reference310(), unknown330(0), reference338(), unknown348(0), unknown350(0), unknown360(),
      unknown390(0.0f, -1.0f, 0.0f, 1.0f), unknown3a0(0), unknown430(1), unknown434(0),
      unknown438(0), unknown440(), sortFlags(0), sortID(0), collisionYType(0), collisionY(0.0f),
      collisionYAngle(0.0f), unknown474(0), caseOfOverspeed2Cmd(0), speedLimitter(0.0f),
      cloneFirstTime(-1.0f), cloneTime(-1.0f), unknown48c(0), unknown490(0), unknown494(0),
      lightingOption(0), name49c(), name4a0(), unknown4a4(1.0f), pauseDelayTime(0.0f),
      unknown4ac(0.0f), drawSafeLength(10000.0f), unknown4b4(1.0f), unknown4b8(0), opState(0),
      unknown4c0(1), checkDemoAnimLights(0), aliveCounter(0)
{
    for (int i = 0; i < 4; ++i)
        references2f0[i].clear();
    for (int i = 0; i < 4; ++i)
        references2d0[i].clear();
    reference310.clear();
    for (int i = 0; i < 4; ++i)
        for (int j = 0; j < 4; ++j)
            matrix3b0[i][j] = i == j ? 1.0f : 0.0f;
    if (Member057c9390_a8 *registry = D_57c9390->unknowna8) {
        registry->entities10.lock.lock();
        registry->entities10.push(Ref00503fb0<Object016c79e0>(this));
        registry->entities10.lock.unlock();
    }
}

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
    /* inlined into its creator FUN_00924230: the base's constructor, then
     * "Command" cleared after the vptr's store (0x9249cd) */
    Object016b0d90(const Name &name) : Object016c79e0(name), Command(0) {}

    virtual ~Object016b0d90();

    /* slots 5 to 7 are Object016b85e0's (0xc573b0, 0xc575d0, 0xc59010),
     * slots 8 and 9 Object016c79e0's (FUN_0092ac30, FUN_0092ac50) */
    virtual void slot10();          /* derived name; not traced */
    virtual void slot11();          /* derived name; not traced */
    virtual void slot12();          /* derived name; not traced */
    virtual void slot13();          /* derived name; not traced */
    virtual void slot14(int value); /* derived name; FUN_0137c760 */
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
    virtual void slot28();          /* FUN_00925770 */

    int FUN_0092ac70(); /* derived name */

  private:
    int Command; /* +0x4cc: "Command" */
};

/* derived name: the type of the class above ("TricoEmitter", FUN_0092ddb0 at
 * 0x939513) */
extern Type00503fb0 *D_5820840;

/* derived name: the creator of Object016b0d90, of FUN_002188b0's signature
 * (the first argument is not used): the object's 0x4d0 bytes are allocated,
 * the creation lock taken, the type left for Object016b9108's constructor
 * (`mov [0x59458a8], rax` at 0x924341) and the object constructed in place */
Object016b9108 *FUN_00924230(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object016b0d90));
    D_59458a4.lock();
    D_59458a8 = D_5820840;
    return new (memory) Object016b0d90(name);
}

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

/* derived names: slot 28 of the vtable at 0x16b0d90: the command left in
 * the node carried out by its slot (1 to 3 slots 10 to 12, 5 slot 13, 6 and
 * 7 slot 14 with 0 and 1, 10 slot 17; the slots queue jobs, 0x137c3e0) and
 * cleared; then, when flag bit 28 says a job was queued or the array holds
 * one, under the array's lock with bit 26 set (which refuses new jobs) every
 * job run with the node, the array emptied and both bits cleared */
// NONMATCHING: 132/182 by position, 728 of 728 bytes, every instruction the base's in a mini;
// everything left is one cause, the compiler's (round 2154C): with a no-byte instruction on each side of
// every locked instruction, put into the linked IR by hand, the registers are the base's,
// and none of 47 rowed functions changes. See leaf_00b527b0.cpp.
void Object016b0d90::slot28()
{
    if (Command) {
        switch (Command) {
        case 1:
            slot10();
            break;
        case 2:
            slot11();
            break;
        case 3:
            slot12();
            break;
        case 5:
            slot13();
            break;
        case 6:
            slot14(0);
            break;
        case 7:
            slot14(1);
            break;
        case 10:
            slot17();
            break;
        }
        Command = 0;
    }
    if (!(flags274 & 0x10000000) && references240.size() == 0)
        return;
    references240.lock.lock();
    flags274 |= 0x4000000;
    const unsigned count = references240.size();
    if (count == 0) {
        references240.lock.unlock();
        return;
    }
    for (unsigned i = 0; i < count; ++i) {
        Held016c79e0_240 *job = references240.at(i).get();
        if (job)
            job->slot3(this);
    }
    references240.removeAll();
    flags274 &= ~0x14000000;
    references240.lock.unlock();
}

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
    if (node->node != this) {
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
