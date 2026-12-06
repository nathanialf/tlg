/* src/include/tlg_game_object016ce208.h: the class whose vtable is at
 * 0x16ce208 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016CE208_H
#define TLG_GAME_OBJECT016CE208_H

#include "tlg_game_name.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object05945a38.h"

/* derived names: the types of the records the class keeps, one for
 * FUN_00a174c0's (`mov rsi, [0x58270a0]` before FUN_00cbc5a0 at 0xa1753e)
 * and one for FUN_00a181f0's (`mov rsi, [0x5826ea0]` at 0xa18341) */
extern Type00503fb0 *D_58270a0;
extern Type00503fb0 *D_5826ea0;

/* derived names: a record of Object016ce208's array: a Name at +0x24 (its
 * index compared with the one asked for, `mov edx, [rdi+0x24]; cmp edx,
 * [r13]` at 0xa1750a, and assigned as a Name, the entry's count raised and
 * the old one's dropped) and two sets of Names held under it, the states
 * at +0x28 (FUN_004cd930 given `rdi + 0x28` by FUN_00a174c0; the values
 * GetBreakableState pushes, FUN_001b3fd0) and the statuses at +0x40 (given
 * `rdi + 0x40` by FUN_00a181f0): records of either type are looked up in
 * the one array by name, so each has both sets. Made under the empty name,
 * mode 0, with the making as its own inline functions (the registry read
 * before the type, 0xa17537), as Value00d7ee10's
 * (tlg_game_value00d7ee10.h); not traced otherwise. */
struct Record016ce208 : Object016b9108 { /* derived name */

    static Record016ce208 *makeState()
    {
        return static_cast<Record016ce208 *>(FUN_00cbc5a0(D_5945a38, D_58270a0, Name(), 0));
    }

    static Record016ce208 *makeStatus()
    {
        return static_cast<Record016ce208 *>(FUN_00cbc5a0(D_5945a38, D_5826ea0, Name(), 0));
    }

    Name name;                    /* +0x24 */
    Array05943280<Name> states;   /* +0x28 */
    Array05943280<Name> statuses; /* +0x40 */
};

/* the append of a Name to a record's set, unless it is there: the
 * template's own member, compiled out of line once (leaf_004cd930.cpp,
 * FUN_004cd930) and called by every user */
extern template void Array05943280<Name>::addUnique(const Name &);

/* derived name: the append of a reference to the array of records, a
 * function of its own (leaf_00a18d00.cpp), called by both adders. Its
 * element class is its own (Counted00a18d00, defined in that file): the
 * guide's FUN_00b16e40 is the same append over Ref00503fb0<Object016b9108>,
 * and the base holds the two as separate bodies (0xa18d00, 0xb16e40), so the
 * two element types differ; the adders hand it the array of records by a
 * cast */
struct Counted00a18d00; /* derived name */
void FUN_00a18d00(Array05943280<Ref00503fb0<Counted00a18d00>> *array,
                  const Ref00503fb0<Counted00a18d00> &value); /* derived name */

/* derived names: the class whose vtable is at 0x16ce208
 * (config/vtables.derived.base.txt, stored by FUN_00a17390 FUN_0138ae00 FUN_0138aea0), derived from
 * Object016b9108: its slots 2 to 4 are the base's. Its own fields
 * from +0x24 are traced only where its destructor FUN_0138ae00 tears them down
 * (the array of records at +0x28) and its two adders use them; the rest are
 * not traced.
 * The destructor is implicit: FUN_0138ae00 and the deleting
 * FUN_0138aea0 sit in the stretch of inline functions (from 0x1340000)
 * while the constructor is out of line, so the class has no key function
 * and the unit that constructs it (leaf_00a17230.cpp) emits the vtable
 * with both. */
class Object016ce208 : public Object016b9108 /* derived name */
{
  public:
    Object016ce208(const Name &name); /* FUN_00a17390 */
    /* adds `value` to the record of `name`: to every record under it, else
     * to a new one appended (the constructor passes it two Names, a tail
     * call; SetBreakableState's FUN_00a17f20 the two Names of its strings) */
    void FUN_00a174c0(const Name &name, const Name &value); /* derived name */

    /* the same for the statuses, with records of the second type: inline,
     * its one caller FUN_00a181f0 (SetBreakableStatus's) holds it in line
     * (the walk at 0xa182fa, `add rdi, 0x40`) */
    void addStatus(const Name &name, const Name &value) /* derived name */
    {
        int found = 0;
        for (unsigned i = 0; i < array28.size(); ++i) {
            Record016ce208 *record = static_cast<Record016ce208 *>(array28.at(i).get());
            if (record->name == name) {
                record->statuses.addUnique(value);
                found = 1;
            }
        }
        if (found)
            return;
        Record016ce208 *record = Record016ce208::makeStatus();
        Ref00503fb0<Object016b9108> reference(record);
        record->name = name;
        record->statuses.addUnique(value);
        FUN_00a18d00(reinterpret_cast<Array05943280<Ref00503fb0<Counted00a18d00>> *>(&array28),
                     reinterpret_cast<const Ref00503fb0<Counted00a18d00> &>(reference));
    }

  private:
    u8 unknown24[0x4];

  public:
    /* +0x28: an array of references with its lock (`mov dword [rbx+0x3c],
     * 0` after the owner's index), torn down by the destructor (`lea rdi,
     * [rbx+0x28]; call 0x134f620`); its elements are Record016ce208s */
    Array01343a80<Ref00503fb0<Object016b9108>> array28;
};

#endif
