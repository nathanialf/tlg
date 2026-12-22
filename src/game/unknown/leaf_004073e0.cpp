/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_game_name.h"
#include "tlg_game_nametable.h"
#include "tlg_game_node.h"

extern Type00503fb0 *D_582a300; /* derived name: the interest's type (func_00ab26d0.cpp) */

/* derived names: an object of D_582a300's type, an interest; bit 2 of its
 * byte at +0xad marks it (`or byte [r14+0xad], 4`); the other fields are
 * not traced */
class Interest004073e0 : public Object016b9108 /* derived name */
{
  public:
    u8 unknown24[0x89];
    u8 flagsad; /* +0xad */
};

/* derived names: an entry of a table of 256 buckets whose value is a name
 * (as Link00aabe40, tlg_game_links00aabe40.h): the hash, the key's name, the
 * value, the next entry */
struct Entry004073e0 {   /* derived name */
    u32 hash;            /* +0x0 */
    Name name;           /* +0x4 */
    Name value;          /* +0x8 */
    Entry004073e0 *next; /* +0x10 */
};

/* derived names: the object at +0x138 of the second argument, whose table
 * at +0x120 names the interests */
struct Interests004073e0 { /* derived name */
    u8 unknown0[0x120];
    NameTable<Entry004073e0, 256> table; /* +0x120 */
};

struct Context004073e0 { /* derived name */
    u8 unknown0[0x138];
    Interests004073e0 *interests; /* +0x138 */
};

/* derived name: what the object at +0xb8 names: the name at +0xc */
struct Named004073e0 { /* derived name */
    u8 unknown0[0xc];
    Name name; /* +0xc */
};

/* derived names: FUN_003fd0a0's object; only the fields reset here are
 * traced */
struct Owner004073e0 { /* derived name */
    u8 unknown0[0xb8];
    Named004073e0 *named; /* +0xb8 */
    u8 unknownc0[0x8];
    AtomicRef0045c470<Object016b9108> heldc8; /* +0xc8 */
    u8 unknownd0[0x30];
    int unknown100; /* +0x100 */
    u8 unknown104[0x4];
    AtomicRef0045c470<Object016b9108> held108; /* +0x108 */
    float unknown110;                          /* +0x110 */
};

/* derived name: the two references emptied by compare-and-swap, +0x100
 * cleared and 50.0 at +0x110; then the interest the context's table names
 * under the object's name, when it is one this thread may use, is marked */
void FUN_004073e0(Owner004073e0 *self, Context004073e0 *context) /* derived name */
{
    self->heldc8.clear();
    self->held108.clear();
    self->unknown100 = 0;
    self->unknown110 = 50.0f;
    Entry004073e0 *entry = context->interests->table.find(self->named->name.index);
    if (entry) {
        Interest004073e0 *interest = findNamed<Interest004073e0>(entry->value, D_582a300);
        if (interest)
            interest->flagsad |= 4;
    }
}
