/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_links00aabe40.h"
#include "tlg_game_name.h"
#include "tlg_game_nametable.h"
#include "tlg_game_node.h"

/* derived name: a reference emptied when it holds the object */
static inline void clearIfHolds(AtomicRef0045c470<Object00aabe40> &reference,
                                const Object00aabe40 *object)
{
    if (reference.get() == object)
        reference.clear();
}

/* derived name: the first element equal to a name taken out of a list (the
 * search's hit goes straight to the removal, no index tested: `je` at
 * 0xaa9336) */
static inline void removeFirst(Array05943280<Name> &names, unsigned index)
{
    for (unsigned i = 0; i < names.size(); ++i) {
        if (names.at(i).index == index) {
            names.removeAt(i);
            return;
        }
    }
}

/* derived name: an interest object ("Ai2InterestObject") taken out of the
 * links: the link from its "sensorEntityName" removed, its name taken out of
 * the list of its "type", every reference of the links to it and its own two
 * emptied, then its place in the objects' array, given as an index */
// NONMATCHING: 611/615 in its mini, 2334 bytes as the base (round 2152E, 6 compiles). Left: one instruction's
// place, the list's spill, the first of its block in the base (0xaa934e) and the last before the `lock xadd` here:
// the post-RA scheduler's edge from a frame store to an LXADD has latency 0 (D111 gives 1 before a cmpxchg only,
// and only to a store of a killed register). A region-wide question: in the base every spill ahead of a release's
// `lock xadd` in one block stands ahead of the constants (0xc6fd02, 0xc788eb, 0xc78ea1, 0xf606f8, 0x47b2c1,
// 0x47b334, 0x1bec72, 0x2d464f), none of them in a rowed function.
void FUN_00aa91f0(Links00aabe40 *self, Object00aabe40 *object, unsigned index)
{
    self->links.remove(object->sensorEntityName.index);

    const unsigned type = object->type.index;
    for (Entry01347f20 *link = self->lists.buckets[type & 0xff]; link; link = link->next) {
        if (link->hash == type && link->name.index == type) {
            removeFirst(*link->value, object->name.index);
            break;
        }
    }

    clearIfHolds(self->unknown28, object);
    clearIfHolds(self->target, object);
    clearIfHolds(self->unknown38, object);
    clearIfHolds(self->unknown40, object);
    clearIfHolds(self->unknown48, object);
    clearIfHolds(self->unknown50, object);
    clearIfHolds(self->unknown58, object);
    clearIfHolds(self->unknown60, object);
    object->node28.clear();
    object->gameObjectExt.clear();
    self->objects.removeAt(index);
}
