/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_record00c71690.h"

/* derived name: the next place takes the reference: an element the array
 * already holds is assigned (the exchange), past its end the reference is
 * appended (FUN_0138e360) and the place is the new element's. Called from
 * FUN_00c74c00 and FUN_00c74fd0. */
void FUN_00c7aac0(List00c71690<Ref00503fb0<Object016b9108>> *list,
                  const Ref00503fb0<Object016b9108> &reference)
{
    if (unsigned(list->next) < list->array.size())
        list->array.at(list->next) = reference;
    else
        list->next = list->array.add(reference);
    ++list->next;
}
