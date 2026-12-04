/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_node.h"

/* derived names: one of five 0xb0-byte slots from +0xa0 of the object
 * below (`imul r12, r13, 0xb0` at 0x2e3760); only the fields its reset
 * touches are typed */
struct Slot002e3680 { /* derived name */
    u8 unknown0[0x30];
    float unknown30; /* +0x30: -1 */
    int unknown34;   /* +0x34: -1 */
    u8 unknown38[0x48];
    u64 unknown80; /* +0x80 */
    u8 unknown88[0x10];
    AtomicRef0045c470<Counted00c14bc0> held98; /* +0x98 */
    u64 unknownA0;                             /* +0xa0 */
    u8 unknownA8[0x8];
};

/* derived names: the object FUN_002e3100 and FUN_002e38f0 reset: a list of
 * counted references at +0x88, the five slots, and a counted reference
 * with a word after it at +0x410 */
struct Object002e3680 { /* derived name */
    u8 unknown0[0x88];
    Array05943280<Ref00503fb0<Counted00c14bc0>> list88; /* +0x88 */
    Slot002e3680 slots[5];                              /* +0xa0 */
    AtomicRef0045c470<Counted00c14bc0> held410;         /* +0x410 */
    int unknown418;                                     /* +0x418 */
};

/* derived name: the list's references released and its count cleared (the
 * block kept), each slot set back, then the last reference cleared */
void FUN_002e3680(Object002e3680 *object) /* derived name */
{
    object->list88.removeAll();
    for (int i = 0; i < 5; ++i) {
        Slot002e3680 &slot = object->slots[i];
        slot.unknown30 = -1.0f;
        slot.held98.clear();
        slot.unknown80 = 0;
        slot.unknown34 = -1;
        slot.unknownA0 = 0;
    }
    object->held410.clear();
    object->unknown418 = 0;
}
