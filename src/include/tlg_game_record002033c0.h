/* src/include/tlg_game_record002033c0.h: one field record of a type
 * registration, the element of the array the registration hands the
 * registry (FUN_00cbb0e0), appended by FUN_002033c0 (game region;
 * docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_RECORD002033C0_H
#define TLG_GAME_RECORD002033C0_H

#include "tlg_game_array.h"
#include "tlg_game_name.h"

/* derived names: the element of an array appended to by FUN_001bd010 (0x1bd709 and more), with the pointer 0x57c9b20 at 0x1bd6ce:
 * five ints copied together (the last first, then one 16-byte move), two Names, then a pointer.
 * In a registration the first int is the field's kind (0x0c for a value
 * named by a table of named values, FUN_00a06650), the fifth its offset in
 * the registered class, the first Name the field's name, the pointer the
 * kind's table; the others are not traced */
struct Record002033c0 { /* derived name */

    /* a field whose value is one of a table's named values: the four
     * descriptor words one 16-byte store (0x153c0b0 at 0xa06804), the
     * offset, the name, the second name emptied, then the table (FUN_00a06650,
     * six times) */
    void setNamed(const void *named, const Name &field, int offset) /* derived name */
    {
        unknown0 = 0xc;
        unknown4 = 0x1000000;
        unknown8 = 0;
        unknownc = -1;
        unknown10 = offset;
        name14 = field;
        name18 = Name();
        unknown20 = named;
    }

    int unknown0;          /* +0x0: the kind */
    int unknown4;          /* +0x4 */
    int unknown8;          /* +0x8 */
    int unknownc;          /* +0xc */
    int unknown10;         /* +0x10: the offset */
    Name name14;           /* +0x14 */
    Name name18;           /* +0x18 */
    const void *unknown20; /* +0x20 */
};

/* the append is compiled once, in its own unit (FUN_002033c0,
 * leaf_002033c0.cpp), and called by the registrations (six calls in
 * FUN_00a06650, none held in line) */
extern template void Array05943280<Record002033c0>::push(const Record002033c0 &);

#endif
