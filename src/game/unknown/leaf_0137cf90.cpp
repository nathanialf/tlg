/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_nametable.h"
#include "tlg_game_node.h"

/* derived names: one record of the array at +0x20 of the class below, 0x40
 * bytes: two arrays of plain values (their blocks at +0x0 and +0x18 given
 * back, the second first). The elements and the rest are not traced. */
struct Record016ccc70 /* derived name */
{
    Array05943280<u32> unknown0;  /* +0x0 */
    Array05943280<u32> unknown18; /* +0x18 */
    u8 unknown30[0x10];
};

/* derived names: one entry of the table at +0x38, 0x20 bytes: a counted
 * reference at +0x10 (released when the table is emptied), the next entry
 * of its bucket at +0x18. The key is not traced. */
struct Entry016ccc70 /* derived name */
{
    u8 unknown0[0x10];
    Ref00503fb0<Object016b9108> value; /* +0x10 */
    Entry016ccc70 *next;               /* +0x18 */
};

/* derived names: the class whose vtable is at 0x16ccc70
 * (config/vtables.derived.base.txt, stored by FUN_0092cec0 and
 * FUN_0137cfc0): three slots, the destructors and hkReferencedObject's
 * 0x69a0. Its fields are traced only where the destructor tears them down,
 * the last first: a table of 0x400 buckets at +0x38
 * (tlg_game_nametable.h: its blocks at +0x2038, its free list at +0x2040,
 * its count at +0x2050), an array of records at +0x20 and a counted
 * reference at +0x18. The rest is not traced. */
class Object016ccc70 /* derived name */
{
  public:
    virtual ~Object016ccc70();
    virtual void slot2() const; /* derived name: 0x69a0; not traced */

  private:
    u8 unknown8[0x10];
    Ref00503fb0<Object016b9108> held18;      /* +0x18 */
    Array05943280<Record016ccc70> records20; /* +0x20 */
    NameTable<Entry016ccc70, 0x400> table38; /* +0x38 */
};

/* derived name: FUN_0137cfc0, the base-object destructor (D2): the body is
 * empty; the members go, the last first. FUN_0137cfa0, slot 1, is the
 * deleting one. The destructor is the class's key function, so this file
 * emits the vtable. */
Object016ccc70::~Object016ccc70() {}

/* derived name: the complete destructor (D1) in slot 0, a jump to the D2:
 * the separate D1 the game compiler emits for an inline destructor (D45),
 * where this file's out-of-line one aliases D1 to D2. Kept as the call of
 * the class's destructor until the class's own unit is found. */
void FUN_0137cf90(Object016ccc70 *self) /* derived name */
{
    self->Object016ccc70::~Object016ccc70();
}
