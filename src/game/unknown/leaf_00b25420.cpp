/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */

/* derived names: allocates a block with malloc, its int size sign-extended
 * (`movsxd rdi, edi`) as a tail call. FUN_0090cfa0 stores its address at
 * 0x17ac728 (lea at 0x90d1a9), beside FUN_00b25430, which releases a block
 * with free, as it stores FUN_0091b750 and FUN_0091b760 (the same pair of
 * bodies) at 0x17ac6a0 and 0x17ac6a8: a second allocation hook pair, the
 * allocation half. */
#include <stdlib.h>

#include "tlg_libc.h"
#include "tlg_game_navvector.h"

void *FUN_00b25420(int size, int) /* derived name */
{
    return malloc(size);
}

/* derived names: the function pointer the allocation hook's release half
 * starts as (FUN_00b25430), and the guard over it: a block that is not null
 * released; no address of its own, inlined at every call by the link */
extern void (*D_17ac730)(void *block);

void releaseNavigationBlock(void *block) /* derived name */
{
    if (block)
        D_17ac730(block);
}

/* derived name: the navigation code's square root (tlg_game_navvector.h);
 * no address of its own, inlined at every call by the link */
float navSquareRoot(float x) /* derived name */
{
    return sqrtf(x);
}
