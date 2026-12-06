/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b4ce0.h"

extern const char D_15abd27[15];

void FUN_00b13320(Object016b4ce0 *object); /* derived name */

/* derived names: two introsorts of the guide's lists of references, their
 * begin, end and depth budget (the callers pass the count; `test r15, r15;
 * jle` at 0xb188d5 on the 64-bit third argument), recursive (not written) */
void FUN_00b188a0(Ref00503fb0<Object016b9108> *begin, Ref00503fb0<Object016b9108> *end, long depth);
void FUN_00b17bd0(Ref00503fb0<Object016b9108> *begin, Ref00503fb0<Object016b9108> *end, long depth);

/* derived names: the script C function "Guide_Mediate" (FUN_00874ec0
 * registers it through FUN_00c87e30, lea at 0x8750a8, signature string
 * "Guide_Mediate()"): the guide's lists sorted, the checksum of its entries'
 * names (each name's hash rotated left by 0 to 3 in turn) kept at +0x114;
 * when the progress object "_guideProgress" carries the same checksum, the
 * entries take their counts back from it; then the guide's entries hidden
 * and shown again as Guide_Reset does. Returns 0 (no results). */
int FUN_008759e0(lua_State *)
{
    Object016b4ce0 *guide = D_581e3a8;
    for (Array05943280<Ref00503fb0<Object016b9108>> *list = guide->arrays38.begin(),
                                                    *last = guide->arrays38.end();
         list != last; ++list)
        FUN_00b188a0(list->begin(), list->end(), list->size());
    FUN_00b17bd0(guide->entries.begin(), guide->entries.end(), guide->entries.size());

    unsigned checksum = 0;
    unsigned shift = 0;
    for (Ref00503fb0<Object016b9108> *entry = guide->entries.begin(), *last = guide->entries.end();
         entry != last; ++entry) {
        unsigned hash = D_17ac870[Entry016b4ce0::of(entry->get())->name310].hash8;
        if (shift != 0)
            hash = (hash << shift) | ((hash >> (32 - shift)) & 0xf);
        checksum += hash;
        if (++shift > 3)
            shift = 0;
    }
    guide->unknown114 = checksum;

    Progress008757a0 *progress = findNamedOf<Progress008757a0>(Name(D_15abd27), D_5833b80);
    if (progress && guide->unknown114 == progress->checksum24) {
        for (unsigned i = 0; i < guide->entries.size(); ++i) {
            Entry016b4ce0 *entry = Entry016b4ce0::of(guide->entries.at(i).get());
            entry->countC8 = progress->values28.at(i);
        }
    }
    FUN_00b12fd0(guide, false);
    FUN_00b13320(guide);
    return 0;
}
