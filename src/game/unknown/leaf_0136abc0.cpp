/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_query01345900.h"

/* derived names: the object FUN_0136abc0 takes the mask from: with bit 9 of
 * the word at +0xad8 set, the masks at +0xafc and +0xb00 together, else
 * the one at +0xaf8 */
struct Owner0136abc0 { /* derived name */

    int mask() const /* derived name */
    {
        return (flags & 0x200) ? (unknownafc | unknownb00) : unknownaf8;
    }

    u8 unknown0[0xad8];
    u32 flags; /* +0xad8 */
    u8 unknownadc[0x1c];
    int unknownaf8; /* +0xaf8 */
    int unknownafc; /* +0xafc */
    int unknownb00; /* +0xb00 */
};

/* FUN_0136abc0: each of `count` members handed to the world's scene (+0xb0 of
 * 0x5938c40, tlg_game_query01345900.h) in one request (the owner's mask, then the member's rotations,
 * record and pointer), under its reader count, and the record the scene
 * leaves in the request copied back into the member. Called by FUN_00742080
 * with 6 and 2 members of its frame. */
void FUN_0136abc0(Member013455b0 *members, unsigned count,
                  const Owner0136abc0 *owner) /* derived name */
{
    Scene05938c40 *scene = D_5938c40->scene;
    Object01345900 request;
    request.unknown4 = 0;
    request.unknown0 = owner->mask();
    for (unsigned i = 0; i < count; ++i) {
        Member013455b0 &member = members[i];
        request.member10.rotation0 = member.rotation0;
        request.member10.rotation10 = member.rotation10;
        request.member10.record20 = member.record20;
        request.member10.unknowna0 = member.unknowna0;
        FUN_01331c10(&scene->readers);
        scene->query(&request);
        __sync_fetch_and_sub(&scene->readers.count, 1);
        member.record20 = request.member10.record20;
    }
}
