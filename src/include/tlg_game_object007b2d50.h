/* src/include/tlg_game_object007b2d50.h: the object of the class whose vtable
 * is at 0x16adf60 and the component of the type D_57db090 points to, as its
 * slots 11 and 13 read them (game region; docs/TARGETS.md). Every name here
 * is derived. */
#ifndef TLG_GAME_OBJECT007B2D50_H
#define TLG_GAME_OBJECT007B2D50_H

#include "tlg_game_node.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_object016bdb18.h"
#include "tlg_math.h"

/* derived names: the component of the type D_57db090 points to, read for
 * its two vectors at +0x160 and +0x170 (slot 11) and written from the
 * object's two (slot 13) */
struct Source007b2d50 : Object01343880 /* derived name */
{
    u8 unknown34[0x12c];
    Float4 unknown160; /* +0x160 */
    Float4 unknown170; /* +0x170 */
};

/* derived names: the object of the class whose vtable is at 0x16adf60
 * (tlg_game_subcharacterproxyext.h) as slots 11 and 13 read it: the node at +0x28,
 * an int at +0x30 that must be non-zero, one at +0xe0 that must be zero, the
 * receiver at +0xe8 (tlg_game_subcharacterproxyext.h's), the mark at +0xf0 and the
 * two vectors kept at +0x100 and +0x110 */
struct Object007b2d50 /* derived name */
{
    u8 unknown0[0x28];
    Object016b85e0 *node; /* +0x28 */
    int unknown30;        /* +0x30 */
    u8 unknown34[0xac];
    int unknowne0; /* +0xe0 */
    u8 unknowne4[0x4];
    AtomicRef0045c470<Object016bdb18> unknowne8; /* +0xe8 */
    int unknownf0;                               /* +0xf0 */
    u8 unknownf4[0xc];
    Float4A unknown100; /* +0x100 */
    Float4A unknown110; /* +0x110 */
};

extern const Type00503fb0 *D_57db090; /* derived name */

#endif
