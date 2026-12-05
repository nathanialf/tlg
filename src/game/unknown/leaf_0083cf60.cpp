/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016aecc8.h"

/* derived names: the base's constructor (in line), the arrays and the
 * reference made, then the object reset */
// NONMATCHING: the base's fields +0x28 to +0x40 are five stores (`mov qword [r15+0x28], 0; mov dword [r15+0x30], 0; mov dword [r15+0x34], 0; ...`) where the build merges +0x28 to +0x37 into one 16-byte store; the rest is the reset() and the arrays' constructors, not yet compared
Object016aecc8::Object016aecc8(const Name &name) : Object0082f900(name)
{
    reset();
}
