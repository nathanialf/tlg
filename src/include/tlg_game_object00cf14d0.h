/* src/include/tlg_game_object00cf14d0.h: the rigid-body snooper (game
 * region; docs/TARGETS.md). derived names throughout. */
#ifndef TLG_GAME_OBJECT00CF14D0_H
#define TLG_GAME_OBJECT00CF14D0_H

#include "tlg_types.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_object016b9108.h"

/* derived names: an element of the snooper's array: four functions set a
 * word of every element under the array's lock and mark the element's flags
 * at +0x20: the word at +0x58 to 1 or 0 with bit 0 (FUN_00cf1790,
 * FUN_00cf18e0), the word at +0xb0 to 1 or 0 with bit 6 where it changes
 * (FUN_00cf1630, FUN_00cf14d0). */
struct Element00cf14d0 { /* derived name */
    u8 unknown0[0x20];
    u8 flags20; /* +0x20 */
    u8 unknown21[0x37];
    int unknown58; /* +0x58 */
    u8 unknown5c[0x54];
    int unknownb0; /* +0xb0 */
};

/* derived names: the snooper the script functions "RBSnooper_Suspend" and
 * "RBSnooper_Resume" take (FUN_00cf2930, FUN_00cf29f0: an object of the
 * type D_5946918 points to, or one derived from it, so a counted object):
 * while its word at +0x48 is set it holds a locked array of elements at
 * +0x50 (its spin lock at +0x64). */
class Object00cf14d0 : public Object016b9108 /* derived name */
{
  public:
    u8 unknown24[0x24];
    int unknown48; /* +0x48 */
    /* +0x4c: what the holder is asked to do with the snooper at its next
     * pass (FUN_00cf2540): bit 0 suspend and then mark bit 1, bit 2
     * suspend, bit 3 resume, bit 4 and bit 5 the word at +0x58 of each
     * element set or cleared */
    u32 requests4c;
    Array01343a80<Element00cf14d0 *> elements; /* +0x50 */
};

void FUN_00cf14d0(Object00cf14d0 *self); /* derived name: suspends the elements */
void FUN_00cf1630(Object00cf14d0 *self); /* derived name: resumes the elements */
void FUN_00cf1790(Object00cf14d0 *self); /* derived name: the elements' word at +0x58 set */
void FUN_00cf18e0(Object00cf14d0 *self); /* derived name: the elements' word at +0x58 cleared */

#endif
