/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_creation.h"
#include "tlg_game_name.h"
#include "tlg_game_object016ae140.h"
#include "tlg_game_object016ae1c0.h"
#include "tlg_game_object016bda38.h"
#include "tlg_game_rotation.h"
#include "tlg_game_vector.h"

/* derived names: FUN_00805360 is this file's static initializer. It builds
 * the vector constants of tlg_game_vector.h into the file's own copies
 * (config/header_statics.base.txt). Then, in declaration order, 6 names from
 * strings, each registered with Name's destructor (0x1331800), and a list,
 * destroyed by the array destructor the compiler writes for it (0x805940).
 * What reads them is not traced. */

extern const char D_1596ea2[7];
extern const char D_1596ea9[7];
extern const char D_1596eb0[7];
extern const char D_1596eb7[9];
extern const char D_159a153[6];
extern const char D_15a16ac[5];
extern const char D_15c97a7[16];
extern const char D_15c97b7[16];
extern const char D_15cb5dd[9];
extern const char D_15cb5e6[13];

Name D_581a390(D_15cb5dd, false);
Name D_581a394(D_15cb5e6, false);

Name D_581a250[] = {Name(D_1596ea2), Name(D_15c97b7), Name(D_1596ea9), Name(D_15c97a7)};

Name D_581a260(D_15a16ac);
Name D_5819a00(D_159a153);
Name D_5819a04(D_1596eb0);
Name D_5819a08(D_1596eb7);

/* the template's addUnique over names, compiled once in leaf_004cd930.cpp;
 * the append and the emptying over references, compiled once in
 * leaf_0138e360.cpp and leaf_0138c8d0.cpp */
extern template void Array05943280<Name>::addUnique(const Name &);
extern template unsigned
Array05943280<Ref00503fb0<Object016b9108>>::add(const Ref00503fb0<Object016b9108> &);
extern template void Array05943280<Ref00503fb0<Object016b9108>>::clear(unsigned);

/* derived name: the object an entry names found, or made, in the record
 * (not traced; leaf_00c24ac0.cpp) */
int FUN_00d44120(Member05938c40_38 *record, Object016b9108 **found, const Name &entry, int mode);

/* derived names: every name the sequence's slots and steps use (each once),
 * the object each names found or made through the record at +0x38 of the
 * object the pointer at 0x5938c40 holds and kept in the sequence's
 * references at +0x248 */
static void loadNamed(Object016ae1c0 *sequence) /* derived name */
{
    Array05943280<Name> names;
    for (Ref00503fb0<Object016b9108> &held : sequence->slots298) {
        Slot016ae1c0 *slot = Slot016ae1c0::of(held.get());
        names.addUnique(slot->name2c);
        names.addUnique(slot->name30);
    }
    for (unsigned i = 0; i < sequence->steps2b0.size(); ++i) {
        Step00802be0 *step = sequence->steps2b0.at(i).get();
        for (unsigned j = 0; j < step->branches50.size(); ++j)
            names.addUnique(step->branches50.at(j).get()->name28);
        for (unsigned j = 0; j < step->cues68.size(); ++j)
            names.addUnique(step->cues68.at(j).get()->name2c);
        for (unsigned j = 0; j < step->marks80.size(); ++j)
            names.addUnique(step->marks80.at(j).get()->name24);
        for (unsigned j = 0; j < step->marks98.size(); ++j)
            names.addUnique(step->marks98.at(j).get()->name24);
    }
    for (unsigned i = 0; i < names.size(); ++i) {
        const Name &name = names.at(i);
        if (name.index != 0) {
            Object016b9108 *found = 0;
            FUN_00d44120(D_5938c40->unknown38, &found, name, 0);
            if (found)
                sequence->references248.add(Ref00503fb0<Object016b9108>(found));
        }
    }
}

/* derived names: the links of a slot or a cue emptied when they hold any,
 * the sequence marked at +0x40c */
static void emptyLinks(Object016ae1c0 *sequence, Links00804df0 *links) /* derived name */
{
    if (links && links->references28.size() != 0) {
        links->references28.clear(0);
        sequence->unknown40c = 1;
    }
}

struct Object00804df0; /* derived name */

/* derived names: slot 1 of the vtable at 0x16ae178 (its pointer at
 * 0x16ae190; the object at 0x17ac630 holds it, no constructor stores it;
 * slot 2 is FUN_00805320), the object unused: the sequence it is handed is
 * put at this unit's VECTOR_W in position and rotation, marked at +0x414,
 * the objects its names name loaded, then every slot's and every cue's
 * links emptied. */
// NONMATCHING: 12/656 single-unit (2686 bytes against 1328, round 1436C, 2 compiles): addUnique over
// names is inlined six times (cost 210 under 225: its `this` the local array, an alloca, earns the SROA
// bonus); the base calls 0x4cd930 at each. Lead: the names gathered by a helper that takes the array by
// reference (as FUN_008028b0's member array, not inlined there), that helper inlined after. Round 1440C,
// compiled: that helper gives the same 2686 bytes (the inliner takes the call sites the helper's inlining
// exposes and inlines addUnique there with the alloca again); next, why 0x4cd930 is a call in the base
void FUN_00804df0(Object00804df0 *, Object016ae1c0 *sequence) /* derived name */
{
    sequence->setPosition(Float4A(VECTOR_W));
    sequence->setRotation(Float4A(VECTOR_W));
    sequence->loaded = 1;
    loadNamed(sequence);
    for (unsigned i = 0; i < sequence->slots298.size(); ++i)
        emptyLinks(sequence, Slot016ae1c0::of(sequence->slots298.at(i).get())->links70);
    for (unsigned i = 0; i < sequence->steps2b0.size(); ++i) {
        Step00802be0 *step = sequence->steps2b0.at(i).get();
        for (unsigned j = 0; j < step->cues68.size(); ++j)
            emptyLinks(sequence, step->cues68.at(j).get()->links58);
    }
}

/* FUN_007f8f10: the constructor: the scene node's (0xc55320), the members in
 * order (each array reads the thread's heap for its owner's index), the
 * name at +0x268 a copy of this unit's D_5819a00, the vector at +0x2f0 this
 * unit's VECTOR_W lane by lane, then the class's own slot 8 in line (no
 * load of the vptr at 0x7f9331) */
Object016ae1c0::Object016ae1c0(const Name &name)
    : LinkedEntity0138c3b0(name), table260(0), name268(D_5819a00), unknown274(5), unknown278(0),
      funcs(0), unknown2d0(0.0f, 0.0f, 0.0f, 0.0f), unknown2e0(0.0f, 0.0f, 0.0f, 0.0f),
      unknown2f0(Float4Data(reinterpret_cast<const Float4Data &>(VECTOR_W))), unknown31c(7),
      step320(0), unknown328(0), time3c0(0.0f), flags3c4(0), flags3c8(0), unknown3d0(0),
      unknown408(1), unknown40c(0), unknown410(0), loaded(0), unknown41c(0), unknown420(0),
      unknown430(-1.0f), unknown434(0), unknown438(0)
{
    Object016ae1c0::slot8();
}

/* derived name: the creator of Object016ae140 (the creator shape: the first
 * argument is not used), in this file for the VECTOR_W it copies (this
 * unit's, at 0x5819a30): its bytes allocated, the creation lock taken, the
 * type's record left, and the object constructed in place: the root's
 * constructor (0xcb6310) and the slots' constructor out of line, the rest
 * inlined */
Object016b9108 *FUN_007f46d0(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object016ae140));
    D_59458a4.lock();
    D_59458a8 = D_58199f0;
    return new (memory) Object016ae140(name);
}
