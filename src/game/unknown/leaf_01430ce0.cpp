/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"

/* derived names: an entry of the holder below: a named object whose name
 * is at +0xd0. The rest is not traced. */
class Entry01430ce0 : public Object016b9108 /* derived name */
{
  public:
    u8 unknown24[0xac];
    Name named0; /* +0xd0 */
};

/* derived names: an object of the functions FUN_01110010 and FUN_011331c0
 * (not traced): its entries at +0x28 and the one named "Default" kept at
 * +0x40 once it is asked for. The rest is not traced. */
struct Holder01430ce0 /* derived name */
{
    Entry01430ce0 *defaultEntry();

    u8 unknown0[0x28];
    Array05943280<Entry01430ce0 *> entries28;        /* +0x28 */
    AtomicRef0045c470<Entry01430ce0> defaultEntry40; /* +0x40 */
};

/* derived name: the entry named "Default", looked up once and then kept;
 * with none of that name the first entry (null with none) */
// NONMATCHING: 87/156, 562 bytes as the base; equal to the second set: its first exchange after the null test (old
// known 0) is `xor eax, eax; lock cmpxchg; sete al; je; test al, al; jne` in the base (0x1430e17), the compare folded
// with the 0; the build's first pass jumps to the loop's shared `cmp rax, rbx` (`xor edx, edx; cmove rax, rdx; jmp`)
Entry01430ce0 *Holder01430ce0::defaultEntry()
{
    if (!defaultEntry40.get()) {
        Name name("Default", false);
        for (unsigned i = 0; i < entries28.size(); ++i) {
            if (entries28.at(i)->named0 == name) {
                defaultEntry40.set(entries28.at(i));
                break;
            }
        }
        if (!defaultEntry40.get())
            defaultEntry40.set(entries28.size() ? entries28[0] : 0);
    }
    return defaultEntry40.get();
}
