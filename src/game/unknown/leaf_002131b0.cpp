/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_name.h"
#include "tlg_libc.h"

/* derived names: the names FUN_0020e690 draws from in turn (its local at
 * rsp+0x158: the 65 names it pushes through FUN_01344a20 shuffled with
 * every one free to come first, then reshuffled each time it reaches the
 * last of them with the first kept from coming first again); the array at
 * +0x0 */
struct Deck002131b0 {           /* derived name */
    Array05943280<Name> *names; /* +0x0 */
};

/* shuffles the deck's names in place, each swapped with one at an index
 * rand() picks: over the whole array when `anyFirst`, else with the first
 * moved to the end and the swaps over all but the first place (the old
 * first held in a name of its own until the end) */
void FUN_002131b0(Deck002131b0 *deck, bool anyFirst) /* derived name */
{
    if (anyFirst) {
        for (unsigned i = 0; i < deck->names->size(); ++i) {
            const int j = rand() % deck->names->size();
            Name swapped = deck->names->at(i);
            deck->names->at(i) = deck->names->at(j);
            deck->names->at(j) = swapped;
        }
        return;
    }
    Name first;
    first = deck->names->at(0);
    deck->names->at(0) = deck->names->at(deck->names->size() - 1);
    deck->names->at(deck->names->size() - 1) = first;
    for (unsigned i = 1; i < deck->names->size(); ++i) {
        const int j = rand() % (deck->names->size() - 1) + 1;
        Name swapped = deck->names->at(i);
        deck->names->at(i) = deck->names->at(j);
        deck->names->at(j) = swapped;
    }
}
