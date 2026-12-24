/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_log.h"
#include "tlg_game_name.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_type.h"

extern const char D_15b44d1[]; /* "class: \"%s\" : \"%s\", size=%d, num=%d\n" */
extern const char D_15c054e[]; /* "Object" */

/* a walk over the registry's types by name, chain by chain: the entry it
 * stands on (null after the last chain) and the chain after it. derived names */
struct TypeWalk05945a38 {
    TypeWalk05945a38(Object05945a38 *registry) : registry(registry), chain(0), entry(0)
    {
        skipEmpty();
    }

    /* the entry it stands on, null at the end; the walk moves to the next */
    TypeEntry05945a38 *next()
    {
        TypeEntry05945a38 *current = entry;
        if (current) {
            entry = current->next;
            if (!entry)
                skipEmpty();
        }
        return current;
    }

    /* to the first entry of the chains from `chain` on */
    void skipEmpty()
    {
        while (chain < 0x200) {
            entry = registry->types.buckets[chain++];
            if (entry)
                break;
        }
    }

    Object05945a38 *registry;
    unsigned chain;
    TypeEntry05945a38 *entry;
};

/* Lists every type the registry at 0x5945a38 knows: its name, its parent's
 * ("Object" for a type with none), its size and the count of its objects.
 * Called by the out-of-memory stop (FUN_001b00c0, user_malloc.cpp), which
 * drops its result: it returns 0 (0x1b0656). */
// NONMATCHING: the first scan's exit test is threaded away (GVN puts the latch's null into the bound exit's phi, JumpThreading folds it); the base keeps `test rax, rax` after the first scan, its pointer IV and the registry spilled
// (1803E: the second scan is this form in the base, its bound exit an explicit zero at 0x1b0608; `while (chain < 0x200 && !entry)` keeps the first scan's merge test but rotates the loop, the bound at the latch; no initializer for entry changes nothing)
int FUN_001b0570() /* derived name */
{
    TypeWalk05945a38 walk(D_5945a38);
    while (TypeEntry05945a38 *entry = walk.next()) {
        Type00503fb0 *type = entry->value;
        FUN_00c831d0(0, D_15b44d1, type->name.string(),
                     type->parent ? type->parent->name.string() : D_15c054e, type->size,
                     type->objects.count);
    }
    return 0;
}
