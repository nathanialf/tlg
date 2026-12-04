/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_owner002d9ae0.h"

/* FUN_002c5420: a group's values added one by one (FUN_002d9ae0; the count
 * read once, the group read again through its reference at each one), each
 * array of the group emptied after, then the group added unless the owner
 * holds it; nothing for none. Its callers FUN_002c4710 and FUN_002cf000 are
 * not traced. */
void Owner002d9ae0::addGroup(const Ref00503fb0<Group002c5420> &group)
{
    if (!group.get())
        return;
    const unsigned count28 = group.get()->values28.size();
    for (unsigned i = 0; i < count28; ++i)
        add(group.get()->values28.at(i));
    group.get()->values28.removeAll();
    const unsigned count40 = group.get()->values40.size();
    for (unsigned i = 0; i < count40; ++i)
        add(group.get()->values40.at(i));
    group.get()->values40.removeAll();
    if (!groups.contains(group))
        groups.push(group);
}
