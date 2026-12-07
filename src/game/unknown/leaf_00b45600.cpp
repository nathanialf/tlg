/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_node.h"

/* derived names: an entry of the list below: a counted object ordered by
 * the value at +0x34 */
struct Entry00b45600 : public Object016b9108 { /* derived name */
    u8 unknown24[0x10];
    unsigned order; /* +0x34 */
};

/* derived names: what FUN_00a092d0 hands its entries to: the entries at
 * +0x10 by their order */
struct List00b45600 {               /* derived name */
    void add(Entry00b45600 *entry); /* derived name */

    u8 unknown0[0x10];
    Array05943280<Ref00503fb0<Entry00b45600>> entries; /* +0x10 */
};

/* derived names: the entry put after every entry of an order not above its
 * own (none for a null entry) */
// NONMATCHING: 2 compiles. The search loop is the base's (an unsigned index through at(int), `movsxd`
// each pass) but for the order of its two loads (the entry's order first in the base). Left: the
// base's append arm grows through the owner its block's header names (growOwned, `cmp byte [rsi-0x10],
// 0xa`), the insert arm through grow(); insert() has no `index < 0` test in the base; and the copy's
// raise is in line (module: raiseReference is inlined at the link).
void List00b45600::add(Entry00b45600 *entry)
{
    if (!entry)
        return;
    unsigned index = 0;
    while (index < entries.size() && entries.at(index).get()->order <= entry->order)
        ++index;
    entries.insert(index, Ref00503fb0<Entry00b45600>(entry));
}
