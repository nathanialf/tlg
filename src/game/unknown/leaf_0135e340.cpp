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

/* derived name: slot 10 of the vtable at 0x16cb1a0: 1 when the list holds the
 * name at +0x1c, else 2 when it holds the one at +0x18, else 0 */
int Object016cb1a0::slot10(const Array05943280<Name> *ids) const
{
    if (indexOf(*ids, name1c) != -1)
        return 1;
    return indexOf(*ids, name18) != -1 ? 2 : 0;
}
