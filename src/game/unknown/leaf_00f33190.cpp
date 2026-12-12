/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_base016b4560.h"
#include "tlg_game_object012ada80.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_object016beeb0.h"
#include "tlg_game_owner00f707b0.h"
#include "tlg_game_query01345900.h"
#include "tlg_device_thunk.h"
#include <functional>

/* derived name: the pair of tables of Object016beeb0 (the first, the type its
 * creator FUN_00f2b750 takes) and of the class below (the second, FUN_00f31f60's) */
extern Tables00c1ac70 D_5ace6b8;

/* derived names: the types of the four components an object of
 * Object016beeb0 finds on its node (0xf32662, 0xf3279d, 0xf327f6, 0xf32856:
 * the same four as Object016c1520's, func_010ef520.cpp) */
extern Type00503fb0 *D_57db090;
extern Type00503fb0 *D_5814678;
extern Type00503fb0 *D_5814e08;
extern Type00503fb0 *D_5829020;

struct Object00f509d0;                              /* leaf_00f509d0.cpp */
void FUN_00f509d0(Object00f509d0 *self, int event); /* derived name */

/* derived name: given an object the run holds (+0x2f8 in pass 1, +0x2f0
 * otherwise) and a callback, FUN_00f509d0's address or null (0xf32da6,
 * 0xf32e76); not traced */
void FUN_00f50f60(Released0101ece0 *object, void (*callback)(Object00f509d0 *, int));

/* derived names: the batch of an element of the run's array handed to the
 * world (0xf330f1: its pointer and count, a zero and its int at +0x14) */
void FUN_00f51450(View010ef7f0 *batch);

/* derived names: the class whose vtable is at 0x16beee8
 * (config/vtables.derived.base.txt, stored by FUN_00f31f60 FUN_00f33190), over
 * Base016b4560 (its creator FUN_00f31f60 clears the int at +0x24 before the
 * vptr store), with a counted reference at +0x28, released after the loop (cleared, then the count dropped). 0x30 bytes (`mov edi, 0x30` before operator
 * new in the creator). FUN_00f33540, slot 1, is the deleting destructor. The
 * destructor of FUN_00f707b0 (leaf_00f707b0.cpp) with these members. */
class Object016beee8 : public Base016b4560 /* derived name */
{
  public:
    Object016beee8(const Name &name) : Base016b4560(name) {}

    virtual ~Object016beee8();
    virtual void slot5(Context016b4560 *context); /* derived name; FUN_00f320c0, not traced */
    virtual void slot6();                         /* derived name; FUN_00c1b350, not traced */

  private:
    Ref00503fb0<Object016b9108>
        held28; /* +0x28: null from the constructor; released after the loop */
};

/* derived names: the object's run in a pass of the maker's slot 5, inlined
 * there: bound in its first pass 1 (the components of the four types, the
 * node, the owner's pointer at +0xb8, the object entered in the owner's
 * array of references, the owner twice, 0xf3265e to 0xf328d2), then, while
 * the owner lets it, its slots and rates set up; in pass 1 the owner's
 * speed set for its level and the array's batches handed on, in the other
 * passes the array at +0x290 given its values. Object016c1520's run
 * (func_010ef520.cpp) without the worker. */
static void run(Object016beeb0 *object, Context016b4560 *context) /* derived name */
{
    const int pass = context->pass678;
    if (pass == 1) {
        if (!object->bound224) {
            Object016b85e0 *node = context->node;
            object->componentc0 = node->component(D_57db090);
            object->unknown240 = node;
            Owner00f707b0 *holder = static_cast<Owner00f707b0 *>(object->owner.get());
            object->unknown248 = holder->unknownb8;
            holder->held.add(Ref00503fb0<Object016b9108>(object));
            object->componentc8 = node->component(D_5814678);
            object->componentd0 = node->component(D_5814e08);
            object->componentd8 = node->component(D_5829020);
            Boy00f320c0 *boy = static_cast<Boy00f320c0 *>(object->owner.get());
            object->owner250 = boy;
            object->owner258 = boy;
        }
    } else if (!object->active220)
        return;
    Owner00f707b0 *holder = static_cast<Owner00f707b0 *>(object->owner.get());
    if (!holder || !object->componentc0 || holder->unknownb0 || object->unknown1ac)
        return;
    object->FUN_013cd810(context, holder, object->name210, pass != 2);
    if (pass == 1 && !object->bound224) {
        holder->startRate(object->name210);
        object->readRate();
        object->makeSlots();
        object->FUN_00f2c5d0();
        object->active220 = 1;
    } else {
        object->readRate();
        object->resetSlots();
    }
    if (object->done214)
        return;
    if (pass == 1) {
        FUN_00f50f60(object->object2f8, FUN_00f509d0);
        Boy00f320c0 *boy = object->owner258;
        const int level = boy->level19c;
        Speed00f320c0 *speed = &boy->speed288;
        object->selector300.select(
            level, [speed](float period) { speed->setPeriod(period); },
            [speed]() { speed->setPeriod(speed->period2c); });
        const int count = object->array108.size();
        for (int i = 0; i < count; ++i) {
            Element013cd320 &element = object->array108[i];
            if (element.unknown8) {
                View010ef7f0 view = {element.unknown0, static_cast<unsigned>(element.unknown8), 0,
                                     element.unknown14};
                FUN_00f51450(&view);
            }
            if (object->array108[i].unknown20)
                object->FUN_013cdc40(&object->array108[i]);
        }
    } else {
        for (unsigned i = 0; i < object->array290.size(); ++i)
            object->array290[i].object8->apply(object->array290[i].value10);
        FUN_00f50f60(object->object2f0, 0);
        object->FUN_013cd5c0();
    }
    if (pass == 2 && !object->bound224)
        object->bound224 = 1;
}

/* derived names: slot 5, the slot 5 of FUN_00fc5680 (leaf_00fc5a20.cpp) for
 * the objects of Object016beeb0's type, with the object named
 * "Param_boyA_choice" (0x15c50fc), when this thread may use it, held by
 * the maker (+0x28) once the object is made, and the object's run inlined */
// NONMATCHING: 4301 bytes against 4291 in a mini (m320.sh: this unit, owner00f707b0.cpp,
// func_00cbb000.cpp, leaf_00cbc5a0.cpp, func_00503fb0.cpp), opcode ratio 0.860 (8 compiles). The
// level's select is Selector013d3ca0<float>::select (FUN_013d3ca0), inlined: its two copies of the
// functions are the base's (slot 0, then the three-arm copy, 0xf32eac to 0xf32ee0). Left: the
// lookup's result kept as "not found" in the base (`mov r15b, 1` before the third table's loop
// 0xf32f57, cleared after the call 0xf32fe1, `test r15b, r15b; je` 0xf3302e) where here it is
// "found" (set after the call, `jne` past `missing`), FUN_013d3ca0's own residual; the entry's
// name assigned with the old name compared (0xf321a4, the rowed twin FUN_00fc5680 is module-only
// there too); the thread flag's TLS form (mini); the rate push's growth (the open split of
// tlg_game_block.h, as Object016c1520's run).
void Object016beee8::slot5(Context016b4560 *context)
{
    if (!context)
        return;
    Owner00f707b0 *owner = static_cast<Owner00f707b0 *>(context->component670);
    void *group = context->group668;
    Object016beeb0 *object = static_cast<Object016beeb0 *>(owner->object(name.index));
    if (!object) {
        Entry00f516f0 entry;
        object = static_cast<Object016beeb0 *>(
            D_5945a38->object(Name(), reinterpret_cast<Type00503fb0 *>(D_5ace6b8.first)));
        if (object) {
            entry.object = object;
            entry.name = name;
            owner->registry.push(entry);
            object->registry = &owner->registry;
            object->maker = this;
            object->held.set(group);
            Object016b9108 *choice = usableNamed(Name("Param_boyA_choice"));
            object->maker->held28 = Ref00503fb0<Object016b9108>(choice);
            object->owner = AtomicRef0045c470<Object016b9108>(owner);
        }
    }
    if (context->code == fourCharCode('X', 'A', 'A', 'S') && context->topTransform() &&
        (context->mode4 == 2 || context->mode4 == 3))
        run(object, context);
}

/* derived name: the complete destructor: every object of Object016beeb0's
 * table is taken out of its owner's array, the owner held meanwhile by a
 * counted reference, every reference to it taken out last first; then
 * the members and the base's destructor, inlined. */
Object016beee8::~Object016beee8()
{
    Registry00cb8240 *registry = D_5ace6b8.first;
    Array01343a80<Object016b9108 *> objects;
    unsigned count = FUN_00cb8240(registry, &objects);
    for (unsigned i = 0; i < count; ++i) {
        Object016beeb0 *object = static_cast<Object016beeb0 *>(objects.at(i));
        AtomicRef0045c470<Object016b9108> owner(object->owner);
        if (owner.get())
            static_cast<Owner00f707b0 *>(owner.get())->held.removeEvery(object);
    }
}
