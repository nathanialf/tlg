/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_device_thunk.h"
#include "tlg_game_records0059d280.h"

/* derived names: a call FUN_0059c610 appends to the owner's call frame,
 * given the VM and the node and value it was queued with: hands the VM to
 * each object of the node's list (method 5), then releases the block at
 * +0xf0 of the value's object and the block of each of its records,
 * clearing each pointer; returns 0. */
int FUN_0059d280(void *vm, const CallArguments583950 *arguments) /* derived name */
{
    Node59d280 *node = static_cast<Node59d280 *>(arguments->node);
    Value59d280 *value = static_cast<Value59d280 *>(arguments->value);
    const int count = node->count;
    for (int i = 0; i < count; ++i)
        node->entries[i]->slot5(static_cast<Context016b4560 *>(vm));
    value->object->clearBlock();
    value->object->clearRecords();
    return 0;
}
