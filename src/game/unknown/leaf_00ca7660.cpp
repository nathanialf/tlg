/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_game_array.h"
#include "tlg_game_table01352a50.h"
#include "tlg_game_object01388080.h"

/* derived names: a list of counted nodes linked at +0x28 and +0x30 of
 * each node, its head at +0x8, with an array of plain values at +0x18 and
 * a lock at +0x34; FUN_013ac000 and FUN_013ac4f0 empty the two kinds
 * (each node unlinked and released, the array cleared and reallocated
 * under the lock). Only the destructor's part is modelled: the array's
 * block given back. */
struct List013ac000 { /* derived name */

    /* empty: the head cleared with the array's block, the array's heap the
     * calling thread's (0xca7505 to 0xca7554) */
    List013ac000() : unknown0(), unknown30(0), lock34(0) {}

    u8 unknown0[0x18];
    Array002e2940<void *> values18; /* +0x18: an int of its own at +0x2c */
    int unknown30;                  /* +0x30 */
    int lock34;                     /* +0x34 */
};

struct List013ac4f0 { /* derived name */

    /* empty: the head cleared with the array's block, the array's heap the
     * calling thread's (0xca7505 to 0xca7554) */
    List013ac4f0() : unknown0(), unknown30(0), lock34(0) {}

    u8 unknown0[0x18];
    Array002e2940<void *> values18; /* +0x18: an int of its own at +0x2c */
    int unknown30;                  /* +0x30 */
    int lock34;                     /* +0x34 */
};

void FUN_013ac000(List013ac000 *self); /* derived name */
void FUN_013ac4f0(List013ac4f0 *self); /* derived name */

/* derived names: the object at +0xf8 of FUN_00c36a80's owner, deleted
 * there after reset() (held in line at 0xc38e9d): a table of 32 buckets
 * and the two lists after it. The destructor resets it, then the members
 * go in reverse order: the lists' blocks given back, then the table
 * (emptied again when it holds entries, its blocks freed). */
class Object00ca7660 /* derived name */
{
  public:
    Object00ca7660();
    ~Object00ca7660();

    void reset() /* derived name */
    {
        FUN_013ac000(&list120);
        FUN_013ac4f0(&list158);
        table.clear();
    }

  private:
    Table01352a50<32> table; /* +0x0 */
    List013ac000 list120;    /* +0x120 */
    List013ac4f0 list158;    /* +0x158 */
};

/* derived name: the command "modifier" (the object at 0x17ac7c0, its
 * vtable 0x16d7610) added to the game's commands unless one of that name is
 * there (FUN_00c521e0 adds one) */
extern Command05938c40 D_17ac7c0;

void FUN_00c521e0(Commands05938c40 *commands, const char *name,
                  Command05938c40 *command); /* derived name; not traced */

/* derived name: empty, and the command "modifier" registered */
// NONMATCHING: 3/73 single-unit, 22/73 in a mini with leaf_0139e0d0.cpp (currentHeapIndex), 360 bytes
// for 395 (round 1786B, the arrays' locks stores of their own; 21/73, 357 bytes before): the table's bucket count and entry size merged into one 8-byte store (the base: two dwords),
// the first list's tail and the second list's head one memset (the base: three dwords, then the head
// and the block as one 32-byte store, the count and capacity as a qword); the game's pointer read once
// into rbx for both calls as in the base (0xca7610; single-unit now 296 bytes)
// Round 1656E (two minis, the IR read; source unchanged): here the unit's MemCpyOpt joins each list's
// three trailing ints with the next list's head into one memset (52 bytes from +0x14c) and the first
// list's head, block, count and capacity into one of 40; the base has head and block as one 32-byte
// store and the count and capacity as a qword after the thread heap's address is formed, and every
// group of three ints (+0x110, +0x14c, +0x184) as three dword stores. Reading (a hypothesis, one
// source: DAGCombiner's MergeConsecutiveStores starts only from a store whose chain is not used by
// exactly one store): in the base each group of three is followed in the chain by ONE store, so the
// zeroing after it reached selection as a single 32-byte store, not a 40-byte memset (two stores on
// one chain), and something that reads memory stood between the lists' ints and the next head when
// MemCpyOpt ran (a call at the unit's stage: a member constructor that is not inline there).
// Excluded by bytes: `found` declared before the game's pointer (the tail is still dword + qword).
Object00ca7660::Object00ca7660()
{
    Object05938c40 *game = D_5938c40;
    Command05938c40 *found = 0;
    if (!FUN_013a2c70(game->commands, "modifier", &found))
        FUN_00c521e0(game->commands, "modifier", &D_17ac7c0);
}

Object00ca7660::~Object00ca7660()
{
    reset();
}
