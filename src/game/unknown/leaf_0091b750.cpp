/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <stdlib.h>

/* derived names: allocates a block with malloc, its int size sign-extended
 * (`movsxd rdi, edi`) as a tail call. FUN_0090cfa0 stores its address with
 * that of FUN_0091b760 beside it (which releases a block with free) into a
 * pair of function pointers whose initial values at 0x17ac6a0 and 0x17ac6a8
 * are the same two functions: an allocation hook pair, the allocation half. */
void *FUN_0091b750(int size, int) /* derived name */
{
    return malloc(size);
}

/* derived names: the guard over the release hook at 0x17ac6a8
 * (FUN_0091b760 its initial value): a block that is not null released; no
 * address of its own, inlined at every call by the link */
extern void (*D_17ac6a8)(void *block);

void releaseBuildBlock(void *block) /* derived name */
{
    if (block)
        D_17ac6a8(block);
}
