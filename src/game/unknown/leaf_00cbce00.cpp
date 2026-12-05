/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object05945a38.h"
#include "tlg_libc.h"

int FUN_00cbd710(const void *a, const void *b); /* derived name */

/* derived names: the names of the objects the table holds, sorted by their
 * strings (FUN_00cbd710): the array emptied, then under the table's lock
 * every name whose flag is set (+0x1028) and that has an object, only the
 * objects with the flag 0x40 at +0x16 when bit 0 of `options` is set (`test r13b, 1`), only the names that
 * hold `pattern` when it is given (strstr), appended in the order of their
 * indices (FUN_001b17f0, FUN_004794a0, FUN_0047a950 and FUN_00e76be0 pass
 * an array of their own) */
void FUN_00cbce00(Object05945a38 *table, Array05943280<Name> *names, const char *pattern,
                  unsigned options)
{
    names->clear(0);
    table->lock201028.lock();
    for (unsigned i = 0; i < 0x200000; ++i) {
        if (!table->named1028[i])
            continue;
        Object016b9108 *object = static_cast<Object016b9108 *>(D_17ac870[i].record18);
        if (!object)
            continue;
        if ((options & 1) && !(object->flags16 & 0x40))
            continue;
        if (pattern && !strstr(object->name.string(), pattern))
            continue;
        names->add(object->name);
    }
    table->lock201028.unlock();
    if (names->size() > 1)
        qsort(names->begin(), names->size(), sizeof(Name), FUN_00cbd710);
}
