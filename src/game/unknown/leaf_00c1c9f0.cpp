/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_member00c1c9f0.h"

/* derived names: the member taken out of every array of the registry that
 * holds it (looked up with a temporary reference), its registry cleared
 * where it is found */
// NONMATCHING: 205 against 140 instructions; the build unswitches the temporary Ref's null test out
// of both loops, the base keeps it inside, and the loop entry differs.
void FUN_00c1c9f0(Registry00c1c9f0 *self, Member00c1c9f0 *member) /* derived name */
{
    for (unsigned i = 0; i < 0x80; ++i)
        for (Entry00c1c9f0 *entry = self->buckets[i]; entry; entry = entry->next) {
            Array05943280<Ref00503fb0<Member00c1c9f0>> *members = entry->members;
            const int index = members->indexOf(Ref00503fb0<Member00c1c9f0>(member));
            if (index >= 0) {
                member->registry = 0;
                members->removeAt(index);
            }
        }
}
