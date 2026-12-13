/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_dispatcher00c644d0.h"
#include "tlg_game_object01388080.h"
#include "tlg_game_object016a7620.h"
#include "tlg_game_object016be130.h"

/* derived names: the record the game's +0xf0 holds at +0x0: whether the
 * time last handed to FUN_00ccabc0 was not zero, at +0x58 */
struct Member05938c40_f0_0 { /* derived name */
    u8 unknown0[0x58];
    int moving; /* +0x58 */
};

/* derived names: the class whose vtable is at 0x16d1908
 * (config/vtables.derived.base.txt, stored by FUN_00ccabc0): a message of
 * three names with nothing of its own, its slots the message's two
 * destructors and the release (0x13cd140, 0x13cd1f0, 0x69a0). Made on the
 * stack and copied to the heap for the dispatcher, as leaf_00aa9e70.cpp's
 * Object016c7268. */
class Object016d1908 : public Object016a7620 /* derived name */
{
  public:
    Object016d1908(const Name &a, const Name &b, const Name &c) : Object016a7620(a, b, c) {}

    Object016d1908(const Object016d1908 &other)
        : Object016a7620(other.unknownc, other.unknown10, other.unknown14)
    {
    }
};

/* func_00c64800.cpp's name the message is posted under */
extern Name D_59396ec;

/* derived name: whether the node's target takes the time (0xe88da0, not
 * written: 0x4bdc bytes) */
int FUN_00e88da0(Target00e87db0 *target, Object016be130 *node, float time);

/* the record's flag set from the time; with a chain and a time not zero,
 * each node of the chain whose state has bit 1, whose flags bit 0 and whose
 * reference at +0x308 is held exactly when `held` is, and whose target
 * FUN_00e88da0 accepts, is posted under the name at 0x59396ec with its own
 * name and stopped at once */
// NONMATCHING: 495 bytes of 495, 101 of 117 (round 1510C, 4 compiles): registers only: `held` is
// r15d and the name table's base r14 in the base, the other way round here (with the node's name
// in r14d there, r15d here), and one `shl rax, 5` placed after the spill of the first name's index
void FUN_00ccabc0(Member05938c40_f0_0 *record, Object016be130 *first, int held, float time)
{
    bool moving = fabsf(time) >= 1e-05f;
    record->moving = moving;
    if (!first || !moving)
        return;
    for (Object016be130 *node = first; node; node = static_cast<Object016be130 *>(node->next)) {
        if ((node->state32c & 2) && (node->unknown24 & 1) &&
            (node->reference308.get() != 0) == held &&
            FUN_00e88da0(node->target318.get(), node, time) == 0) {
            Object016d1908 message(D_59396ec, node->name, Name());
            D_5938c40->links->sendCopy(message);
            node->stop(1);
        }
    }
}
