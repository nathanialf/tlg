/* src/include/tlg_game_contactnearest0020c570.h: the nearest place on a contact's segment (game region;
 * docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_CONTACTNEAREST0020C570_H
#define TLG_GAME_CONTACTNEAREST0020C570_H

#include "tlg_game_curve00517a50.h"
#include "tlg_game_record01344560.h"
#include "tlg_libc.h"

/* derived name: how far two points are from each other (0x20cb35 to 0x20cc25 twice side by side,
 * 0x20cce1 to 0x20cd32, 0x20d0b6 to 0x20d11c), by the class's own difference, which takes its right
 * side by value (tlg_game_curve00517a50.h): the far end's lanes are read x, y, z ahead of the
 * differences (0x20cb77, 0x20cb86, 0x20cb8d). That it is a function is inferred */
static inline float distanceBetween(const Float4A &a, const Float4A &b)
{
    const Float4A way = a - b;
    return sqrtf(way.x * way.x + way.y * way.y + way.z * way.z);
}

/* derived name: the place on a contact's segment that is nearest to a position, and how far it is
 * (0x20caf7 to 0x20cd32: in line in FUN_0020c570 and at no other place of the base, so it has no
 * address of its own). That it is a function, and one defined in a header, is INFERRED: the tests
 * behind it stand in the order that a distance read from memory gives (0x20cfd4, 0x20cfdc,
 * 0x20d02e: the fold of SimplifyCFG.cpp:2057 to :2170 is refused at :2113), so the unit kept it a
 * call and its two results in memory, and the link took the one call in line (InlineCost.cpp:1114
 * to :1117), which it does for a definition of inline linkage and not for a function of another
 * unit (its sibling over the record's second segment, FUN_00a6cc50, stands out of line with one
 * call, 0xa73490, and gives its results through pointers: 0xa6ce07 to 0xa6ce1b). Its two inputs
 * and two results are the values the base holds at 0x20caf7 and reads behind 0x20cd32 */
inline void nearestOnContact(const Record01344560 &contact, const Float4A &position, Float4A &place,
                             float &distance) /* derived name */
{
    /* the direction by value: its lanes are made ahead of the differences and of `along`, so each
     * product has the later-made value first: the difference (0x20cb41, 0x20cb46, 0x20cb4f) and
     * `along` (0x20ccb0, 0x20ccb5, 0x20ccba); inferred from the products' operand order */
    const Float4A direction = contact.unknown30;
    /* the position from the start, by the difference that takes its right side by value
     * (tlg_game_curve00517a50.h; leaf_00517a50.cpp:23, FUN_01405660): the start's lane is read
     * ahead of the position's (0x20caf7, 0x20cafd; 0x20cb04, 0x20cb0b; 0x20cb20, 0x20cb27), the
     * three differences stand together (0x20cb35 to 0x20cb3d) and the first distance takes them
     * again (0x20cbcc, 0x20cbd2, 0x20cbe4) */
    const Float4A offset = position - contact.unknown0;
    const float along = offset.x * direction.x + offset.y * direction.y + offset.z * direction.z;
    if (along < 0.0f || along > contact.unknownb0) {
        /* beyond an end: the nearer one, moved a little inwards (0x20cc2f, 0x20cc70) */
        const float first = distanceBetween(position, contact.unknown0);
        const float second = distanceBetween(position, contact.unknown10);
        if (first > second) {
            /* the end's point whole, its w's address ahead of the products (0x20cc3f), then the three
             * members moved (0x20cc48 to 0x20cc68); the same at the start (0x20cc78 to 0x20cc9d) */
            place = contact.unknown10;
            place.x -= direction.x * 0.00001f;
            place.y -= direction.y * 0.00001f;
            place.z -= direction.z * 0.00001f;
            distance = second;
        } else {
            place = contact.unknown0;
            place.x += direction.x * 0.00001f;
            place.y += direction.y * 0.00001f;
            place.z += direction.z * 0.00001f;
            distance = first;
        }
    } else {
        place = Float4A(contact.unknown0.x + direction.x * along,
                        contact.unknown0.y + direction.y * along,
                        contact.unknown0.z + direction.z * along, contact.unknown0.w);
        distance = distanceBetween(position, place);
    }
}

#endif
