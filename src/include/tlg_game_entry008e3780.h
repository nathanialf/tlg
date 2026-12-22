/* src/include/tlg_game_entry008e3780.h: the entries the record at +0x80 of
 * the object at 0x57c9390 keeps (game region; docs/TARGETS.md). Every name
 * here is derived. */
#ifndef TLG_GAME_ENTRY008E3780_H
#define TLG_GAME_ENTRY008E3780_H

#include "tlg_game_array01343a80.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b9108.h"

/* derived names: a 16-byte entry, an int and a counted reference to an
 * object of the root class (copied `mov ecx, [r14]; mov [rax+r15], ecx`,
 * then the reference with its count raised unless released) */
struct Entry008e3780 {
    int value;                          /* +0x0 */
    Ref00503fb0<Object016b9108> object; /* +0x8 */
};

/* derived names: the locked array of entries. Its append is FUN_008e3780
 * (tlg_game_array.h's push), called from 4 sites in 2 functions
 * (FUN_008e1020, FUN_008ee0f0) and never in line there (0x8e1144, 0x8e11b1,
 * 0x8ee241, 0x8ee2ae), where this build would inline it (D106; as
 * tlg_game_array01343a80.h's RefArray0134f620::push). Its body is seen by
 * both callers' units: each knows that the append leaves its entry alone
 * and keeps the entry's object in a register across the call (`cmp dword
 * [rbx], 0xdeadc0de` at 0x8ee24e, the count's address formed before the
 * call at 0x8ee234) */
class Entries008e3780 : public Array01343a80<Entry008e3780> /* derived name */
{
  public:
    void push(const Entry008e3780 &entry);
};

NOINLINE inline void Entries008e3780::push(const Entry008e3780 &entry)
{
    Array01343a80<Entry008e3780>::push(entry);
}

/* derived names: the record at +0x80 of the object at 0x57c9390, as far as
 * the slots 7 that register an object with it read it: the locked arrays of
 * the breakables at +0x168 (Object016aff88's, its lock at +0x17c, 0x8b5dec)
 * and of the entity generators at +0x1b0 (Object016b4e70's, its lock at
 * +0x1c4, 0xb1d9bc), each object in its array once, and of the entries at
 * +0x250 (Object016b0468's, its lock at +0x264, 0x8ee13d) */
struct Manager008e1020 { /* derived name */
    u8 unknown0[0x168];
    Array01343a80<AtomicRef0045c470<Object016b9108>> breakables; /* +0x168 */
    u8 unknown180[0x1b0 - 0x180];
    Array01343a80<AtomicRef0045c470<Object016b9108>> generators; /* +0x1b0 */
    u8 unknown1c8[0x250 - 0x1c8];
    Entries008e3780 entries250; /* +0x250 */

    /* an object entered once in the breakables under the array's lock (0x8b5dea
     * to 0x8b605c in FUN_008b5da0, its one caller, which holds it in line):
     * the array searched first, its block grown through the owner its header
     * names (0x8b5f6b) */
    void registerBreakable(Object016b9108 *object) /* derived name */
    {
        breakables.lock.lock();
        breakables.pushUnique(AtomicRef0045c470<Object016b9108>(object));
        breakables.lock.unlock();
    }

    /* the same for the entity generators (0xb1d9ba to 0xb1dc2c in
     * FUN_00b1d970, its one caller) */
    void registerGenerator(Object016b9108 *object) /* derived name */
    {
        generators.lock.lock();
        generators.pushUnique(AtomicRef0045c470<Object016b9108>(object));
        generators.lock.unlock();
    }

    /* an object appended to the entries with the value 1 under the array's
     * lock (0x8ee135 to 0x8ee2c4 in FUN_008ee0f0, its one caller, which
     * holds it in line): the counterpart of FUN_008e1020, which appends it
     * with 0 */
    void registerEntry(Object016b9108 *object) /* derived name */
    {
        entries250.lock.lock();
        entries250.push(Entry008e3780{1, Ref00503fb0<Object016b9108>(object)});
        entries250.lock.unlock();
    }
};

#endif
