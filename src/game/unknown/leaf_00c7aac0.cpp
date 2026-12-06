/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object0134f620.h"

/* derived names: an array of counted references filled again from its
 * start: the references at +0x0, the place of the next one at +0x18. */
struct Slots00c7aac0 {                                     /* derived name */
    Array05943280<Ref00503fb0<Object016b9108>> references; /* +0x0 */
    int next;                                              /* derived name: +0x18 */
};

/* derived name: the next place takes the reference: an element the array
 * already holds is assigned (the exchange), past its end the reference is
 * appended (FUN_0138e360) and the place is the new element's. Called from
 * FUN_00c74c00 and FUN_00c74fd0. */
void FUN_00c7aac0(Slots00c7aac0 *self, const Ref00503fb0<Object016b9108> &reference)
{
    if (unsigned(self->next) < self->references.size())
        self->references.at(self->next) = reference;
    else
        self->next = self->references.add(reference);
    ++self->next;
}
