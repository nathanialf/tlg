/* src/include/tlg_game_source00d0cf80.h: the records a property of the kind
 * 14 holds, as its enumeration describes them (game region;
 * docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_SOURCE00D0CF80_H
#define TLG_GAME_SOURCE00D0CF80_H

#include "tlg_game_enumeration00e78f90.h"
#include "tlg_game_name.h"

/* derived names: an entry of a source's table, 12 bytes, its name first:
 * the value's type (the switch of FUN_00d0d150, 0 to 13), its element
 * count, the bytes from one element to the next and its offset in the
 * object (0xd0d20a to 0xd0d215, 0xd0d7c3) */
struct Entry00d0cf80 {          /* derived name */
    Name name;                  /* +0x0 */
    u8 type; /* +0x4 */         /* derived name */
    u8 elements; /* +0x5 */     /* derived name */
    u16 stride; /* +0x6 */      /* derived name */
    unsigned offset; /* +0x8 */ /* derived name */
};

/* derived names: an enumeration of the kind 2: a record's entries (`count`
 * of them, the table from slot 9; FUN_00d0cf80, FUN_00d0d150) and the
 * records a value holds: slot 2 their number (0xc7338f), slot 7 one of them
 * (0xc73415), `size` the bytes of one (0xd0d821, 0xc733b1, 0xc6ef73).
 * FUN_00c6ee20 hands the property's own to the map (0xc6f490) */
class Source00d0cf80 : public Enumeration00e78f90 /* derived name */
{
  public:
    virtual int records(const void *value) const; /* slot 2 */
    virtual void slot3();
    /* slot 4: the records of another value taken (0xc75fa6) */
    virtual void assign(void *value, const void *from); /* derived name */
    virtual void slot5();
    /* slot 6: a value given `records` records (0xc7635b) */
    virtual void resize(void *value, int records);                  /* derived name */
    virtual const void *record(const void *value, int index) const; /* slot 7 */
    virtual void slot8();
    virtual const Entry00d0cf80 *entries(); /* slot 9 */
};

#endif
