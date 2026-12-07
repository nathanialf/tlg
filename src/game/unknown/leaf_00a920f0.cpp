/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_entry00a925e0.h"

/* derived names: the class of the vtable at 0x16b2a88
 * (config/vtables.derived.base.txt; made by FUN_00a91e30): ten entries from
 * +0x10, destroyed last first. Its complete destructor 0xa920f0 and the
 * deleting one 0xa92190 are the compiler's. Slot 2 is FUN_000069a0. */
/* derived name: the part at +0x8, a base without a vtable: its word is
 * cleared before the derived class's vptr is stored (0xa91e56 before
 * 0xa91e5e), as a base's constructor runs first; not traced further */
struct Base016b2a88 { /* derived name */

    Base016b2a88() : unknown8(0) {}

    int unknown8; /* +0x8 */
};

class Object016b2a88 : public Base016b2a88 /* derived name */
{
  public:
    Object016b2a88();
    virtual ~Object016b2a88();

  private:
    Entry00a925e0 entries[10]; /* +0x10 */
};

Object016b2a88::~Object016b2a88() {}

/* the names the entries take (func_00a93480.cpp defines them): the first
 * two entries' own, then a table of eight for the others */
extern Name D_5829694;
extern Name D_5829698;
extern Name D_58296a0[8];

/* derived name: the constructor, FUN_00a91e30: the entries constructed,
 * each cleared, then named */
// NONMATCHING: 678 bytes for 694 single-unit (3 compiles, round 1324C): the loops and the names
// are the base's; left: the entries' first address is kept from the first loop and spilled for the
// first name (`mov qword [rbp-0x38], r15`, `cmp [rbx], eax`) where the base forms it again from the
// object (`cmp [r14+0x10], eax`, one slot: `push rax`), and the clear's memset address formed before
// the name's release (`lea r12` at 0xa91f58)
Object016b2a88::Object016b2a88()
{
    for (int i = 0; i < 10; ++i)
        entries[i].clear();
    entries[0].name0 = D_5829694;
    entries[1].name0 = D_5829698;
    for (int i = 0; i < 8; ++i)
        entries[2 + i].name0 = D_58296a0[i];
}
