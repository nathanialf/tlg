/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_name.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_table01352a50.h"

typedef NameTable<TableEntry01352a50, 32> Table0072d130; /* derived name */

/* derived names: a walk over the table's objects by name, over the table's
 * own (NameTable::Iterator, which finds the entry after the one it answers
 * first): a copy of the current entry's name, kept until the next one's is
 * set, and where its object is, null at the end. The first entry is taken
 * by the step that takes the others (0x72cfa5 to 0x72d004, and 0x72d042 to
 * 0x72d0c2; FUN_0072c040 walks the same table the same way, 0x72c695 to
 * 0x72c708 and 0x72c86a to 0x72c907) */
class NamedObjects0072cf70 /* derived name */
{
  public:
    explicit NamedObjects0072cf70(const Table0072d130 &table) : object(0), entries(table) {}

    void advance()
    {
        if (TableEntry01352a50 *entry = entries.next()) {
            name = entry->name;
            object = &entry->value;
        } else {
            object = 0;
        }
    }

    const AtomicRef0045c470<Object016b9108> *current() const
    {
        return object;
    }

  private:
    const AtomicRef0045c470<Object016b9108> *object;
    Name name;
    Table0072d130::Iterator entries;
};

struct Owner0072cf70 { /* derived name */
    u8 unknown0[0x1190];
    Table0072d130 table1190; /* +0x1190: FUN_0072c040 removes from it too (FUN_0072d130) */
};

/* derived names: whether an object of the owner's table has the name given
 * (FUN_007204d0, FUN_00742080): the object's own name, not the entry's */
int FUN_0072cf70(const Owner0072cf70 *self, const Name &name) /* derived name */
{
    NamedObjects0072cf70 objects(self->table1190);
    for (objects.advance(); objects.current(); objects.advance())
        if ((*objects.current())->name == name)
            return 1;
    return 0;
}
