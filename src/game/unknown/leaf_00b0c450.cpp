/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_ring00b0c450.h"

/* FUN_00b0c450: the three vectors copied first, then the owner's name, then
 * the record at the next index written and the index moved on.
 * NONMATCHING: 94/99, 382 bytes as the base. The entry name's address for its
 * assignment is the GEP of the stores' block, kept in a register and sunk to
 * the top of the increment's block by MachineSink (`lea r13` first); the base
 * forms it in that block after the table's `lea` (CodeGenPrepare's sunk
 * address: a non-local addressing instruction there, which the merged GEP
 * with its x80 index does not give). */
void Ring00b0c450::add(const Vector4 &a, const Vector4 &b, const Vector4 &c, int p, int q, int r,
                       int s, int t, const Owner00b0c450 *owner) /* derived name */
{
    Vector4 lines[3] = {a, b, c};
    Name name;
    if (owner)
        name = owner->name;
    unsigned index = next;
    Entry00b0c450 &entry = entries[index];
    entry.a = lines[0];
    entry.b = lines[1];
    entry.c = lines[2];
    entry.unknown30 = p;
    entry.unknown34 = q;
    entry.unknown38 = r;
    entry.unknown3c = s;
    entry.used40 = 1;
    entry.state = t;
    entry.hitRbName = name;
    next = (index + 1) % 60;
}
