/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_name.h"
#include "tlg_game_node.h"

/* derived names: the object FUN_007d6b30 hands two counted objects and a
 * name (each object null when its flag is set: `cmovne rsi, r12` at
 * 0x7d6ec2). A flag at +0x5ab0 set first, the two references exchanged by
 * compare-and-swap, then the name. The owner's class is not traced. */
struct Object007251f0 { /* derived name */
    u8 unknown0[0x5ab0];
    u32 unknown5ab0;                                /* +0x5ab0 */
    AtomicRef0045c470<Counted00c14bc0> unknown5ab8; /* +0x5ab8 */
    AtomicRef0045c470<Counted00c14bc0> unknown5ac0; /* +0x5ac0 */
    Name unknown5ac8;                               /* +0x5ac8 */
};

/* the objects set: a class of their own over the counted one (`cmp rsi,
 * rbx` at 0x725234, the argument first: AtomicRef0045c470's set) */
class Value007251f0 : public Counted00c14bc0 /* derived name */
{
};

void FUN_007251f0(Object007251f0 *self, Value007251f0 *first, Value007251f0 *second,
                  const Name &name) /* derived name */
{
    self->unknown5ab0 = 1;
    self->unknown5ab8.set(first);
    self->unknown5ac0.set(second);
    self->unknown5ac8 = name;
}
