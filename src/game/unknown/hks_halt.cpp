/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks.h"

/* derived name: the VM's halt: a trap. It has no address of its own: the
 * link inlines it at its calls (the panic's `ud2` at 0xddbb50). Out of line
 * in its own unit, the panic that ends in it is not known never to return
 * in its unit stage, so hksi_hks_error keeps what follows its call of the
 * panic (the timer's end and the return at 0xdb3f0c; round 2062S) */
void hksHalt()
{
    __builtin_trap();
}
