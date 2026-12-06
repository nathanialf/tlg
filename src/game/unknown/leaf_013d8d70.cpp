/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_object016d3e10.h"
#include "tlg_simd.h"

/* derived name: a point the creator copies at +0x30 (in .bss, 16-byte aligned:
 * `vmovaps xmm1, [D_5acec40]`) */
extern Vec4 D_5acec40;

/* derived names: the class whose vtable is at 0x16d3df0
 * (config/vtables.derived.base.txt), 0x50 bytes (its creator FUN_013d93b0
 * allocates them): an Object016d3e10 member at +0x10, which its destructor
 * empties before the member's own destructor runs (0x13d8e40, called with
 * this + 0x10). The other fields are not traced: the creator clears +0x28
 * and stores a constant point at +0x30. */
class Object016d3df0 /* derived name */
{
  public:
    /* the member made empty and emptied (`lock cmpxchg` of the zero just
     * stored, 0x13d940b), the fields cleared, the point copied */
    Object016d3df0() : unknown20(0), unknown28(0), unknown30(D_5acec40)
    {
        holder10.reset();
    }

    virtual ~Object016d3df0();

    /* the member emptied again, +0x40 cleared and +0x44 set (one 8-byte
     * store after the second exchange loop, 0x13d9540) */
    void restart() /* derived name */
    {
        holder10.reset();
        unknown40 = 0;
        unknown44 = 1;
    }

  private:
    u8 unknown8[0x8];
    Object016d3e10 holder10; /* +0x10 */
    u64 unknown20;           /* +0x20 */
    u64 unknown28;           /* +0x28 */
    Vec4 unknown30;          /* +0x30 */
    int unknown40;           /* +0x40 */
    int unknown44;           /* +0x44 */
    u8 unknown48[0x8];
};

// NONMATCHING: the member's address (this + 0x10) is formed after the exchange loop and kept
// across the release (`add r14, 0x10` before `test rbx, rbx`; the deleting destructor keeps
// it in r12 beside this); the base forms it at the call (`add r14, 0x10` / `lea rdi,
// [r14 + 0x10]` after the release). 25 of 55 equal.
Object016d3df0::~Object016d3df0()
{
    holder10.reset();
}

/* derived name: the owner of an array of Object016d3df0 at +0x8 (its
 * caller FUN_00f7d610 passes r13 twice, 0xf825c9 and 0xf82652) */
struct List013d93b0 { /* derived name */
    u8 unknown0[0x8];
    Array05943280<Object016d3df0 *> entries; /* +0x8 */
};

/* derived name: a new Object016d3df0, restarted and appended to the list */
Object016d3df0 *FUN_013d93b0(List013d93b0 *list) /* derived name */
{
    Object016d3df0 *entry = new Object016d3df0;
    entry->restart();
    list->entries.push(entry);
    return entry;
}
