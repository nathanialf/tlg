/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_entry013a2360.h"
#include "tlg_game_member00c1c9f0.h"
#include "tlg_game_nametable.h"

/* the table of names func_00c1adc0.cpp defines (the file whose functions
 * FUN_00c1a320 and FUN_00c1a850 are) */
extern NameTable<Entry013a2360, 32> D_5937ec8;

/* the links' arrays are torn down by 0x134f620, compiled in its own unit
 * (leaf_0134f620.cpp) */
extern template Array05943280<Ref00503fb0<Object016b9108>>::~Array05943280();

/* derived name: the links of `owner` taken out of one entry's, from the last:
 * each member of a link handed to FUN_00c1c9f0, then the link destroyed. A
 * function of its own that the link takes in line at its one call: the
 * walk's next entry is copied at the loop's end (0xc1a591), after the
 * body, which the unit's loop rotation gives only when the body ends in a
 * call there */
inline void removeLinks(Array05943280<Link00c1a320 *> *links, const Counted00c14bc0 *owner)
{
    for (int i = links->size(); i > 0; --i) {
        Link00c1a320 *link = links->begin()[i - 1];
        if (link->owner != owner)
            continue;
        for (unsigned j = 0; j < link->members.size(); ++j) {
            Member00c1c9f0 *member = static_cast<Member00c1c9f0 *>(
                static_cast<Counted00c14bc0 *>(link->members.at(j).get()));
            FUN_00c1c9f0(member->registry, member);
        }
        link->members.removeAll();
        links->removeAt(i - 1);
        delete link;
    }
}

/* derived name: every link of `owner` taken out of the table's entries (an
 * owner's last reference released, FUN_013a3900, and FUN_00c36a80): the
 * entry's name held while its links are scanned from the last, each of the
 * owner's members taken out of its registry, the members dropped, the link
 * removed and deleted */
void FUN_00c1a320(const Counted00c14bc0 *owner) /* derived name */
{
    NameTable<Entry013a2360, 32>::Iterator it(D_5937ec8);
    Name name;
    while (Entry013a2360 *entry = it.next()) {
        name = entry->name;
        removeLinks(entry->links, owner);
    }
}
