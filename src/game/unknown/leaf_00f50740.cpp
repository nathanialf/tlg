/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_fadeparam013f9ca0.h"
#include "tlg_game_object016b9108_inline.h"
#include "tlg_game_object016d3908.h"

/* derived names: the class whose vtable is at 0x16bf2e8
 * (config/vtables.derived.base.txt), derived from Object016d3908: slot 2 is
 * its own (FUN_00f50140: the base's slot 2, then every listener of the model told
 * of the object through its slot 2, the count read again after each one,
 * then the int at +0x70 cleared), slot 3 FUN_00f501a0 (not traced), slot 4
 * FUN_00f501f0 (below), the rest the base's; the class of
 * 0x16bf330's (FUN_00f50740) is its twin through slot 5. Its destructor is the
 * implicit one (slots 0 and 1 hold the base's pair): slot 2 is the key
 * function, so this file emits the vtable. It is in this file with its
 * twin: the two slot 4s are the callers of the file's own FUN_00f53a70. */
class Object016bf2e8 : public Object016d3908 /* derived name */
{
  public:
    virtual void slot2(); /* derived name */
    virtual void slot4(); /* derived name: FUN_00f501f0 */

  private:
    int unknown70; /* +0x70: the index of the model's listener in use; cleared after the listeners are told */
};

/* derived names: the class whose vtable is at 0x16bf330
 * (config/vtables.derived.base.txt), derived from Object016d3908: slot 2 is
 * its own (FUN_00f50740: the base's slot 2, then every listener of the model told
 * of the object through its slot 5, the count read again after each one,
 * then the int at +0x70 cleared), slot 3 FUN_00f507a0 (not traced), slot 4
 * FUN_00f507f0 (below), the rest the base's; the class of
 * 0x16bf2e8's (FUN_00f50140) is its twin through slot 2. Its destructor is the
 * implicit one (slots 0 and 1 hold the base's pair): slot 2 is the key
 * function, so this file emits the vtable. */
class Object016bf330 : public Object016d3908 /* derived name */
{
  public:
    virtual void slot2(); /* derived name */
    virtual void slot4(); /* derived name: FUN_00f507f0 */

  private:
    int unknown70; /* +0x70: the index of the model's listener in use; cleared after the listeners are told */
};

/* derived name: the record of HomingHandTarget's type (leaf_00991bf0.cpp) */
extern Type00503fb0 *D_58222f8;

/* derived names: FUN_00f53a70, one of the model's object's references
 * replaced by the model's own through the object's setter, unless the one
 * it holds now (the getter's) is not a hang target (HomingHandTarget) or is
 * one whose int at +0x30 is zero. The setter and the getter are pointers to
 * members; the function is this file's own (static), so the adjustments its
 * callers all give as zero are gone from its arguments (the setter's
 * function in rsi, the getter's in rdx, the reference in rcx): the callers
 * hand it the pairs of a table in a loop of four, so the pairs are not
 * constants when the unit prices the call (220 to 225 with the kind test's
 * own compare in line, isA; 155 with constant pairs, which goes into the
 * callers); the unit then unrolls the loop and the link, seeing every
 * adjustment zero, drops them. Its two callers are the two slot 4s of
 * this file (FUN_00f501f0, FUN_00f507f0): with one it would go into it.
 * Equal to the base (93 instructions, 335 bytes) in a probe module of this
 * unit with derivesFrom defined (rounds 904C, 914C). */
static void FUN_00f53a70(FadeModel013d4610 *model,
                         void (Object013cfb60::*set)(AtomicRef0045c470<Object016b9108>),
                         AtomicRef0045c470<Object016b9108> *(Object013cfb60::*get)(),
                         const AtomicRef0045c470<Object016b9108> &reference) /* derived name */
{
    Object016b9108 *current = (model->unknown258->*get)()->get();
    if (current && (!isA(current, D_58222f8) ||
                    static_cast<HomingHandTarget *>(current)->allowPAOverwrite == 0))
        return;
    (model->unknown258->*set)(reference);
}

/* derived names: the setter and the getter of each of the model's four
 * references (the object's first four pairs) */
static const struct ReferenceAccess00f507f0 { /* derived name */
    void (Object013cfb60::*set)(AtomicRef0045c470<Object016b9108>);
    AtomicRef0045c470<Object016b9108> *(Object013cfb60::*get)();
} REFERENCES[4] = {
    /* derived name */
    {&Object013cfb60::FUN_013cfaa0, &Object013cfb60::FUN_013cfb60},
    {&Object013cfb60::FUN_013cfb70, &Object013cfb60::FUN_013cfc30},
    {&Object013cfb60::FUN_013cfc40, &Object013cfb60::FUN_013cfd00},
    {&Object013cfb60::FUN_013cfd10, &Object013cfb60::FUN_013cfdd0},
};

/* derived name: a value kept between two bounds; a function of its own, so
 * that its caller gets it as one select on the merged value (cookbook 11800) */
template <class T> static inline T clamp(T value, T low, T high) /* derived name */
{
    return value < low ? low : (value < high ? value : high);
}

/* the counter is unsigned and the array's index an int: the index is
 * sign-extended at each use (`movsxd`), not widened */
void Object016bf2e8::slot2()
{
    Object016d3908::slot2();
    for (unsigned i = 0; i < model->listeners.size(); ++i)
        model->listeners.at(i).listener->slot2(this);
    unknown70 = 0;
}

/* derived names: slot 4, FUN_00f501f0: the model's flags start empty; the
 * listener in use follows the model's object's index (the old one told
 * through its slot 4, the new one through its slot 2); every listener's
 * level moves by the layer's step over the listener's length, up for the
 * one in use (slot 9) and down for the others (slot 10), at once for a
 * zero length, and stays in 0 to 1; every listener then gives the
 * references to update (slot 7, with its level), gathered in the model's
 * flags; each flagged reference of the model goes to the object and each
 * other one is emptied. The emptying is clearReference, a call in this
 * unit: the loop of four is then small enough to be unrolled here, and the
 * link puts the body at each of the four sites (tlg_game_node.h). Equal to
 * the base (332 instructions, 1349 bytes) in a probe module of this unit
 * with clearReference and derivesFrom defined (round 914C); single-unit the
 * four calls stay. */
void Object016bf2e8::slot4()
{
    model->flags2a8 = 0;
    int wanted = model->unknown258->unknown1600;
    if (wanted != unknown70) {
        model->listeners.at(unknown70).listener->slot4(this);
        model->listeners.at(wanted).listener->slot2(this);
        unknown70 = wanted;
    }
    const float step = model->owner28->rateOf(model->name30)->values.period;
    for (unsigned i = 0; i < model->listeners.size(); ++i) {
        FadeListenerEntry013d4610 &entry = model->listeners.at(i);
        if (wanted == static_cast<int>(i)) {
            if (entry.listener->slot9() == 0.0f)
                entry.unknown10 = 1.0f;
            else
                entry.unknown10 += step / entry.listener->slot9();
        } else {
            if (entry.listener->slot10() == 0.0f)
                entry.unknown10 = 0.0f;
            else
                entry.unknown10 -= step / entry.listener->slot10();
        }
        entry.unknown10 = clamp(entry.unknown10, 0.0f, 1.0f);
    }
    for (unsigned i = 0; i < model->listeners.size(); ++i) {
        const FadeListenerEntry013d4610 &entry = model->listeners.at(i);
        model->flags2a8 |= entry.listener->slot7(this, entry.unknown10);
    }
    for (int i = 0; i < 4; ++i) {
        if (model->flags2a8 & (1 << i))
            FUN_00f53a70(model, REFERENCES[i].set, REFERENCES[i].get, model->unknown268[i]);
        else
            clearReference(model->unknown268[i]);
    }
}

/* the counter is unsigned and the array's index an int: the index is
 * sign-extended at each use (`movsxd`), not widened */
void Object016bf330::slot2()
{
    Object016d3908::slot2();
    for (unsigned i = 0; i < model->listeners.size(); ++i)
        model->listeners.at(i).listener->slot5(this);
    unknown70 = 0;
}

/* derived names: slot 4, FUN_00f507f0: the listener in use follows the
 * model's object's index (the old one told through its slot 5, the new one
 * through its slot 3); every listener gives the references to update (slot
 * 8, with its entry's float), kept in the model's flags unless the listener
 * holds the fade (slot 11); the state turns to fading in or fading out by
 * that; then each flagged reference of the model goes to the object. */
// NONMATCHING: 464 bytes against 468 in a module with derivesFrom defined: everything is the base's
// but the zeros of the listeners' loop. The base has `xor r12d, r12d` (held) before the count's
// test, `xor r13d, r13d` (i) in the preheader and `xor ecx, ecx` in a block of its own on the empty
// loop's edge (0xf508db); the build `xor ecx, ecx` before the test and both loop zeros in the
// preheader. Read in the machine code after instruction selection (round 914C): the build has one
// zero in the guard block for the exit phi and one in the preheader for both loop phis; the base's
// form is what MachineCSE gives when it replaces the preheader's zero by the guard's (the guard's
// then lives into the preheader, so PHI elimination splits the exit edge and the copies
// rematerialise), which its heuristic 3 refuses here because the guard's zero is used by a PHI
// (MachineCSE.cpp isProfitableToCSE). Lead: a use of the guard's zero that is not a PHI.
void Object016bf330::slot4()
{
    int wanted = model->unknown258->unknown1600;
    if (wanted != unknown70) {
        model->listeners.at(unknown70).listener->slot5(this);
        model->listeners.at(wanted).listener->slot3(this);
        unknown70 = wanted;
    }
    int held = 0;
    for (unsigned i = 0; i < model->listeners.size(); ++i) {
        const FadeListenerEntry013d4610 &entry = model->listeners.at(i);
        int references = entry.listener->slot8(this, entry.unknown10);
        if (model->listeners.at(i).listener->slot11())
            held = 1;
        else
            model->flags2a8 |= references;
    }
    if (held | model->flags2a8) {
        if (state == 3 || state == 0)
            state = 1;
    } else if (state == 1 || state == 2) {
        state = 3;
    }
    for (int i = 0; i < 4; ++i)
        if (model->flags2a8 & (1 << i))
            FUN_00f53a70(model, REFERENCES[i].set, REFERENCES[i].get, model->unknown268[i]);
}
