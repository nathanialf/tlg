/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object01388080.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_owner00c69e10.h"

/* derived names: a copy of the owner made under the empty name: the int at
 * +0x40, the vertices (`vertices`, or the owner's own for none), the buffer
 * object at +0x50 with its buffer's bit 2 set, the references at +0x80 and
 * then every slot through FUN_00c69e10 (the game's default as none) */
// NONMATCHING: 850 bytes for 850, 209/217 in a mini with leaf_00cbc5a0.cpp, leaf_0136f790.cpp and
// leaf_00c69e10.cpp (c1407/p5dd0.sh; the empty name's release folds there, and slot()'s test of the
// index stays in the loop only when it is in line at the link). Left: the copied references' count
// is addressed from the copy in the base (`mov [r14+0x88], ecx`, `cmp ecx, [r14+0x88]`), from the
// array in this build (`[r12+8]`), and the nop's length that follows
// Round 1557D, against the registered StreamBuffer (type/num/dataFormat): single-unit 18/219, 864 bytes; the residual is not a field.
Owner00c69e10 *Owner00c69e10::FUN_008f5dd0(Object016baa48 *vertices)
{
    Owner00c69e10 *copy =
        static_cast<Owner00c69e10 *>(FUN_00cbc5a0(D_5945a38, D_593a510, Name(), 0));
    copy->format40 = format40;
    FUN_0136f790(copy, vertices ? vertices : vertices48.get());
    copy->source50.set(source50.get());
    copy->source50.get()->buffer.flags |= 4;
    copy->unknown80 = unknown80;
    for (unsigned i = 0; i < slots.size(); ++i)
        FUN_00c69e10(copy, i, slot(i));
    return copy;
}
