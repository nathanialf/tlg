/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_log.h"
#include "tlg_game_name.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_type.h"

extern const char D_15b44d1[]; /* "class: \"%s\" : \"%s\", size=%d, num=%d\n" */
extern const char D_15c054e[]; /* "Object" */

/* derived names: a walk over the entries of the registry, chain by chain:
 * next() answers the entry it stands on, null at the end, and moves on first,
 * as the tables' own iterator does (tlg_game_nametable.h): the first search
 * ends in one test of the entry (0x1b05a6), the second in a constant 0
 * (0x1b0608). The entry stands ahead of the chain, as in the other walks of
 * the types, Type00503fb0::Iterator (tlg_game_type.h) and PropertyWalk00cb89b0
 * (leaf_00cb89b0.cpp): its 0 is made first (0x1b0585, 0x1b0587). The chain is
 * set ahead of the entry: the first search tests its bound at its head
 * (0x1b0590) */
class TypeWalk05945a38 /* derived name */
{
  public:
    explicit TypeWalk05945a38(const Object05945a38 *owner)
    {
        registry = owner;
        chain = 0;
        entry = 0;
        while (chain < 512) {
            entry = registry->types.buckets[chain++];
            if (entry)
                break;
        }
    }

    TypeEntry05945a38 *next()
    {
        TypeEntry05945a38 *current = entry;
        if (current) {
            entry = current->next;
            while (!entry && chain < 512)
                entry = registry->types.buckets[chain++];
        }
        return current;
    }

  private:
    const Object05945a38 *registry;
    TypeEntry05945a38 *entry;
    unsigned chain;
};

/* Lists every type the registry at 0x5945a38 knows: its name, its parent's
 * ("Object" for a type with none), its size and the count of its objects.
 * Called by the out-of-memory stop (FUN_001b00c0, user_malloc.cpp), which
 * drops its result: it returns 0 (0x1b0656). */
int FUN_001b0570() /* derived name */
{
    TypeWalk05945a38 walk(D_5945a38);
    while (const TypeEntry05945a38 *entry = walk.next()) {
        const Type00503fb0 *type = entry->value;
        FUN_00c831d0(0, D_15b44d1, type->name.string(),
                     type->parent ? type->parent->name.string() : D_15c054e, type->size,
                     type->objects.count);
    }
    return 0;
}
