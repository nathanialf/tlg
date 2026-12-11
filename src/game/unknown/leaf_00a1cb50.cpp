/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_game_object01388080.h"
#include "tlg_game_string01331840.h"
#include "tlg_game_treasure.h"
#include "tlg_game_trophies057c9390.h"

/* the message for an index past the counts (the counts' number, the index
 * and the trophy formatted into it) */
extern const char D_15a3e94[94];

void FUN_00a1cd10(const char *name, int progress);               /* derived name */
void FUN_00a26130(Object016b1c18 *member);                       /* derived name */
void FUN_00cb5f90(Trophies00cb5f90 *trophies, const char *name); /* derived name */

/* derived names: the trophy's count of the part at `index` raised (the
 * script functions "TROPHY_All_Hints" and the others hand it their part);
 * the parts not counted yet are counted over the whole array (a walk from
 * the first to the last element: the vectorised loop's trip count from the
 * end pointer, 0xa1cba0). The first time the part is counted the number of
 * parts counted goes to FUN_00a1cd10 and the perpetual data is saved
 * (FUN_00a26130, as "SavePerpetual" does); with no part left the trophy is
 * given (FUN_00cb5f90, a tail call). */
void FUN_00a1cb50(Array05943280<int> *counts, int index, const char *trophy)
{
    if ((unsigned)index >= counts->size()) {
        String01331840 text;
        FUN_01331840(&text, D_15a3e94, counts->size(), index, trophy);
        return;
    }
    int before = counts->at(index)++;
    int left = counts->size();
    for (const int *count = counts->begin(), *last = counts->end(); count != last; ++count)
        if (*count != 0)
            --left;
    if (before == 0) {
        FUN_00a1cd10(trophy, counts->size() - left);
        FUN_00a26130(D_57c9390->unknown108);
    }
    if (left == 0)
        FUN_00cb5f90(D_5938c40->trophies, trophy);
}
