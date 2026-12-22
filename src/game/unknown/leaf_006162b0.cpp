/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_node.h"
#include "tlg_game_table00205f60.h"

/* derived names: the counted objects two tables hold under strings: the one
 * FUN_0060ada0 and FUN_007f1630 add to (0x60d028, 0x7f1a3e), and the one the
 * constructor of Object016ac7c8 fills (0x70ee71: objects of 0xa0 bytes whose
 * vtable is at 0x16b4750); each caller hands the reference over in a
 * temporary it empties after the call */
class Object006162b0 : public Counted00c14bc0 /* derived name */
{
};

class Object016b4750 : public Counted00c14bc0 /* derived name */
{
};

/* FUN_006162b0 and FUN_007255b0: a counted reference added under a key. */
// NONMATCHING: 469/485 each at the base's 1961 bytes (round 2174E, 2 compiles). Left, no source reading:
// the stack guard's reload before an unlock stands ahead of `xor ecx, ecx; mov eax, 1` where the base has
// it after them (0x6169e2), the value's `lea` ahead of the pool's unlock (after it at 0x61681f), and the
// copied key's spill one block later than the base's (0x616672)
template void
Table00205f60<AtomicRef0045c470<Object006162b0>, 128>::add(const char *key,
                                                           AtomicRef0045c470<Object006162b0> value);
template void
Table00205f60<AtomicRef0045c470<Object016b4750>, 128>::add(const char *key,
                                                           AtomicRef0045c470<Object016b4750> value);
