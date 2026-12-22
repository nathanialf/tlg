/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016cb1a0.h"

/* derived name: the index of the first id equal to `id`, or -1, the ids
 * indexed unsigned (`cmp [rsi+rcx*4], eax; je; inc rcx`) */
static inline int indexOf(const Array05943280<Name> &ids, const Name &id) /* derived name */
{
    const Name *data = ids.begin();
    for (unsigned i = 0; i < ids.size(); ++i)
        if (data[i] == id)
            return i;
    return -1;
}

/* derived name: slot 13 of the vtable at 0x16cb1a0: 1 when the list holds the
 * name at +0x20 or the one at +0x24, else 0 */
int Object016cb1a0::slot13(const Array05943280<Name> *ids) const
{
    if (indexOf(*ids, name20) != -1)
        return 1;
    return indexOf(*ids, name24) != -1;
}
