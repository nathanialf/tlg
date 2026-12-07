/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_fade013d2490.h"
#include "tlg_game_object011f7800.h"
#include "tlg_game_object01388080.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_string01331840.h"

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
// register (model and offset kept, the out-pointer spilled). FUN_00f3bc70 escapes it through its
// store at +0x74 between; what keeps the entry's load from counting as available here is open.
void FUN_00f7c7a0(Ref00503fb0<Object016cd3f8> *target, FadeModel013d4610 *model,
                  int kind) /* derived name */
{
    String01331840 text;
    AtomicRef0045c470<Object016cd3f8> &slot = model->edges[kind].target;
    if (!slot.get()) {
        Object05945a38 *objects = D_5945a38;
        FUN_01331840(&text, "HangEdgeTarget%s", (unsigned)kind < 4 ? D_16c2ae0[kind] : 0);
        Ref00503fb0<Object016cd3f8> made(
            static_cast<Object016cd3f8 *>(objects->object(Name(text), D_58222f8)));
        made.get()->unknowna0 = D_5938c40->world;
        made.get()->allowPAOverwrite = 1;
        made.get()->isWristPos = 1;
        made.get()->absoluteRatio = 1.0f;
        made.get()->wristModifyAxis = 0;
        slot.set(made.get());
    }
    new (target) Ref00503fb0<Object016cd3f8>(slot.get());
}
