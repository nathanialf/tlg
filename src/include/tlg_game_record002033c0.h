/* src/include/tlg_game_record002033c0.h: one field record of a type
 * registration, the element of the array the registration hands the
 * registry (FUN_00cbb0e0), appended by FUN_002033c0 (game region;
 * docs/TARGETS.md). Every name here is derived; that the list of the
 * records is a class of its own is INFERRED (its comment below). */
#ifndef TLG_GAME_RECORD002033C0_H
#define TLG_GAME_RECORD002033C0_H

#include <new>

#include "tlg_types.h"
#include "tlg_game_block.h"
#include "tlg_game_creation.h"
#include "tlg_game_name.h"
#include "tlg_game_propertyrecord00e78f90.h"

/* derived names: the element of an array appended to by FUN_001bd010 (0x1bd709 and more), with the pointer 0x57c9b20 at 0x1bd6ce:
 * five ints copied together (the last first, then one 16-byte move), two Names, then a pointer.
 * In a registration the first int is the field's kind (0x0c for a value
 * named by a table of named values, FUN_00a06650), the fifth its offset in
 * the registered class, the first Name the field's name, the pointer the
 * kind's table. INFERRED from the registry's entry of a type (FUN_00cbb0e0):
 * a property of the type itself, since the registry copies it into the
 * type's table whole, its last int first and then one 16-byte move, as an
 * object of the same class is copied (0xcbb543 to 0xcbb61a) */
struct Record002033c0 : Property00e78f90 { /* derived name */

    /* a field whose value is one of a table's named values: the four
     * descriptor words one 16-byte store ({0xc, 0x1000000, 0, -1} from
     * 0x153c0b0 at 0xa06804, FUN_00a06650, six times; {0, 0, 0, -1} from
     * 0x1547970 at 0xdfef86, FUN_00dfe9a0), the offset, the name, the second
     * name emptied, then the table; the third word as set()'s ({1, 0, 4, -1}
 * from 0x1545110 at 0xcebf60's "selfFilter", {1, 0, 2, -1} from 0x1545140 for
 * its "volumeFlags") */
    void setNamed(int kind, int flags, const void *named, const Name &field, int offset,
                  int word8 = 0); /* derived name */

    /* a field of the kind and flags given, with no table: the four
     * descriptor words one 16-byte store ({0xc, 0x10010, 0, -1} from
     * 0x1541de0 at 0xb8578e; {0xa, 0, 0, -1} at 0xb88112; {0xc, 0, 1, -1}
     * from 0x1544cc0 at 0xccf7ee and {7, 0, 1, -1} from 0x1544cb0 at
     * 0xccf052 and 0xccf1c7, the third word 1), the offset, the name, the name of the
     * field's type (the registered class's for kind 0xc, the empty name at
     * 0x57c9dc8 for kind 0xa), then no table (FUN_00b85570, FUN_00b87f10) */
    void set(int kind, int flags, const Name &field, const Name &type, int offset,
             int word8 = 0); /* derived name */
};

/* the fields of one registration: the records' block, their count and
 * capacity, the index of the owner that gives the first block, and the lock
 * the registration holds while it appends. INFERRED that the list is a class
 * of its own and not the shared array (tlg_game_array.h): the base's unit
 * stage took this destructor at a price of 280 at all 1,039 places the 265
 * registrations hold it, above the plain limit of 225 and under a declared
 * inline function's 325, while the shared array's destructor over counted
 * references, 290, is called (0x134f620, 671 calls). The block's release
 * stands in line in it: as a call it swaps the two heaps' registers at
 * 0x8241a2 and 0x345012. The bytes show the limit that was met, not the
 * class's name */
class RecordList002033c0 /* derived name */
{
  public:
    RecordList002033c0();
    ~RecordList002033c0();

    /* appends a copy of the record, growing the block first when it is full
     * (FUN_002033c0; a call at all 9,428 places) */
    void push(const Record002033c0 &record); /* derived name */

    unsigned size() const /* derived name */
    {
        return count;
    }

    const Record002033c0 &operator[](int i) const
    {
        return data[i];
    }

  private:
    void grow(unsigned size); /* derived name */

    Record002033c0 *data; /* +0x0 */
    unsigned count;       /* +0x8 */
    unsigned capacity;    /* +0xc */
    unsigned allocator;   /* +0x10 */

  public:
    Lock059458a4 lock; /* +0x14 */
};

inline RecordList002033c0::RecordList002033c0()
    : data(0), count(0), capacity(0), allocator(currentHeapIndex())
{
}

inline RecordList002033c0::~RecordList002033c0()
{
    for (unsigned i = 0; i < count; ++i)
        data[i].~Record002033c0();
    releaseBlock(data);
}

#endif
