/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016c7d08.h"

/* FUN_00afded0: the members from an array new (Member013455b0 has a
 * destructor, so the block carries its count: the size's multiply checked
 * for overflow, then the 16-byte cookie added, 0xafdf04), each constructed
 * and then reset again; the records from a plain array new (12 bytes, no
 * cookie), each record's int at +0x4 set to the value and the other two
 * cleared */
void Object016c7d08::initEntries(int count, int value)
{
    if (count > 0) {
        entries48 = new Member013455b0[count];
        unknown50 = new Settings006910d0[count];
        for (int i = 0; i < count; i++) {
            entries48[i].reset();
            unknown50[i].unknown4 = value;
            unknown50[i].unknown0 = 0;
            unknown50[i].unknown8 = 0;
        }
    }
    unknown58 = count;
}
