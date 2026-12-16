/* src/include/tlg_game_object00c19c80.h: the class whose vtable is at
 * 0x16b7fb0 and whose destructor is 0xc19c80, a base of two game classes
 * (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT00C19C80_H
#define TLG_GAME_OBJECT00C19C80_H

#include "tlg_types.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b9108kind.h"

class Cache0138e140; /* derived name */
class Owner05943280;
struct Item0138e140; /* derived name */

class HookMap00c1b410; /* derived name */

/* derived names: what a step of the state machine is run with (slot 5):
 * the heap the cache makes its states with at +0x18 and the cache of the
 * steps' states at +0x30 (FUN_00c19e60, FUN_00a84650); the hooks run
 * around a step from the map at +0x50 its phase at +0x8 selects, none for
 * a negative phase (FUN_00c1b410, FUN_00c1b520); not traced further */
struct Holder00c19e60 { /* derived name */
    /* +0x0: a holder marked 0x464c4358 runs no child (FUN_00c1d170: `cmp
     * dword [r14], 0x464c4358`) */
    u32 mark0;
    u8 unknown4[0x4];
    int phase; /* +0x8: `movsxd rax, [rdi+8]; test rax, rax; js` (0xc1b43e) */
    u8 unknownC[0xc];
    Owner05943280 *heap; /* +0x18 */
    u8 unknown20[0x10];
    Cache0138e140 *cache; /* +0x30 */
    u8 unknown38[0x18];
    /* +0x50: indexed by the phase (`mov rax, [rdi+rax*8+0x50]`); their
     * number is not traced */
    HookMap00c1b410 *hooks[1];
};

/* derived names: the class whose vtable is at 0x16b7fb0
 * (config/vtables.derived.base.txt, stored by FUN_00c19b00 and its two
 * destructors), derived from Object016b9108: its slots 2 to 4 are the
 * base's, slots 5 and 6 its own (declared; their bodies are not written).
 * The classes of leaf_00a84b70.cpp and leaf_00a84d30.cpp derive from it:
 * their destructors tail-call its complete destructor (FUN_00c19c80,
 * leaf_00c19c80.cpp), the key function. Its own fields from +0x24 are traced
 * only where that destructor releases them (the Names at +0x2c, +0x28). */
class Object00c19c80 : public Object016b9108Kind /* derived name */
{
  public:
    /* BhvLuaScript (regs FUN_00e03660 0xe09b82: 0x48 bytes, parent BhvNode,
     * the class Object016b9108Kind models; runningAs, successAs and
     * failureAs registered at +0x38, +0x3c, +0x40): the kind zero, the
     * names and the word at +0x30 zero, then the states 0 to 3. Defined out
     * of line beside its own creator (leaf_00c19b00.cpp, which inlines it):
     * the derived classes' creators inline it only at the link, where its
     * vptr store still stands between the kind and the names when
     * MemCpyOpt runs, so their kind is stored alone (0xa84b0f, 0xa841cf) */
    Object00c19c80(const Name &name);

    virtual ~Object00c19c80();
    /* runs the step: its state found in the holder's cache under its name
     * (FUN_00c19e60, written as a free function; FUN_00a84650 the
     * sequence's) */
    virtual void slot5(Holder00c19e60 *holder); /* derived name */
    virtual void slot6();                       /* derived name; FUN_00c1b350, not traced */

  public:
    /* +0x28: released by the destructor (`mov eax, [rbx+0x28]; shl 5`);
     * a step without it ends at once (state 3, FUN_00c19e60) */
    Name name28;

  private:
    Name name2c;   /* +0x2c: released by the destructor (`mov eax, [rbx+0x2c]; shl 5`) */
    int unknown30; /* +0x30: zero from the constructor; not traced */

  public:
    /* +0x34: the state a step takes after each state (FUN_00c19e60); the
     * derived classes' own fields start at +0x44 (Object016b26f8's Names) */
    int next[4];
};

/* derived names: the hooks around a step's run, given the holder, the step
 * and its state (FUN_00c19e60, FUN_00a84650; Object016b7b58's slot 5 passes
 * no state); the step is read only for its type at +0x18, the root's
 * (leaf_00c1b410.cpp) */
void FUN_00c1b410(Holder00c19e60 *holder, Object016b9108 *step, Item0138e140 *state);
void FUN_00c1b520(Holder00c19e60 *holder, Object016b9108 *step, Item0138e140 *state);

#endif
