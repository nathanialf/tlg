/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016ac7c8.h"
#include "tlg_game_object016ad480.h"

/* derived name: not traced; the tail of Object016ad480's slot 6 */
void FUN_00784d50(Object016ad480 *self, const Start00774760 *start);

/* FUN_00785d40: slot 6 of the vtable at 0x16ad480, in its own unit: the
 * base's body (FUN_00774760) is a call at the unit's own stage and inlined
 * by the link (the six ones from +0x44 stored as 16 + 8 bytes: SLP's chunk
 * of 16 stores starts at +0x44 only when the inlined body's stores are not
 * in the block). The flags at +0x21c are the body's at +0x3928, with more
 * bits unless the argument's object says not to. */
/* the cases stand in the order of their numbers, 8 with a body of its own behind
 * 7 (0x785f27, 0x785f2c), and the plain way of case 7 stands first: the compare
 * of +0x13c is ahead of the read of the flags (0x785f07, 0x785f0e) and the plain
 * way ends in the last store of the body of case 8 (0x785f14, 0x785f39) */
void Object016ad480::slot6(const Start00774760 *start)
{
    Object00774560::slot6(start);
    unknown24.unknown4 = 1;
    unknown24.unknown8 = 1;
    unknown24.unknownc = 1;
    unknown24.requested = 1;
    unknown24.unknown24 = 1;
    unknown24.unknown28 = 1;
    unknown24.unknown2c = 1;
    unknown24.unknown30 = 1;
    unknown24.unknown34 = 1;
    unknown24.unknown3c = 16;
    unknown70->unknownc8 = 0;
    const int value = unknown68->unknownb08 & ~unknown150;
    unknown68->bodyc00.get()->setTargetFilter(value);
    unknown68->bodyc00.get()->setNonContactGroup(unknown68->unknownb0c);
    unknown68->unknownc50.set(0.0f, 0.0f, 0.0f, 1.0f);
    unknownb0.set(0.0f, 0.0f, 0.0f, 1.0f);
    unknown114 = -1.0f;
    unknown120 = unknown11c;
    unknown124 = 1.0f;
    unknown130.set(0.0f, 0.0f, 0.0f, 1.0f);
    unknown140.set(0.0f, 0.0f, 0.0f, 1.0f);
    unknown714 = -1;
    unknown218 = 0;
    unknown23c = 0;
    CustomProxyExt *body = unknown68;
    switch (body->State) {
    case 3:
    case 4:
    case 5:
    case 6:
        unknown204 = 1;
        unknown208 = 1;
        unknown21c = body->unknown3928;
        break;
    case 7:
        unknown204 = -1;
        unknown208 = -1;
        if (start->unknown58->unknown13c)
            unknown21c = body->unknown3928;
        else
            unknown21c = body->unknown3928 | ((body->CustomProxyFlags & 0x200)
                                                  ? (body->groundRayFilterTarget | body->unknownb00)
                                                  : body->rayFilterTarget);
        break;
    case 8:
        unknown204 = 1;
        unknown208 = 1;
        unknown21c = body->unknown3928;
        break;
    }
    FUN_00784d50(this, start);
}
