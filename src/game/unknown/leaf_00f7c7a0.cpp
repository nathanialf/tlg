/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_object011f7800.h"
#include "tlg_game_object01388080.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_string01331840.h"

/* derived names: the object FUN_00f846e0 hands over (the pointer at +0x8
 * of its own): four 0xe0-byte entries from +0x578, a counted reference to
 * the entry's target first in each. The rest is not traced. */
struct Edge00f7c7a0 {                       /* derived name */
    AtomicRef0045c470<Node011f7800> target; /* +0x0 */
    u8 unknown8[0xd8];
};

struct Owner00f7c7a0 { /* derived name */
    u8 unknown0[0x578];
    Edge00f7c7a0 edges[4]; /* +0x578 */
};

/* derived name: the record of Object016cd3f8's type (leaf_00991bf0.cpp) */
extern Type00503fb0 *D_58222f8;

/* derived name: the names of the four kinds of target (leaf_00f8c790.cpp) */
extern const char *D_16c2ae0[4];

/* derived names: the target of an entry, made the first time it is asked
 * for: an object of the type at 0x58222f8 named "HangEdgeTarget" and the
 * kind's name, its +0xa0 the world and four of its fields set, put in the
 * entry's reference; a reference to it handed back. FUN_00f3bc70's form
 * (func_00f509e0.cpp). */
// NONMATCHING: in a mini with leaf_00cbc5a0.cpp, 9/175 (701 bytes to 704): the reference handed
// back is read again at the end in the base on both ways (`jne` to `mov rax, [r13]`); here
// JumpThreading's partially redundant load (`.pr`) reuses the tested pointer on the way that
// skips the making, threads past the null test, and the slot's address is never formed in a
// register (owner and offset kept, the out-pointer spilled). FUN_00f3bc70 escapes it through its
// store at +0x74 between; what keeps the entry's load from counting as available here is open.
void FUN_00f7c7a0(Ref00503fb0<Node011f7800> *target, Owner00f7c7a0 *owner,
                  int kind) /* derived name */
{
    String01331840 text;
    AtomicRef0045c470<Node011f7800> &slot = owner->edges[kind].target;
    if (!slot.get()) {
        Object05945a38 *objects = D_5945a38;
        FUN_01331840(&text, "HangEdgeTarget%s", (unsigned)kind < 4 ? D_16c2ae0[kind] : 0);
        Ref00503fb0<Node011f7800> made(
            static_cast<Node011f7800 *>(objects->object(Name(text), D_58222f8)));
        made.get()->unknowna0 = D_5938c40->world;
        made.get()->unknown30 = 1;
        made.get()->unknown2c = 1;
        made.get()->unknown38 = 1.0f;
        made.get()->unknown44 = 0;
        slot.set(made.get());
    }
    new (target) Ref00503fb0<Node011f7800>(slot.get());
}
