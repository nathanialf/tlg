/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_component002a45c0.h"
#include "tlg_game_name.h"
#include "tlg_game_object01388080.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_hks.h"

/* derived names: a reader of one argument of the frame (as
 * leaf_0046f770.cpp's) */
struct ArgumentReader00c8c290 { /* derived name */

    explicit ArgumentReader00c8c290(lua_State *state_)
        : state(state_), unknown8(0), unknown14(0), unknown18(0)
    {
        index =
            -(int)((unsigned long)((char *)state_->top - (char *)state_->base) / sizeof(HksObject));
    }

    lua_State *state; /* +0x0 */
    void *unknown8;   /* +0x8 */
    int index;        /* +0x10 */
    int unknown14;    /* +0x14 */
    int unknown18;    /* +0x18 */
};

void FUN_00c8c290(ArgumentReader00c8c290 *reader, Object016b9108 **object); /* derived name */

extern Type00503fb0 *D_5939080; /* derived name: the node's type */

/* derived name: the object the frame's first argument holds (the reader's
 * slot is the name's after it, 0x46c126) */
static inline Object016b9108 *objectArgument(lua_State *state)
{
    Object016b9108 *object = 0;
    ArgumentReader00c8c290 reader(state);
    FUN_00c8c290(&reader, &object);
    return object;
}

/* derived names: the object at +0x70 of the found object: slot 37 takes a
 * value (not traced) */
class Object0046bf30_70 : public Object016b9108 /* derived name */
{
  public:
    virtual void slot5();           /* derived name; not traced */
    virtual void slot6();           /* derived name; not traced */
    virtual void slot7();           /* derived name; not traced */
    virtual void slot8();           /* derived name; not traced */
    virtual void slot9();           /* derived name; not traced */
    virtual void slot10();          /* derived name; not traced */
    virtual void slot11();          /* derived name; not traced */
    virtual void slot12();          /* derived name; not traced */
    virtual void slot13();          /* derived name; not traced */
    virtual void slot14();          /* derived name; not traced */
    virtual void slot15();          /* derived name; not traced */
    virtual void slot16();          /* derived name; not traced */
    virtual void slot17();          /* derived name; not traced */
    virtual void slot18();          /* derived name; not traced */
    virtual void slot19();          /* derived name; not traced */
    virtual void slot20();          /* derived name; not traced */
    virtual void slot21();          /* derived name; not traced */
    virtual void slot22();          /* derived name; not traced */
    virtual void slot23();          /* derived name; not traced */
    virtual void slot24();          /* derived name; not traced */
    virtual void slot25();          /* derived name; not traced */
    virtual void slot26();          /* derived name; not traced */
    virtual void slot27();          /* derived name; not traced */
    virtual void slot28();          /* derived name; not traced */
    virtual void slot29();          /* derived name; not traced */
    virtual void slot30();          /* derived name; not traced */
    virtual void slot31();          /* derived name; not traced */
    virtual void slot32();          /* derived name; not traced */
    virtual void slot33();          /* derived name; not traced */
    virtual void slot34();          /* derived name; not traced */
    virtual void slot35();          /* derived name; not traced */
    virtual void slot36();          /* derived name; not traced */
    virtual void slot37(int value); /* derived name; not traced */
};

/* derived names: an object of the type D_57d79c0 points to (or of one
 * derived from it): a node at +0x28, a mode at +0x60, and the object at
 * +0x70 when +0x68 is set */
class Object0046bf30 : public Object016b9108 /* derived name */
{
  public:
    u8 unknown24[0x4];
    Object016b85e0 *node28; /* +0x28 */
    u8 unknown30[0x30];
    int mode60;                   /* +0x60 */
    void *unknown68;              /* +0x68 */
    Object0046bf30_70 *unknown70; /* +0x70 */
};

/* the record at +0x50 of the record at +0x900 (not traced) */
struct Record0046bf30_900_50; /* derived name */

/* the record at +0x900 of the record at +0x38 of the object at 0x57c9390 */
struct Record0046bf30_900 { /* derived name */
    u8 unknown0[0x50];
    Record0046bf30_900_50 *unknown50; /* +0x50 */
};

struct Record0046bf30_38 { /* derived name */
    u8 unknown0[0x900];
    Record0046bf30_900 *unknown900; /* +0x900 */
};

struct Record0046bf30 { /* derived name */
    u8 unknown0[0x38];
    Record0046bf30_38 *unknown38; /* +0x38 */
};

extern Record0046bf30 *D_57c9390;
extern Type00503fb0 *D_57d79c0; /* derived name: the found object's type */
extern const Name D_57cb0d8;    /* derived name: the key of the node's record */
extern Name D_57d79c8;          /* derived name: the record's kind */
extern Name D_57d5800;          /* derived name */
extern Name D_57d5804;          /* derived name: mode 0 */
extern Name D_57d5808;          /* derived name: mode 1 */
extern Name D_57d580c;          /* derived name: mode 2 */

/* the object of a record (not traced) */
Object016b9108 *FUN_004b7700(Record0046bf30_900_50 *self, Component00503fb0 *record,
                             int unknown2); /* derived name */
void FUN_004b0d60(Object0046bf30 *object);  /* derived name; not traced */
/* returns 1, or 2 when the id it settles on is D_57d6b98's (0x4828e3); one
 * base caller tests it against 1 (0x4a3ef3), this one does not read it */
int FUN_00482460(Record0046bf30_900 *self, Object016b85e0 *node); /* derived name; not traced */

/* derived name: the record of the kind D_57d79c8 under the key D_57cb0d8 of
 * the first grandchild of the node that has one, else null, looked up under
 * the world's reader lock (given back on each way out: two drops, 0x46c067
 * and 0x46c09a) */
static inline Component00503fb0 *grandchildRecord(const Object016b85e0 *node)
{
    D_5938c40->world->lockRead();
    for (const Ref00503fb0<Object016b85e0> *child = node->children, *end = child + node->childCount;
         child != end; ++child) {
        const Object016b85e0 *parent = child->get();
        for (const Ref00503fb0<Object016b85e0> *it = parent->children,
                                               *last = it + parent->childCount;
             it != last; ++it) {
            Component00503fb0 *record = FUN_002a45c0(it->get(), &D_57cb0d8, 1);
            if (record && record->name58 == D_57d79c8) {
                D_5938c40->world->unlockRead();
                return record;
            }
        }
    }
    D_5938c40->world->unlockRead();
    return 0;
}

/* derived names: a script C function: the first argument a node of the
 * type D_5939080 points to (or one derived from it); the record of the
 * kind D_57d79c8 of the first of its grandchildren that has one, searched
 * under the world's reader lock; that record's object (FUN_004b7700) of the
 * type D_57d79c0 points to is told the second argument's name: D_57d5800
 * runs FUN_004b0d60 and slot 37 of its object at +0x70 with 1, the three
 * after it set its mode to 0, 1 or 2. Returns 0. */
// NONMATCHING: mini (with func_00503fb0.cpp) 754 bytes against 758, 162/186, every block the
// base's. Left: scheduling only: the state's reload for the name (`mov rsi, [rbp-0x68]`) placed
// before the found object's null test where the base has it after the type walk (0x46c122); the
// record at +0x900 read in an interleave with the node's load where the base reads the whole chain
// first into rdi (0x46c1af; lead: the chain read before the node in the source)
int FUN_0046bf30(lua_State *state) /* derived name */
{
    Object016b9108 *argument = objectArgument(state);
    if (!argument || !argument->isKindOf(D_5939080))
        return 0;
    Object016b85e0 *node = static_cast<Object016b85e0 *>(argument);
    Component00503fb0 *record = grandchildRecord(node);
    if (!record)
        return 0;
    Object016b9108 *found = FUN_004b7700(D_57c9390->unknown38->unknown900->unknown50, record, -1);
    if (!found || !found->isKindOf(D_57d79c0))
        return 0;
    Object0046bf30 *object = static_cast<Object0046bf30 *>(found);
    Name name = nameArgument(state, 2);
    if (name == D_57d5800) {
        FUN_004b0d60(object);
        if (object->unknown68)
            object->unknown70->slot37(1);
    } else {
        int mode = -1;
        if (name == D_57d5804)
            mode = 0;
        else if (name == D_57d5808)
            mode = 1;
        else if (name == D_57d580c)
            mode = 2;
        if (mode >= 0) {
            object->mode60 = mode;
            Object016b85e0 *node28 = object->node28;
            FUN_00482460(D_57c9390->unknown38->unknown900,
                         node28 ? (node28->parent ? node28->parent->parent : 0) : 0);
        }
    }
    return 0;
}
