/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_device_thunk.h"
#include "tlg_types.h"

void FUN_00c08c00(void *vm, const CallArguments583950 *arguments); /* derived name */
void FUN_00c07eb0(void *vm, const CallArguments583950 *arguments); /* derived name */
void FUN_00c08630(void *vm, const CallArguments583950 *arguments); /* derived name */

/* derived names: a call of the machine's queue (FUN_00c10900 queues it with
 * a blend, lea at 0xc10a5f, as FUN_005888f0 queues FUN_00588fa0): its two
 * arguments passed to FUN_00c08c00, FUN_00c07eb0 and FUN_00c08630 in turn;
 * returns 0. The callees' return types are not traced. */
int FUN_00e03630(void *vm, const CallArguments583950 *arguments) /* derived name */
{
    FUN_00c08c00(vm, arguments);
    FUN_00c07eb0(vm, arguments);
    FUN_00c08630(vm, arguments);
    return 0;
}
