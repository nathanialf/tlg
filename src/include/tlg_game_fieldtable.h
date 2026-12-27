/* src/include/tlg_game_fieldtable.h: fields of bits in words a component
 * of the type at 0x57ca3d0 holds, and the table at 0x57ca430 that
 * describes them (game region; docs/TARGETS.md). Every name here is
 * derived. */
#ifndef TLG_GAME_FIELDTABLE_H
#define TLG_GAME_FIELDTABLE_H

#include "tlg_game_node.h"
#include "tlg_game_object016a7870.h"
#include "tlg_game_object016c7250.h"

/* the table of the collision attributes (FUN_0021c350 builds it): each
 * record's field at +0x18 */
extern Object016c7250 D_57ca430[]; /* derived name */

/* the component's type (Object016a7870's, registered by leaf_002188b0.cpp) */
extern const Type00503fb0 *D_57ca3d0;

/* the object at +0x20 of a source: its words at +0x30 */
struct Table0057ca430 { /* derived name */
    u8 unknown0[0x30];
    unsigned *words; /* +0x30 */
};

struct Source0057ca430 { /* derived name */
    u8 unknown0[0x20];
    Table0057ca430 *table; /* +0x20 */
};

/* the object the component holds at +0x38: the words are its own at +0x50
 * unless a source at +0x38 is set and the mode at +0x40 is neither 1 nor
 * 2, the source's then (`dec; cmp 2; jae` at 0x7260d2 and 0x75e8f6) */
class Words0057ca430 : public Object016b9108 /* derived name */
{
  public:
    u8 unknown30[0x38 - sizeof(Object016b9108)];
    Source0057ca430 *source; /* +0x38 */
    int mode;                /* +0x40 */
    u8 unknown44[0xc];
    unsigned *own; /* +0x50 */

    unsigned *words() const /* derived name */
    {
        return (source && mode != 1 && mode != 2) ? source->table->words : own;
    }

    /* the word at an index (zero-extended at 0x75e923), the words chosen before the index is
     * widened (0x7260ea, behind the choice's end at 0x7260e7) */
    unsigned word(unsigned index) const /* derived name */
    {
        const unsigned *chosen = words();
        return chosen[index];
    }

    /* the value of one of the table's fields in the word at an index: the field's number is read
     * behind the object and ahead of the word (0x21e6e2 to 0x21e6eb, 0x133ab26 to 0x133ab2e), as
     * an argument is; the shift and the width each from the table (0x21e727, 0x21e72e) */
    unsigned value(unsigned field, unsigned index) const /* derived name */
    {
        const unsigned bits = word(index);
        return (bits >> D_57ca430[field].field.shift) & ((1u << D_57ca430[field].field.width) - 1);
    }
};

/* derived name: the words of a component found by the type at 0x57ca3d0, which is Object016a7870's: the
 * object it holds at +0x38. That the held object is of the class above is inferred from what the three
 * readers read of it (0x21e6e2, 0x7260d2, 0x75e8f6) */
inline const Words0057ca430 *wordsOf(const Object01343880 *component)
{
    return static_cast<const Words0057ca430 *>(
        static_cast<const Object016a7870 *>(component)->held());
}

#endif
